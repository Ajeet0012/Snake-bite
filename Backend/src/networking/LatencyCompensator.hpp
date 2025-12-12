#pragma once

#include <cstdint>
#include <chrono>
#include <unordered_map>
#include <deque>
#include <mutex>
#include "core/Time.hpp"

namespace snakegame {

/**
 * LatencyCompensator - Client-side prediction and lag compensation
 */
class LatencyCompensator {
public:
    struct Snapshot {
        int64_t timestamp;
        std::vector<uint8_t> state;
    };

    LatencyCompensator();
    ~LatencyCompensator();

    // Snapshot management
    void addSnapshot(int64_t timestamp, const std::vector<uint8_t>& state);
    Snapshot getSnapshotAt(int64_t timestamp) const;
    Snapshot getLatestSnapshot() const;

    // Latency estimation
    void recordRoundTripTime(int64_t rtt);
    int64_t getEstimatedLatency() const { return m_estimatedLatency; }
    int64_t getAverageRTT() const { return m_averageRTT; }

    // Interpolation
    Snapshot interpolate(int64_t targetTimestamp) const;

    // Cleanup old snapshots
    void cleanup(int64_t currentTime, int64_t maxAge = 5000);

private:
    mutable std::mutex m_mutex;
    std::deque<Snapshot> m_snapshots;
    int64_t m_estimatedLatency{0};
    int64_t m_averageRTT{0};
    std::deque<int64_t> m_rttSamples;
    static constexpr size_t MAX_SNAPSHOTS = 100;
    static constexpr size_t MAX_RTT_SAMPLES = 50;
};

} // namespace snakegame

