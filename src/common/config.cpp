#include "gupt/common/config.hpp"
#include "gupt/common/logger.hpp"
#include <fstream>
#include <sstream>

namespace gupt {
namespace common {

Config& Config::instance() {
    static Config instance;
    return instance;
}

bool Config::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        LOG_ERROR("Failed to open config file: " << filename);
        return false;
    }

    // Simple key=value parser
    std::string line;
    while (std::getline(file, line)) {
        // Skip empty lines and comments
        if (line.empty() || line[0] == '#') {
            continue;
        }

        auto pos = line.find('=');
        if (pos == std::string::npos) {
            continue;
        }

        std::string key = line.substr(0, pos);
        std::string value = line.substr(pos + 1);

        // Trim whitespace
        key.erase(0, key.find_first_not_of(" \t"));
        key.erase(key.find_last_not_of(" \t") + 1);
        value.erase(0, value.find_first_not_of(" \t"));
        value.erase(value.find_last_not_of(" \t") + 1);

        // Parse configuration values
        if (key == "control_port") {
            network_.control_port = static_cast<uint16_t>(std::stoi(value));
        } else if (key == "video_port") {
            network_.video_port = static_cast<uint16_t>(std::stoi(value));
        } else if (key == "use_udp") {
            network_.use_udp = (value == "true" || value == "1");
        } else if (key == "width") {
            video_.width = std::stoi(value);
        } else if (key == "height") {
            video_.height = std::stoi(value);
        } else if (key == "fps") {
            video_.fps = std::stoi(value);
        } else if (key == "bitrate") {
            video_.bitrate = std::stoi(value);
        } else if (key == "password") {
            security_.password = value;
        } else if (key == "use_tls") {
            security_.use_tls = (value == "true" || value == "1");
        } else if (key == "cert_file") {
            security_.cert_file = value;
        } else if (key == "key_file") {
            security_.key_file = value;
        }
    }

    LOG_INFO("Configuration loaded from: " << filename);
    return true;
}

bool Config::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        LOG_ERROR("Failed to open config file for writing: " << filename);
        return false;
    }

    file << "# GuPT Configuration File\n\n";

    file << "# Network Settings\n";
    file << "control_port=" << network_.control_port << "\n";
    file << "video_port=" << network_.video_port << "\n";
    file << "use_udp=" << (network_.use_udp ? "true" : "false") << "\n\n";

    file << "# Video Settings\n";
    file << "width=" << video_.width << "\n";
    file << "height=" << video_.height << "\n";
    file << "fps=" << video_.fps << "\n";
    file << "bitrate=" << video_.bitrate << "\n\n";

    file << "# Security Settings\n";
    file << "password=" << security_.password << "\n";
    file << "use_tls=" << (security_.use_tls ? "true" : "false") << "\n";
    file << "cert_file=" << security_.cert_file << "\n";
    file << "key_file=" << security_.key_file << "\n";

    LOG_INFO("Configuration saved to: " << filename);
    return true;
}

} // namespace common
} // namespace gupt
