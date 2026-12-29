#include "ops/httpserver.hpp"

#include "util/logging.hpp"
#include "util/sha1.hpp"

#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include <algorithm>
#include <chrono>
#include <cctype>
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <sstream>

namespace mwm
{
namespace
{
std::string lower(std::string text)
{
    for (auto& c : text)
    {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return text;
}

char const* statusText(int status)
{
    switch (status)
    {
    case 200:
        return "OK";
    case 201:
        return "Created";
    case 204:
        return "No Content";
    case 400:
        return "Bad Request";
    case 404:
        return "Not Found";
    case 405:
        return "Method Not Allowed";
    case 409:
        return "Conflict";
    case 500:
        return "Internal Server Error";
    case 503:
        return "Service Unavailable";
    default:
        return "Error";
    }
}

bool writeAll(int fd, char const* data, std::size_t size)
{
    std::size_t sent = 0;
    while (sent < size)
    {
        auto const n = ::send(fd, data + sent, size - sent, MSG_NOSIGNAL);
        if (n < 0)
        {
            if (errno == EINTR)
            {
                continue;
            }
            return false;
        }
        if (n == 0)
        {
            return false;
        }
        sent += static_cast<std::size_t>(n);
    }
    return true;
}

bool readSome(int fd, std::string& buffer)
{
    char tmp[4096];
    auto const n = ::recv(fd, tmp, sizeof(tmp), 0);
    if (n <= 0)
    {
        return false;
    }
    buffer.append(tmp, static_cast<std::size_t>(n));
    return true;
}

// Many open connections must not use up the file descriptors and take the health probes away.
constexpr std::size_t kMaxRequests = 256;
constexpr std::size_t kMaxUiClients = 256;
constexpr std::size_t kMaxBody = 16 * 1024 * 1024;

// A UI client that falls this far behind is dropped; its page reconnects by itself.
constexpr std::size_t kMaxQueuedFrames = 64;
constexpr std::size_t kMaxQueuedBytes = 1024 * 1024;

std::string wsFrame(std::string const& text)
{
    std::string frame;
    frame.push_back(static_cast<char>(0x81));
    auto const size = text.size();
    if (size < 126)
    {
        frame.push_back(static_cast<char>(size));
    }
    else if (size <= 65535)
    {
        frame.push_back(126);
        frame.push_back(static_cast<char>((size >> 8) & 0xff));
        frame.push_back(static_cast<char>(size & 0xff));
    }
    else
    {
        frame.push_back(127);
        for (int shift = 56; shift >= 0; shift -= 8)
        {
            frame.push_back(static_cast<char>((static_cast<unsigned long long>(size) >> shift) & 0xff));
        }
    }
    frame += text;
    return frame;
}

std::string peerOf(int fd)
{
    sockaddr_in addr{};
    socklen_t length = sizeof(addr);
    if (::getpeername(fd, reinterpret_cast<sockaddr*>(&addr), &length) != 0)
    {
        return "-";
    }
    char ip[INET_ADDRSTRLEN] = {};
    ::inet_ntop(AF_INET, &addr.sin_addr, ip, sizeof(ip));
    return std::string(ip) + ":" + std::to_string(ntohs(addr.sin_port));
}

std::string websocketAccept(std::string const& key)
{
    auto const digest = sha1(key + "258EAFA5-E914-47DA-95CA-C5AB0DC85B11");
    return base64Encode(digest.data(), digest.size());
}
} // namespace

// One UI client of /api/v1/events. broadcast() only appends frames to `out` (under clientsMu_);
// the client's own thread sends them without blocking and never while holding the lock. Before,
// broadcast() sent to every client itself, from the main loop and while holding the lock, so one
// client that read slowly or not at all (a sleeping laptop, a frozen tab) stopped the updates of
// all clients, the viewer and label refresh, and the reaction to SIGTERM.
struct HttpServer::WsClient
{
    int fd = -1;
    std::string peer;
    std::deque<std::string> out;
    std::size_t queuedBytes = 0;
    bool tooSlow = false;
};

std::optional<std::string> HttpRequest::header(std::string const& name) const
{
    auto const wanted = lower(name);
    for (auto const& [key, value] : headers)
    {
        if (lower(key) == wanted)
        {
            return value;
        }
    }
    return std::nullopt;
}

HttpServer::HttpServer() = default;

HttpServer::~HttpServer()
{
    stop();
}

void HttpServer::setHandler(HttpHandler handler)
{
    handler_ = std::move(handler);
}

int HttpServer::port() const
{
    return port_;
}

bool HttpServer::start(int port)
{
    listenFd_ = ::socket(AF_INET, SOCK_STREAM | SOCK_CLOEXEC, 0);
    if (listenFd_ < 0)
    {
        return false;
    }
    int const one = 1;
    ::setsockopt(listenFd_, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(static_cast<std::uint16_t>(port));
    if (::bind(listenFd_, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) != 0)
    {
        ::close(listenFd_);
        listenFd_ = -1;
        return false;
    }
    sockaddr_in bound{};
    socklen_t len = sizeof(bound);
    if (::getsockname(listenFd_, reinterpret_cast<sockaddr*>(&bound), &len) == 0)
    {
        port_ = ntohs(bound.sin_port);
    }
    else
    {
        port_ = port;
    }
    if (::listen(listenFd_, 64) != 0)
    {
        ::close(listenFd_);
        listenFd_ = -1;
        return false;
    }
    running_.store(true);
    thread_ = std::thread([this] { acceptLoop(); });
    return true;
}

void HttpServer::stop()
{
    if (!running_.exchange(false) && listenFd_ < 0)
    {
        return;
    }
    if (listenFd_ >= 0)
    {
        ::shutdown(listenFd_, SHUT_RDWR);
        ::close(listenFd_);
        listenFd_ = -1;
    }
    if (thread_.joinable())
    {
        thread_.join();
    }
    // Wakes the clients' threads; each closes its own socket.
    {
        std::lock_guard const lock{clientsMu_};
        for (auto const& client : clients_)
        {
            ::shutdown(client->fd, SHUT_RDWR);
        }
        clients_.clear();
    }
    // They and the requests use this object and what the handler refers to, which the caller destroys
    // next. A reply on its way still goes out; a request that is not complete ends here.
    std::unique_lock lock{requestsMu_};
    for (int const fd : requests_)
    {
        ::shutdown(fd, SHUT_RD);
    }
    connectionEnded_.wait(lock, [this] { return connections_ == 0; });
}

void HttpServer::broadcast(std::string const& text)
{
    auto const frame = wsFrame(text);
    std::lock_guard const lock{clientsMu_};
    for (auto const& client : clients_)
    {
        if (client->tooSlow)
        {
            continue;
        }
        if (client->out.size() >= kMaxQueuedFrames || client->queuedBytes + frame.size() > kMaxQueuedBytes)
        {
            client->tooSlow = true; // its thread logs it and closes the connection
            continue;
        }
        client->out.push_back(frame);
        client->queuedBytes += frame.size();
    }
}

void HttpServer::serveWebSocket(WsClient& client)
{
    ::fcntl(client.fd, F_SETFL, ::fcntl(client.fd, F_GETFL) | O_NONBLOCK);
    std::string sending; // the frame being sent; only this thread touches it
    std::size_t offset = 0;
    while (running_.load())
    {
        {
            std::lock_guard const lock{clientsMu_};
            if (client.tooSlow)
            {
                log::warn("ui_client_dropped", {{"peer", client.peer}, {"reason", "too slow: updates kept piling up"}});
                return;
            }
            if (sending.empty() && !client.out.empty())
            {
                sending = std::move(client.out.front());
                client.out.pop_front();
                client.queuedBytes -= sending.size();
                offset = 0;
            }
        }
        // Wait at most 50 ms for the page to send something or for room to send; new frames
        // are picked up on the next round.
        pollfd ready{};
        ready.fd = client.fd;
        ready.events = static_cast<short>(POLLIN | (sending.empty() ? 0 : POLLOUT));
        if (::poll(&ready, 1, 50) < 0)
        {
            if (errno == EINTR)
            {
                continue;
            }
            return;
        }
        if ((ready.revents & (POLLERR | POLLNVAL)) != 0)
        {
            return;
        }
        if ((ready.revents & (POLLIN | POLLHUP)) != 0)
        {
            char buf[4096];
            auto const n = ::recv(client.fd, buf, sizeof(buf), 0);
            if (n == 0 || (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR))
            {
                return; // closed by the page
            }
        }
        if (!sending.empty() && (ready.revents & POLLOUT) != 0)
        {
            auto const n = ::send(client.fd, sending.data() + offset, sending.size() - offset, MSG_NOSIGNAL);
            if (n < 0)
            {
                if (errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR)
                {
                    return;
                }
            }
            else
            {
                offset += static_cast<std::size_t>(n);
                if (offset == sending.size())
                {
                    sending.clear();
                }
            }
        }
    }
}

void HttpServer::acceptLoop()
{
    while (running_.load())
    {
        sockaddr_in client{};
        socklen_t len = sizeof(client);
        int const fd = ::accept(listenFd_, reinterpret_cast<sockaddr*>(&client), &len);
        if (fd < 0)
        {
            if (!running_.load())
            {
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(50)); // e.g. no file descriptor left
            continue;
        }
        // Normal replies: a client that does not take the reply within 2 s is given up, one that sends nothing after 10 s.
        timeval timeout{};
        timeout.tv_sec = 2;
        ::setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
        timeout.tv_sec = 10;
        ::setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
        {
            std::lock_guard const lock{requestsMu_};
            requests_.push_back(fd);
            if (requests_.size() > kMaxRequests)
            {
                ::shutdown(requests_.front(), SHUT_RDWR); // its thread closes it
                requests_.pop_front();
            }
        }
        {
            std::lock_guard const lock{requestsMu_};
            ++connections_;
        }
        std::thread([this, fd] {
            handleConnection(fd);
            // The last use of this object: stop() goes on once the lock is free.
            std::lock_guard const lock{requestsMu_};
            --connections_;
            connectionEnded_.notify_all();
        }).detach();
    }
}

void HttpServer::forgetRequest(int fd)
{
    std::lock_guard const lock{requestsMu_};
    requests_.erase(std::remove(requests_.begin(), requests_.end(), fd), requests_.end());
}

void HttpServer::handleConnection(int fd)
{
    std::string buffer;
    while (running_.load())
    {
        auto const headerEnd = buffer.find("\r\n\r\n");
        if (headerEnd == std::string::npos)
        {
            if (!readSome(fd, buffer))
            {
                break;
            }
            if (buffer.size() > 1024 * 1024)
            {
                break;
            }
            continue;
        }
        std::string const head = buffer.substr(0, headerEnd);
        std::istringstream lines(head);
        std::string requestLine;
        std::getline(lines, requestLine);
        if (!requestLine.empty() && requestLine.back() == '\r')
        {
            requestLine.pop_back();
        }
        std::istringstream req(requestLine);
        HttpRequest request;
        std::string target;
        req >> request.method >> target;
        auto const q = target.find('?');
        if (q == std::string::npos)
        {
            request.path = target;
        }
        else
        {
            request.path = target.substr(0, q);
            request.query = target.substr(q + 1);
        }
        std::string headerLine;
        std::size_t contentLength = 0;
        while (std::getline(lines, headerLine))
        {
            if (!headerLine.empty() && headerLine.back() == '\r')
            {
                headerLine.pop_back();
            }
            auto const colon = headerLine.find(':');
            if (colon == std::string::npos)
            {
                continue;
            }
            auto key = headerLine.substr(0, colon);
            auto value = headerLine.substr(colon + 1);
            while (!value.empty() && value.front() == ' ')
            {
                value.erase(value.begin());
            }
            request.headers.emplace_back(key, value);
            if (lower(key) == "content-length")
            {
                contentLength = static_cast<std::size_t>(std::strtoul(value.c_str(), nullptr, 10));
            }
        }
        if (contentLength > kMaxBody)
        {
            break;
        }
        auto const bodyStart = headerEnd + 4;
        while (buffer.size() < bodyStart + contentLength)
        {
            if (!readSome(fd, buffer))
            {
                forgetRequest(fd);
                ::close(fd);
                return;
            }
        }
        request.body = buffer.substr(bodyStart, contentLength);
        buffer.erase(0, bodyStart + contentLength);

        auto const upgrade = request.header("upgrade");
        if (upgrade && lower(*upgrade) == "websocket" && request.path == "/api/v1/events")
        {
            auto const key = request.header("sec-websocket-key");
            if (!key)
            {
                break;
            }
            std::string response = "HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: ";
            response += websocketAccept(*key);
            response += "\r\n\r\n";
            if (!writeAll(fd, response.data(), response.size()))
            {
                break;
            }
            auto client = std::make_shared<WsClient>();
            client->fd = fd;
            client->peer = peerOf(fd);
            forgetRequest(fd);
            {
                std::lock_guard const lock{clientsMu_};
                if (clients_.size() >= kMaxUiClients)
                {
                    break;
                }
                clients_.push_back(client);
            }
            serveWebSocket(*client);
            {
                std::lock_guard const lock{clientsMu_};
                clients_.erase(std::remove(clients_.begin(), clients_.end(), client), clients_.end());
            }
            break;
        }

        HttpResponse response;
        if (handler_)
        {
            try
            {
                response = handler_(request);
            }
            catch (std::exception const& ex)
            {
                response.status = 500;
                response.contentType = "application/json";
                response.body = std::string("{\"error\":\"") + log::jsonEscape(ex.what()) + "\"}";
            }
        }
        else
        {
            response.status = 404;
            response.body = "{\"error\":\"not found\"}";
        }
        std::ostringstream out;
        out << "HTTP/1.1 " << response.status << " " << statusText(response.status) << "\r\n";
        out << "Content-Type: " << response.contentType << "\r\n";
        out << "Content-Length: " << response.body.size() << "\r\n";
        for (auto const& [name, value] : response.headers)
        {
            out << name << ": " << value << "\r\n";
        }
        out << "Connection: close\r\n\r\n";
        auto const header = out.str();
        writeAll(fd, header.data(), header.size());
        if (!response.body.empty())
        {
            writeAll(fd, response.body.data(), response.body.size());
        }
        break;
    }
    forgetRequest(fd);
    ::close(fd);
}
} // namespace mwm
