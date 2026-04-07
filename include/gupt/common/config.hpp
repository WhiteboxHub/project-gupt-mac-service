#pragma once

#include <string>
#include <map>
#include <cstdint>

namespace gupt {
namespace common {

struct NetworkConfig {
    uint16_t control_port = 5900;     // TCP control port
    uint16_t video_port = 5901;       // UDP video port
    bool use_udp = true;              // Use UDP for video (fallback to TCP if false)
    size_t recv_buffer_size = 4 * 1024 * 1024;  // 4 MB
    size_t send_buffer_size = 4 * 1024 * 1024;  // 4 MB
    int connection_timeout_ms = 30000; // 30 seconds
    int keepalive_interval_ms = 5000;  // 5 seconds
};

struct VideoConfig {
    int width = 1920;
    int height = 1080;
    int fps = 30;
    int bitrate = 5000000;            // 5 Mbps
    int keyframe_interval = 60;       // Every 2 seconds at 30fps
    bool hardware_acceleration = true;
};

struct CaptureConfig {
    uint32_t display_id = 0;          // Main display (0 = primary)
    int capture_fps = 30;
    bool capture_cursor = true;
    bool high_resolution = true;       // Retina support
};

struct SecurityConfig {
    std::string password;
    bool use_tls = true;
    std::string cert_file;
    std::string key_file;
    int max_auth_attempts = 3;
};

class Config {
public:
    static Config& instance();

    // Network settings
    NetworkConfig& network() { return network_; }
    const NetworkConfig& network() const { return network_; }

    // Video settings
    VideoConfig& video() { return video_; }
    const VideoConfig& video() const { return video_; }

    // Capture settings
    CaptureConfig& capture() { return capture_; }
    const CaptureConfig& capture() const { return capture_; }

    // Security settings
    SecurityConfig& security() { return security_; }
    const SecurityConfig& security() const { return security_; }

    // Load from file
    bool loadFromFile(const std::string& filename);

    // Save to file
    bool saveToFile(const std::string& filename) const;

private:
    Config() = default;
    ~Config() = default;
    Config(const Config&) = delete;
    Config& operator=(const Config&) = delete;

    NetworkConfig network_;
    VideoConfig video_;
    CaptureConfig capture_;
    SecurityConfig security_;
};

} // namespace common
} // namespace gupt
