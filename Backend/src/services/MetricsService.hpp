#pragma once

#include <string>
#include <unordered_map>
#include <atomic>
#include <mutex>
#include <vector>
#include <functional>
#include <chrono>

namespace snakegame {

/**
 * MetricsService - Prometheus-style metrics exporter
 */
class MetricsService {
public:
    struct Counter {
        std::atomic<int64_t> value{0};
        std::string name;
        std::string help;
        std::vector<std::string> labels;
    };

    struct Gauge {
        std::atomic<double> value{0.0};
        std::string name;
        std::string help;
    };

    struct Histogram {
        std::vector<double> buckets;
        std::vector<std::atomic<int64_t>> bucketCounts;
        std::atomic<int64_t> count{0};
        std::atomic<double> sum{0.0};
        std::string name;
        std::string help;
    };

    MetricsService();
    ~MetricsService();

    // Counter operations
    void incrementCounter(const std::string& name, int64_t value = 1);
    void setCounter(const std::string& name, int64_t value);
    int64_t getCounter(const std::string& name) const;

    // Gauge operations
    void setGauge(const std::string& name, double value);
    void incrementGauge(const std::string& name, double value = 1.0);
    void decrementGauge(const std::string& name, double value = 1.0);
    double getGauge(const std::string& name) const;

    // Histogram operations
    void observeHistogram(const std::string& name, double value);
    Histogram getHistogram(const std::string& name) const;

    // Export
    std::string exportPrometheus() const;
    std::string exportJSON() const;

    // Timer helper
    class Timer {
    public:
        Timer(MetricsService* service, const std::string& histogramName);
        ~Timer();

    private:
        MetricsService* m_service;
        std::string m_histogramName;
        std::chrono::steady_clock::time_point m_start;
    };

private:
    mutable std::mutex m_mutex;
    std::unordered_map<std::string, Counter> m_counters;
    std::unordered_map<std::string, Gauge> m_gauges;
    std::unordered_map<std::string, Histogram> m_histograms;

    Histogram createHistogram(const std::string& name);
};

} // namespace snakegame

