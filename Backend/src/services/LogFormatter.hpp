#pragma once

#include <string>
#include <unordered_map>
#include <sstream>
#include <chrono>
#include "core/Logger.hpp"

namespace snakegame {

/**
 * LogFormatter - Structured JSON log formatter
 */
class LogFormatter {
public:
    struct LogEntry {
        std::string timestamp;
        std::string level;
        std::string message;
        std::string service;
        std::unordered_map<std::string, std::string> fields;
        std::string traceId;
        std::string spanId;
    };

    LogFormatter(const std::string& serviceName = "snake-game-backend");
    ~LogFormatter();

    // Format log entry
    std::string format(const LogEntry& entry) const;
    std::string format(LogLevel level, const std::string& message,
                      const std::unordered_map<std::string, std::string>& fields = {}) const;

    // Helper to create log entry
    LogEntry createEntry(LogLevel level, const std::string& message,
                        const std::unordered_map<std::string, std::string>& fields = {}) const;

private:
    std::string m_serviceName;
    
    std::string levelToString(LogLevel level) const;
    std::string getTimestamp() const;
};

} // namespace snakegame

