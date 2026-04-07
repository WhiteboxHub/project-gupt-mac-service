#pragma once

#include <cstdint>

namespace gupt {
namespace codec {

struct CompressionSettings {
    int width = 1920;
    int height = 1080;
    int fps = 30;
    int bitrate = 5000000;  // 5 Mbps
    int keyframe_interval = 60;  // Every 2 seconds at 30fps
    bool hardware_acceleration = true;

    // Quality presets
    enum class Quality {
        LOW,
        MEDIUM,
        HIGH,
        ULTRA
    };

    static CompressionSettings fromQuality(Quality quality, int width, int height);
};

} // namespace codec
} // namespace gupt
