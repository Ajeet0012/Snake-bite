#include "MetricsService.hpp"
#include "core/Logger.hpp"
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <chrono>

namespace snakegame {

MetricsService::MetricsService() {
    // Register default metrics
    setGauge("game_active_players", 0.0);
    setGauge("game_active_rooms", 0.0);
    incrementCounter("game_total_requests", 0);
}

MetricsService::~MetricsService() {
}

void MetricsService::incrementCounter(const std::string& name, int64_t value) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto& counter = m_counters[name];
    counter.name = name;
    counter.value += value;
}

void MetricsService::setCounter(const std::string& name, int64_t value) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto& counter = m_counters[name];
    counter.name = name;
    counter.value = value;
}

int64_t MetricsService::getCounter(const std::string& name) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_counters.find(name);
    return it != m_counters.end() ? it->second.value.load() : 0;
}

void MetricsService::setGauge(const std::string& name, double value) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto& gauge = m_gauges[name];
    gauge.name = name;
    gauge.value = value;
}

void MetricsService::incrementGauge(const std::string& name, double value) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto& gauge = m_gauges[name];
    gauge.name = name;
    gauge.value += value;
}

void MetricsService::decrementGauge(const std::string& name, double value) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto& gauge = m_gauges[name];
    gauge.name = name;
    gauge.value -= value;
}

double MetricsService::getGauge(const std::string& name) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_gauges.find(name);
    return it != m_gauges.end() ? it->second.value.load() : 0.0;
}

void MetricsService::observeHistogram(const std::string& name, double value) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto& hist = m_histograms[name];
    if (hist.buckets.empty()) {
        hist = createHistogram(name);
    }
    
    hist.count++;
    hist.sum += value;
    
    // Update bucket counts
    for (size_t i = 0; i < hist.buckets.size(); ++i) {
        if (value <= hist.buckets[i]) {
            hist.bucketCounts[i]++;
            break;
        }
    }
}

MetricsService::Histogram MetricsService::getHistogram(const std::string& name) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_histograms.find(name);
    if (it != m_histograms.end()) {
        return it->second;
    }
    return {};
}

std::string MetricsService::exportPrometheus() const {
    std::ostringstream oss;
    
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        // Export counters
        for (const auto& [name, counter] : m_counters) {
            oss << "# TYPE " << name << " counter\n";
            oss << name << " " << counter.value.load() << "\n";
        }
        
        // Export gauges
        for (const auto& [name, gauge] : m_gauges) {
            oss << "# TYPE " << name << " gauge\n";
            oss << name << " " << std::fixed << std::setprecision(2) 
                << gauge.value.load() << "\n";
        }
        
        // Export histograms
        for (const auto& [name, hist] : m_histograms) {
            oss << "# TYPE " << name << " histogram\n";
            for (size_t i = 0; i < hist.buckets.size(); ++i) {
                oss << name << "_bucket{le=\"" << hist.buckets[i] << "\"} " 
                    << hist.bucketCounts[i].load() << "\n";
            }
            oss << name << "_bucket{le=\"+Inf\"} " << hist.count.load() << "\n";
            oss << name << "_sum " << std::fixed << std::setprecision(2) 
                << hist.sum.load() << "\n";
            oss << name << "_count " << hist.count.load() << "\n";
        }
    }
    
    return oss.str();
}

std::string MetricsService::exportJSON() const {
    std::ostringstream oss;
    oss << "{\n";
    
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        
        oss << "  \"counters\": {\n";
        bool first = true;
        for (const auto& [name, counter] : m_counters) {
            if (!first) oss << ",\n";
            oss << "    \"" << name << "\": " << counter.value.load();
            first = false;
        }
        oss << "\n  },\n";
        
        oss << "  \"gauges\": {\n";
        first = true;
        for (const auto& [name, gauge] : m_gauges) {
            if (!first) oss << ",\n";
            oss << "    \"" << name << "\": " << std::fixed << std::setprecision(2) 
                << gauge.value.load();
            first = false;
        }
        oss << "\n  }\n";
    }
    
    oss << "}\n";
    return oss.str();
}

MetricsService::Histogram MetricsService::createHistogram(const std::string& name) {
    Histogram hist;
    hist.name = name;
    hist.buckets = {0.005, 0.01, 0.025, 0.05, 0.1, 0.25, 0.5, 1.0, 2.5, 5.0, 10.0};
    hist.bucketCounts.resize(hist.buckets.size());
    for (auto& count : hist.bucketCounts) {
        count = 0;
    }
    return hist;
}

MetricsService::Timer::Timer(MetricsService* service, const std::string& histogramName)
    : m_service(service)
    , m_histogramName(histogramName)
    , m_start(std::chrono::steady_clock::now())
{
}

MetricsService::Timer::~Timer() {
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - m_start
    ).count();
    m_service->observeHistogram(m_histogramName, elapsed / 1000.0);
}

} // namespace snakegame

