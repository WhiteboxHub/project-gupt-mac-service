#pragma once

#include <string>
#include <sstream>
#include <mutex>
#include <fstream>
#include <memory>

namespace gupt {
namespace common {

enum class LogLevel {
    DEBUG = 0,
    INFO = 1,
    WARNING = 2,
    ERROR = 3,
    FATAL = 4
};

class Logger {
public:
    static Logger& instance();

    void setLevel(LogLevel level);
    void setOutputFile(const std::string& filename);
    void enableConsole(bool enable);

    void log(LogLevel level, const std::string& message,
             const char* file, int line, const char* function);

    LogLevel getLevel() const { return level_; }

private:
    Logger();
    ~Logger();
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    std::string levelToString(LogLevel level) const;
    std::string getCurrentTimestamp() const;

    LogLevel level_;
    bool console_enabled_;
    std::ofstream file_stream_;
    mutable std::mutex mutex_;
};

// Helper macros
#ifdef ENABLE_LOGGING
    #define LOG_DEBUG(msg) \
        gupt::common::Logger::instance().log(gupt::common::LogLevel::DEBUG, \
            (std::ostringstream() << msg).str(), __FILE__, __LINE__, __FUNCTION__)

    #define LOG_INFO(msg) \
        gupt::common::Logger::instance().log(gupt::common::LogLevel::INFO, \
            (std::ostringstream() << msg).str(), __FILE__, __LINE__, __FUNCTION__)

    #define LOG_WARNING(msg) \
        gupt::common::Logger::instance().log(gupt::common::LogLevel::WARNING, \
            (std::ostringstream() << msg).str(), __FILE__, __LINE__, __FUNCTION__)

    #define LOG_ERROR(msg) \
        gupt::common::Logger::instance().log(gupt::common::LogLevel::ERROR, \
            (std::ostringstream() << msg).str(), __FILE__, __LINE__, __FUNCTION__)

    #define LOG_FATAL(msg) \
        gupt::common::Logger::instance().log(gupt::common::LogLevel::FATAL, \
            (std::ostringstream() << msg).str(), __FILE__, __LINE__, __FUNCTION__)
#else
    #define LOG_DEBUG(msg) ((void)0)
    #define LOG_INFO(msg) ((void)0)
    #define LOG_WARNING(msg) ((void)0)
    #define LOG_ERROR(msg) ((void)0)
    #define LOG_FATAL(msg) ((void)0)
#endif

} // namespace common
} // namespace gupt
