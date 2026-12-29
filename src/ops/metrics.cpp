#include "ops/metrics.hpp"

#include "media/v210.hpp"
#include "version.hpp"

#include <sstream>

namespace mwm
{
void LatencyHistogram::observe(double seconds)
{
    std::lock_guard const lock{mu_};
    ++count_;
    sum_ += seconds;
    for (std::size_t i = 0; i < sizeof(kBounds) / sizeof(kBounds[0]); ++i)
    {
        if (seconds <= kBounds[i])
        {
            ++counts_[i];
            break;
        }
    }
}

std::string LatencyHistogram::render(std::string const& name, std::string const& labels) const
{
    std::lock_guard const lock{mu_};
    std::ostringstream out;
    out.precision(15); // the sum grows for ever; 6 digits would freeze its rate
    std::uint64_t cumulative = 0;
    for (std::size_t i = 0; i < sizeof(kBounds) / sizeof(kBounds[0]); ++i)
    {
        cumulative += counts_[i];
        out << name << "_bucket{" << labels << "le=\"" << kBounds[i] << "\"} " << cumulative << "\n";
    }
    out << name << "_bucket{" << labels << "le=\"+Inf\"} " << count_ << "\n";
    out << name << "_sum{" << labels << "} " << sum_ << "\n";
    out << name << "_count{" << labels << "} " << count_ << "\n";
    return out.str();
}

namespace
{
char const* kStates[] = {"not_routed", "waiting", "no_signal", "running", "unsupported"};
char const* kUnsupportedReasons[] = {"grain_too_small", "odd_interlaced_height", "no_raster", "format_mismatch"};
char const* kPublishStates[] = {"connecting", "publishing", "error"};

void gaugeState(std::ostringstream& out, int channel, char const* kind, RunState state)
{
    for (auto const* name : kStates)
    {
        int const value = std::string(name) == stateName(state) ? 1 : 0;
        out << "mxl_webrtc_monitor_channel_state{channel=\"" << channel << "\",kind=\"" << kind << "\",state=\"" << name << "\"} " << value << "\n";
    }
}
} // namespace

std::string renderMetrics(Config const& cfg, std::vector<ChannelView> const& channels, std::string const& mxlVersion, std::string const& gstVersion,
    std::string const& encoderAvailable, std::vector<LatencyHistogram const*> const& latency, std::vector<std::uint64_t> const& fallbacks,
    std::string const& previewMode, Registration registration, bool timingTrusted)
{
    (void)gstVersion;
    std::ostringstream out;
    out << "# HELP mxl_webrtc_monitor_info Build information.\n";
    out << "# TYPE mxl_webrtc_monitor_info gauge\n";
    out << "mxl_webrtc_monitor_info{version=\"" << kVersion << "\",mxl_version=\"" << mxlVersion << "\",encoder_available=\"" << encoderAvailable
        << "\"} 1\n";
    out << "# HELP mxl_webrtc_monitor_simd_level CPU code of the preview conversion (MONITOR_SIMD).\n";
    out << "# TYPE mxl_webrtc_monitor_simd_level gauge\n";
    out << "mxl_webrtc_monitor_simd_level{level=\"" << simdName(previewSimd()) << "\"} 1\n";
    out << "# HELP mxl_webrtc_monitor_timing_trusted 1 when the kernel's TAI offset is right (checked at the start).\n";
    out << "# TYPE mxl_webrtc_monitor_timing_trusted gauge\n";
    out << "mxl_webrtc_monitor_timing_trusted " << (timingTrusted ? 1 : 0) << "\n";
    if (registration != Registration::NotUsed)
    {
        out << "# HELP mxl_webrtc_monitor_nmos_registered 1 while the registry has the node (only with a registry configured).\n";
        out << "# TYPE mxl_webrtc_monitor_nmos_registered gauge\n";
        out << "mxl_webrtc_monitor_nmos_registered " << (registration == Registration::Registered ? 1 : 0) << "\n";
    }
    out << "# HELP mxl_webrtc_monitor_channel_state Current channel state.\n";
    out << "# TYPE mxl_webrtc_monitor_channel_state gauge\n";
    out << "# HELP mxl_webrtc_monitor_grains_read_total MXL video grains read (an interlaced flow: fields, two per frame).\n";
    out << "# TYPE mxl_webrtc_monitor_grains_read_total counter\n";
    out << "# TYPE mxl_webrtc_monitor_grains_dropped_total counter\n";
    out << "# TYPE mxl_webrtc_monitor_resyncs_total counter\n";
    out << "# HELP mxl_webrtc_monitor_missing_grains_total Video grains without a picture: skipped by the writer, invalid or not read in time.\n";
    out << "# TYPE mxl_webrtc_monitor_missing_grains_total counter\n";
    out << "# HELP mxl_webrtc_monitor_input_missing_samples_total Audio samples of the open flow that were skipped or not there in time (input: the channel).\n";
    out << "# TYPE mxl_webrtc_monitor_input_missing_samples_total counter\n";
    out << "# HELP mxl_webrtc_monitor_flow_reopens_total Times a routed flow was made again under its id and opened again.\n";
    out << "# TYPE mxl_webrtc_monitor_flow_reopens_total counter\n";
    out << "# TYPE mxl_webrtc_monitor_read_lag_grains gauge\n";
    out << "# TYPE mxl_webrtc_monitor_encode_fps gauge\n";
    out << "# TYPE mxl_webrtc_monitor_encode_latency_seconds histogram\n";
    out << "# TYPE mxl_webrtc_monitor_encoder_fallbacks_total counter\n";
    out << "# TYPE mxl_webrtc_monitor_output_bitrate_bps gauge\n";
    out << "# TYPE mxl_webrtc_monitor_viewers gauge\n";
    out << "# HELP mxl_webrtc_monitor_video_unsupported_total Times the video input's grains did not fit its flow definition.\n";
    out << "# TYPE mxl_webrtc_monitor_video_unsupported_total counter\n";
    out << "# HELP mxl_webrtc_monitor_preview_mode Where the previews are published: own (built-in MediaMTX) or shared.\n";
    out << "# TYPE mxl_webrtc_monitor_preview_mode gauge\n";
    for (auto const* mode : {"own", "shared"})
    {
        out << "mxl_webrtc_monitor_preview_mode{mode=\"" << mode << "\"} " << (previewMode == mode ? 1 : 0) << "\n";
    }
    out << "# HELP mxl_webrtc_monitor_preview_publish_state State of each channel's RTSP publish.\n";
    out << "# TYPE mxl_webrtc_monitor_preview_publish_state gauge\n";
    if (cfg.metrics_audio_peak)
    {
        out << "# TYPE mxl_webrtc_monitor_audio_peak_dbfs gauge\n";
    }
    for (std::size_t i = 0; i < channels.size(); ++i)
    {
        auto const& channel = channels[i];
        int const n = channel.settings.index;
        gaugeState(out, n, "video", channel.video.state);
        gaugeState(out, n, "audio", channel.audio.state);
        out << "mxl_webrtc_monitor_grains_read_total{channel=\"" << n << "\"} " << channel.grains_read << "\n";
        out << "mxl_webrtc_monitor_grains_dropped_total{channel=\"" << n << "\",reason=\"queue_full\"} " << channel.dropped_queue << "\n";
        out << "mxl_webrtc_monitor_grains_dropped_total{channel=\"" << n << "\",reason=\"too_late\"} " << channel.dropped_late << "\n";
        out << "mxl_webrtc_monitor_resyncs_total{channel=\"" << n << "\"} " << channel.resyncs << "\n";
        out << "mxl_webrtc_monitor_missing_grains_total{channel=\"" << n << "\"} " << channel.missing_grains << "\n";
        out << "mxl_webrtc_monitor_input_missing_samples_total{input=\"" << n << "\"} " << channel.missing_samples << "\n";
        out << "mxl_webrtc_monitor_flow_reopens_total{channel=\"" << n << "\",kind=\"video\"} " << channel.video_reopens << "\n";
        out << "mxl_webrtc_monitor_flow_reopens_total{channel=\"" << n << "\",kind=\"audio\"} " << channel.audio_reopens << "\n";
        out << "mxl_webrtc_monitor_read_lag_grains{channel=\"" << n << "\"} " << channel.read_lag << "\n";
        out << "mxl_webrtc_monitor_encode_fps{channel=\"" << n << "\"} " << channel.encode_fps << "\n";
        std::string const labels = "channel=\"" + std::to_string(n) + "\",encoder=\"" + (channel.encoder.empty() ? "none" : channel.encoder) + "\",";
        if (i < latency.size() && latency[i] != nullptr)
        {
            out << latency[i]->render("mxl_webrtc_monitor_encode_latency_seconds", labels);
        }
        std::uint64_t const fallback = i < fallbacks.size() ? fallbacks[i] : 0;
        out << "mxl_webrtc_monitor_encoder_fallbacks_total{channel=\"" << n << "\"} " << fallback << "\n";
        out << "mxl_webrtc_monitor_output_bitrate_bps{channel=\"" << n << "\"} " << channel.bitrate_bps << "\n";
        out << "mxl_webrtc_monitor_viewers{channel=\"" << n << "\",protocol=\"webrtc\"} " << channel.viewers_webrtc << "\n";
        out << "mxl_webrtc_monitor_viewers{channel=\"" << n << "\",protocol=\"hls\"} " << channel.viewers_hls << "\n";
        for (auto const* reason : kUnsupportedReasons)
        {
            auto const found = channel.unsupported_total.find(reason);
            out << "mxl_webrtc_monitor_video_unsupported_total{channel=\"" << n << "\",reason=\"" << reason << "\"} "
                << (found != channel.unsupported_total.end() ? found->second : 0) << "\n";
        }
        for (auto const* state : kPublishStates)
        {
            out << "mxl_webrtc_monitor_preview_publish_state{channel=\"" << n << "\",state=\"" << state << "\"} " << (channel.publish_state == state ? 1 : 0)
                << "\n";
        }
        if (cfg.metrics_audio_peak)
        {
            for (std::size_t ch = 0; ch < channel.peak_dbfs.size(); ++ch)
            {
                out << "mxl_webrtc_monitor_audio_peak_dbfs{channel=\"" << n << "\",input_channel=\"" << (ch + 1) << "\"} " << channel.peak_dbfs[ch] << "\n";
            }
        }
    }
    return out.str();
}
} // namespace mwm
