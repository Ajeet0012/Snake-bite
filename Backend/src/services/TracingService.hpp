#pragma once

#include <string>
#include <cstdint>
#include <unordered_map>
#include <vector>
#include <mutex>
#include <memory>
#include "core/Time.hpp"

namespace snakegame {

/**
 * TracingService - OpenTelemetry-style distributed tracing
 */
class TracingService {
public:
    struct Span {
        std::string traceId;
        std::string spanId;
        std::string parentSpanId;
        std::string name;
        std::string service;
        int64_t startTime;
        int64_t endTime;
        std::unordered_map<std::string, std::string> tags;
        std::vector<std::string> logs;
        bool finished{false};
    };

    TracingService(const std::string& serviceName);
    ~TracingService();

    // Span management
    std::string startSpan(const std::string& name, 
                         const std::string& parentSpanId = "",
                         const std::unordered_map<std::string, std::string>& tags = {});
    void finishSpan(const std::string& spanId);
    void addTag(const std::string& spanId, const std::string& key, const std::string& value);
    void addLog(const std::string& spanId, const std::string& message);

    // Context propagation
    std::string getCurrentTraceId() const;
    std::string getCurrentSpanId() const;
    void setContext(const std::string& traceId, const std::string& spanId);

    // Export
    std::vector<Span> getSpans() const;
    std::string exportJSON() const;

    // RAII helper
    class ScopedSpan {
    public:
        ScopedSpan(TracingService* service, const std::string& name,
                  const std::unordered_map<std::string, std::string>& tags = {});
        ~ScopedSpan();
        void addTag(const std::string& key, const std::string& value);

    private:
        TracingService* m_service;
        std::string m_spanId;
    };

private:
    std::string m_serviceName;
    mutable std::mutex m_mutex;
    std::unordered_map<std::string, Span> m_spans;
    std::string m_currentTraceId;
    std::string m_currentSpanId;

    std::string generateId();
    std::string generateTraceId();
    std::string generateSpanId();
};

} // namespace snakegame

