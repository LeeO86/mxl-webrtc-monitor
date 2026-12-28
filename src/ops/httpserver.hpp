#pragma once

#include <atomic>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <vector>

namespace mwm
{
struct HttpRequest
{
    std::string method;
    std::string path;
    std::string query;
    std::string body;
    std::optional<std::string> header(std::string const& name) const;
    std::vector<std::pair<std::string, std::string>> headers;
};

struct HttpResponse
{
    int status = 200;
    std::string contentType = "application/json; charset=utf-8";
    std::string body;
    bool close = false;
    std::vector<std::pair<std::string, std::string>> headers{};
};

using HttpHandler = std::function<HttpResponse(HttpRequest const&)>;

class HttpServer
{
public:
    HttpServer();
    ~HttpServer();

    void setHandler(HttpHandler handler);
    bool start(int port);
    void stop();
    int port() const;
    void broadcast(std::string const& text);

private:
    struct WsClient;
    void acceptLoop();
    void handleConnection(int fd);
    void forgetRequest(int fd);
    void serveWebSocket(WsClient& client);

    HttpHandler handler_;
    int port_ = 0;
    int listenFd_ = -1;
    std::atomic<bool> running_{false};
    std::thread thread_;
    std::mutex requestsMu_;
    std::deque<int> requests_; // connections that wait for a request or are being answered, oldest first
    std::mutex clientsMu_;
    std::vector<std::shared_ptr<WsClient>> clients_;
};
} // namespace mwm
