#include "LatencyCompensator.hpp"
#include "core/Logger.hpp"
#include "core/Time.hpp"
#include <algorithm>
#include <climits>

namespace snakegame {

LatencyCompensator::LatencyCompensator() {
}

LatencyCompensator::~LatencyCompensator() {
}

void LatencyCompensator::addSnapshot(int64_t timestamp, const std::vector<uint8_t>& state) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    Snapshot snapshot;
    snapshot.timestamp = timestamp;
    snapshot.state = state;
    
    m_snapshots.push_back(snapshot);
    
    // Keep snapshots sorted by timestamp
    std::sort(m_snapshots.begin(), m_snapshots.end(),
        [](const Snapshot& a, const Snapshot& b) {
            return a.timestamp < b.timestamp;
        });
    
    // Limit snapshot count
    if (m_snapshots.size() > MAX_SNAPSHOTS) {
        m_snapshots.pop_front();
    }
}

LatencyCompensator::Snapshot LatencyCompensator::getSnapshotAt(int64_t timestamp) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_snapshots.empty()) {
        return {};
    }
    
    // Find closest snapshot
    auto it = std::lower_bound(m_snapshots.begin(), m_snapshots.end(), timestamp,
        [](const Snapshot& snap, int64_t ts) {
            return snap.timestamp < ts;
        });
    
    if (it == m_snapshots.end()) {
        return m_snapshots.back();
    }
    
    if (it == m_snapshots.begin()) {
        return *it;
    }
    
    // Interpolate between two snapshots
    auto prev = it - 1;
    if (timestamp - prev->timestamp < it->timestamp - timestamp) {
        return *prev;
    }
    return *it;
}

LatencyCompensator::Snapshot LatencyCompensator::getLatestSnapshot() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_snapshots.empty()) {
        return {};
    }
    
    return m_snapshots.back();
}

void LatencyCompensator::recordRoundTripTime(int64_t rtt) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    m_rttSamples.push_back(rtt);
    if (m_rttSamples.size() > MAX_RTT_SAMPLES) {
        m_rttSamples.pop_front();
    }
    
    // Calculate average
    int64_t sum = 0;
    for (int64_t sample : m_rttSamples) {
        sum += sample;
    }
    m_averageRTT = sum / m_rttSamples.size();
    m_estimatedLatency = m_averageRTT / 2; // One-way latency
}

LatencyCompensator::Snapshot LatencyCompensator::interpolate(int64_t targetTimestamp) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_snapshots.size() < 2) {
        return getLatestSnapshot();
    }
    
    // Find surrounding snapshots
    auto it = std::lower_bound(m_snapshots.begin(), m_snapshots.end(), targetTimestamp,
        [](const Snapshot& snap, int64_t ts) {
            return snap.timestamp < ts;
        });
    
    if (it == m_snapshots.end() || it == m_snapshots.begin()) {
        return getLatestSnapshot();
    }
    
    auto prev = it - 1;
    int64_t timeDiff = it->timestamp - prev->timestamp;
    if (timeDiff == 0) {
        return *prev;
    }
    
    // TODO: Implement actual interpolation
    // For now, return the closest snapshot
    int64_t targetDiff = targetTimestamp - prev->timestamp;
    if (targetDiff < timeDiff / 2) {
        return *prev;
    }
    return *it;
}

void LatencyCompensator::cleanup(int64_t currentTime, int64_t maxAge) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    while (!m_snapshots.empty() && 
           currentTime - m_snapshots.front().timestamp > maxAge) {
        m_snapshots.pop_front();
    }
}

} // namespace snakegame

