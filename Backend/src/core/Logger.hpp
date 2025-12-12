#pragma once

#include <string>
#include <fstream>
#include <mutex>
#include <memory>

namespace snakebite {
namespace core {

enum class LogLevel {
    DEBUG = 0,
    INFO = 1,
    WARNING = 2,
    ERROR = 3,
    CRITICAL = 4
};

class Logger {
public:
    static Logger& getInstance();
    
    void initialize(const std::string& log_file_path, LogLevel min_level = LogLevel::INFO);
    void shutdown();
    
    void log(LogLevel level, const std::string& message, const std::string& file = "", int line = 0);
    
    void debug(const std::string& message, const std::string& file = "", int line = 0);
    void info(const std::string& message, const std::string& file = "", int line = 0);
    void warning(const std::string& message, const std::string& file = "", int line = 0);
    void error(const std::string& message, const std::string& file = "", int line = 0);
    void critical(const std::string& message, const std::string& file = "", int line = 0);

private:
    Logger() = default;
    ~Logger() = default;
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    
    std::string levelToString(LogLevel level) const;
    std::string getTimestamp() const;
    
    std::ofstream log_file_;
    LogLevel min_level_;
    std::mutex mutex_;
    bool initialized_;
};

// Convenience macros
#define LOG_DEBUG(msg) snakebite::core::Logger::getInstance().debug(msg, __FILE__, __LINE__)
#define LOG_INFO(msg) snakebite::core::Logger::getInstance().info(msg, __FILE__, __LINE__)
#define LOG_WARNING(msg) snakebite::core::Logger::getInstance().warning(msg, __FILE__, __LINE__)
#define LOG_ERROR(msg) snakebite::core::Logger::getInstance().error(msg, __FILE__, __LINE__)
#define LOG_CRITICAL(msg) snakebite::core::Logger::getInstance().critical(msg, __FILE__, __LINE__)

} // namespace core
} // namespace snakebite

