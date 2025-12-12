#include "LogFormatter.hpp"
#include <iomanip>
#include <sstream>
#include <ctime>
#include <chrono>

namespace snakegame {

LogFormatter::LogFormatter(const std::string& serviceName)
    : m_serviceName(serviceName)
{
}

LogFormatter::~LogFormatter() {
}

std::string LogFormatter::format(const LogEntry& entry) const {
    std::ostringstream oss;
    
    oss << "{\n";
    oss << "  \"timestamp\": \"" << entry.timestamp << "\",\n";
    oss << "  \"level\": \"" << entry.level << "\",\n";
    oss << "  \"service\": \"" << entry.service << "\",\n";
    oss << "  \"message\": \"" << entry.message << "\"";
    
    if (!entry.traceId.empty()) {
        oss << ",\n  \"traceId\": \"" << entry.traceId << "\"";
    }
    if (!entry.spanId.empty()) {
        oss << ",\n  \"spanId\": \"" << entry.spanId << "\"";
    }
    
    if (!entry.fields.empty()) {
        oss << ",\n  \"fields\": {\n";
        bool first = true;
        for (const auto& [key, value] : entry.fields) {
            if (!first) oss << ",\n";
            oss << "    \"" << key << "\": \"" << value << "\"";
            first = false;
        }
        oss << "\n  }";
    }
    
    oss << "\n}\n";
    
    return oss.str();
}

std::string LogFormatter::format(LogLevel level, const std::string& message,
                                 const std::unordered_map<std::string, std::string>& fields) const {
    LogEntry entry = createEntry(level, message, fields);
    return format(entry);
}

LogFormatter::LogEntry LogFormatter::createEntry(LogLevel level, const std::string& message,
                                                 const std::unordered_map<std::string, std::string>& fields) const {
    LogEntry entry;
    entry.timestamp = getTimestamp();
    entry.level = levelToString(level);
    entry.message = message;
    entry.service = m_serviceName;
    entry.fields = fields;
    return entry;
}

std::string LogFormatter::levelToString(LogLevel level) const {
    switch (level) {
        case LogLevel::DEBUG: return "DEBUG";
        case LogLevel::INFO: return "INFO";
        case LogLevel::WARN: return "WARN";
        case LogLevel::ERROR: return "ERROR";
        case LogLevel::FATAL: return "FATAL";
        default: return "UNKNOWN";
    }
}

std::string LogFormatter::getTimestamp() const {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()
    ) % 1000;
    
    std::ostringstream oss;
    oss << std::put_time(std::gmtime(&time), "%Y-%m-%dT%H:%M:%S");
    oss << "." << std::setfill('0') << std::setw(3) << ms.count() << "Z";
    return oss.str();
}

} // namespace snakegame

