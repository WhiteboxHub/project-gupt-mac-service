#include "gupt/common/logger.hpp"
#include <iostream>
#include <iomanip>
#include <ctime>

namespace gupt {
namespace common {

Logger& Logger::instance() {
    static Logger instance;
    return instance;
}

Logger::Logger()
    : level_(LogLevel::INFO)
    , console_enabled_(true) {
}

Logger::~Logger() {
    if (file_stream_.is_open()) {
        file_stream_.close();
    }
}

void Logger::setLevel(LogLevel level) {
    std::lock_guard<std::mutex> lock(mutex_);
    level_ = level;
}

void Logger::setOutputFile(const std::string& filename) {
    std::lock_guard<std::mutex> lock(mutex_);

    if (file_stream_.is_open()) {
        file_stream_.close();
    }

    file_stream_.open(filename, std::ios::app);
    if (!file_stream_.is_open()) {
        std::cerr << "Failed to open log file: " << filename << std::endl;
    }
}

void Logger::enableConsole(bool enable) {
    std::lock_guard<std::mutex> lock(mutex_);
    console_enabled_ = enable;
}

void Logger::log(LogLevel level, const std::string& message,
                const char* file, int line, const char* function) {
    if (level < level_) {
        return; // Skip if below threshold
    }

    std::lock_guard<std::mutex> lock(mutex_);

    std::ostringstream oss;
    oss << getCurrentTimestamp() << " "
        << "[" << levelToString(level) << "] "
        << "[" << function << "] "
        << message;

    #ifdef DEBUG
    oss << " (" << file << ":" << line << ")";
    #endif

    std::string log_message = oss.str();

    // Console output
    if (console_enabled_) {
        if (level >= LogLevel::ERROR) {
            std::cerr << log_message << std::endl;
        } else {
            std::cout << log_message << std::endl;
        }
    }

    // File output
    if (file_stream_.is_open()) {
        file_stream_ << log_message << std::endl;
        file_stream_.flush();
    }
}

std::string Logger::levelToString(LogLevel level) const {
    switch (level) {
        case LogLevel::DEBUG:   return "DEBUG";
        case LogLevel::INFO:    return "INFO";
        case LogLevel::WARNING: return "WARN";
        case LogLevel::ERROR:   return "ERROR";
        case LogLevel::FATAL:   return "FATAL";
        default:                return "UNKNOWN";
    }
}

std::string Logger::getCurrentTimestamp() const {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;

    std::tm tm;
    #ifdef _WIN32
    localtime_s(&tm, &time_t);
    #else
    localtime_r(&time_t, &tm);
    #endif

    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S")
        << '.' << std::setfill('0') << std::setw(3) << ms.count();

    return oss.str();
}

} // namespace common
} // namespace gupt
