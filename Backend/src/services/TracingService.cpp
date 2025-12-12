#include "TracingService.hpp"
#include "core/Logger.hpp"
#include "core/Time.hpp"
#include <sstream>
#include <iomanip>
#include <random>
#include <mutex>

namespace snakegame {

TracingService::TracingService(const std::string& serviceName)
    : m_serviceName(serviceName)
{
}

TracingService::~TracingService() {
}

std::string TracingService::startSpan(const std::string& name,
                                      const std::string& parentSpanId,
                                      const std::unordered_map<std::string, std::string>& tags) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    Span span;
    span.spanId = generateSpanId();
    span.name = name;
    span.service = m_serviceName;
    span.startTime = Time::now().time_since_epoch().count();
    span.tags = tags;
    
    if (parentSpanId.empty()) {
        span.traceId = generateTraceId();
        m_currentTraceId = span.traceId;
    } else {
        auto parentIt = m_spans.find(parentSpanId);
        if (parentIt != m_spans.end()) {
            span.traceId = parentIt->second.traceId;
            span.parentSpanId = parentSpanId;
            m_currentTraceId = span.traceId;
        } else {
            span.traceId = generateTraceId();
            m_currentTraceId = span.traceId;
        }
    }
    
    m_currentSpanId = span.spanId;
    m_spans[span.spanId] = span;
    
    return span.spanId;
}

void TracingService::finishSpan(const std::string& spanId) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_spans.find(spanId);
    if (it != m_spans.end()) {
        it->second.endTime = Time::now().time_since_epoch().count();
        it->second.finished = true;
    }
}

void TracingService::addTag(const std::string& spanId, const std::string& key, const std::string& value) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_spans.find(spanId);
    if (it != m_spans.end()) {
        it->second.tags[key] = value;
    }
}

void TracingService::addLog(const std::string& spanId, const std::string& message) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_spans.find(spanId);
    if (it != m_spans.end()) {
        it->second.logs.push_back(message);
    }
}

std::string TracingService::getCurrentTraceId() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_currentTraceId;
}

std::string TracingService::getCurrentSpanId() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_currentSpanId;
}

void TracingService::setContext(const std::string& traceId, const std::string& spanId) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_currentTraceId = traceId;
    m_currentSpanId = spanId;
}

std::vector<TracingService::Span> TracingService::getSpans() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::vector<Span> spans;
    for (const auto& [id, span] : m_spans) {
        if (span.finished) {
            spans.push_back(span);
        }
    }
    
    return spans;
}

std::string TracingService::exportJSON() const {
    std::ostringstream oss;
    auto spans = getSpans();
    
    oss << "{\n";
    oss << "  \"service\": \"" << m_serviceName << "\",\n";
    oss << "  \"spans\": [\n";
    
    for (size_t i = 0; i < spans.size(); ++i) {
        const auto& span = spans[i];
        oss << "    {\n";
        oss << "      \"traceId\": \"" << span.traceId << "\",\n";
        oss << "      \"spanId\": \"" << span.spanId << "\",\n";
        if (!span.parentSpanId.empty()) {
            oss << "      \"parentSpanId\": \"" << span.parentSpanId << "\",\n";
        }
        oss << "      \"name\": \"" << span.name << "\",\n";
        oss << "      \"service\": \"" << span.service << "\",\n";
        oss << "      \"startTime\": " << span.startTime << ",\n";
        oss << "      \"endTime\": " << span.endTime << ",\n";
        oss << "      \"duration\": " << (span.endTime - span.startTime) << ",\n";
        oss << "      \"tags\": {\n";
        
        bool first = true;
        for (const auto& [key, value] : span.tags) {
            if (!first) oss << ",\n";
            oss << "        \"" << key << "\": \"" << value << "\"";
            first = false;
        }
        oss << "\n      }\n";
        oss << "    }";
        if (i < spans.size() - 1) oss << ",";
        oss << "\n";
    }
    
    oss << "  ]\n";
    oss << "}\n";
    
    return oss.str();
}

std::string TracingService::generateId() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<> dis(0, 15);
    
    std::ostringstream oss;
    for (int i = 0; i < 16; ++i) {
        oss << std::hex << dis(gen);
    }
    return oss.str();
}

std::string TracingService::generateTraceId() {
    return generateId() + generateId(); // 32 hex chars
}

std::string TracingService::generateSpanId() {
    return generateId(); // 16 hex chars
}

TracingService::ScopedSpan::ScopedSpan(TracingService* service, const std::string& name,
                                      const std::unordered_map<std::string, std::string>& tags)
    : m_service(service)
    , m_spanId(service->startSpan(name, "", tags))
{
}

TracingService::ScopedSpan::~ScopedSpan() {
    m_service->finishSpan(m_spanId);
}

void TracingService::ScopedSpan::addTag(const std::string& key, const std::string& value) {
    m_service->addTag(m_spanId, key, value);
}

} // namespace snakegame

