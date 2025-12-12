#include "core/Logger.hpp"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <ctime>

namespace snakebite {
namespace core {

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

void Logger::initialize(const std::string& log_file_path, LogLevel min_level) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    if (initialized_) {
        return;
    }
    
    log_file_.open(log_file_path, std::ios::app);
    min_level_ = min_level;
    initialized_ = true;
    
    info("Logger initialized");
}

void Logger::shutdown() {
    std::lock_guard<std::mutex> lock(mutex_);
    
    if (log_file_.is_open()) {
        info("Logger shutting down");
        log_file_.close();
    }
    
    initialized_ = false;
}

void Logger::log(LogLevel level, const std::string& message, const std::string& file, int line) {
    if (level < min_level_ || !initialized_) {
        return;
    }
    
    std::lock_guard<std::mutex> lock(mutex_);
    
    std::stringstream ss;
    ss << "[" << getTimestamp() << "] "
       << "[" << levelToString(level) << "] ";
    
    if (!file.empty()) {
        ss << "[" << file;
        if (line > 0) {
            ss << ":" << line;
        }
        ss << "] ";
    }
    
    ss << message << std::endl;
    
    std::string log_entry = ss.str();
    
    // Output to console
    if (level >= LogLevel::ERROR) {
        std::cerr << log_entry;
    } else {
        std::cout << log_entry;
    }
    
    // Output to file
    if (log_file_.is_open()) {
        log_file_ << log_entry;
        log_file_.flush();
    }
}

void Logger::debug(const std::string& message, const std::string& file, int line) {
    log(LogLevel::DEBUG, message, file, line);
}

void Logger::info(const std::string& message, const std::string& file, int line) {
    log(LogLevel::INFO, message, file, line);
}

void Logger::warning(const std::string& message, const std::string& file, int line) {
    log(LogLevel::WARNING, message, file, line);
}

void Logger::error(const std::string& message, const std::string& file, int line) {
    log(LogLevel::ERROR, message, file, line);
}

void Logger::critical(const std::string& message, const std::string& file, int line) {
    log(LogLevel::CRITICAL, message, file, line);
}

std::string Logger::levelToString(LogLevel level) const {
    switch (level) {
        case LogLevel::DEBUG: return "DEBUG";
        case LogLevel::INFO: return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR: return "ERROR";
        case LogLevel::CRITICAL: return "CRITICAL";
        default: return "UNKNOWN";
    }
}

std::string Logger::getTimestamp() const {
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);
    
    std::stringstream ss;
    ss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

} // namespace core
} // namespace snakebite

