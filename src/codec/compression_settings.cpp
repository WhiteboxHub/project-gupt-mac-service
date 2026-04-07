#include "gupt/codec/compression_settings.hpp"

namespace gupt {
namespace codec {

CompressionSettings CompressionSettings::fromQuality(Quality quality, int width, int height) {
    CompressionSettings settings;
    settings.width = width;
    settings.height = height;

    switch (quality) {
        case Quality::LOW:
            settings.fps = 15;
            settings.bitrate = 1000000;  // 1 Mbps
            settings.keyframe_interval = 30;
            break;

        case Quality::MEDIUM:
            settings.fps = 30;
            settings.bitrate = 3000000;  // 3 Mbps
            settings.keyframe_interval = 60;
            break;

        case Quality::HIGH:
            settings.fps = 30;
            settings.bitrate = 5000000;  // 5 Mbps
            settings.keyframe_interval = 60;
            break;

        case Quality::ULTRA:
            settings.fps = 60;
            settings.bitrate = 10000000;  // 10 Mbps
            settings.keyframe_interval = 120;
            break;
    }

    settings.hardware_acceleration = true;
    return settings;
}

} // namespace codec
} // namespace gupt
