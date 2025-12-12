#include "DesyncDetector.hpp"
#include "core/Logger.hpp"
#include "core/Time.hpp"
#include <functional>
#include <algorithm>
#include <cmath>

namespace snakegame {

DesyncDetector::DesyncDetector() {
}

DesyncDetector::~DesyncDetector() {
}

uint64_t DesyncDetector::computeStateHash(const std::vector<uint8_t>& state) {
    // Simple hash function (FNV-1a)
    uint64_t hash = 14695981039346656037ULL;
    for (uint8_t byte : state) {
        hash ^= byte;
        hash *= 1099511628211ULL;
    }
    return hash;
}

void DesyncDetector::recordServerState(int64_t timestamp, uint64_t hash) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    m_serverStates[timestamp] = hash;
    
    // Cleanup old states
    if (m_serverStates.size() > MAX_STATE_HISTORY) {
        auto it = m_serverStates.begin();
        m_serverStates.erase(it);
    }
}

void DesyncDetector::recordClientState(const std::string& clientId, int64_t timestamp, uint64_t hash) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    StateHash stateHash;
    stateHash.timestamp = timestamp;
    stateHash.hash = hash;
    
    m_clientStates[clientId].push_back(stateHash);
    
    // Limit history
    if (m_clientStates[clientId].size() > MAX_STATE_HISTORY) {
        m_clientStates[clientId].erase(m_clientStates[clientId].begin());
    }
}

bool DesyncDetector::checkDesync(const std::string& clientId, int64_t timestamp, uint64_t clientHash) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    // Find server state at this timestamp
    auto serverIt = m_serverStates.find(timestamp);
    if (serverIt == m_serverStates.end()) {
        // Find closest server state
        int64_t minDiff = INT64_MAX;
        uint64_t serverHash = 0;
        bool found = false;
        
        for (const auto& [ts, hash] : m_serverStates) {
            int64_t diff = std::abs(ts - timestamp);
            if (diff < minDiff) {
                minDiff = diff;
                serverHash = hash;
                found = true;
            }
        }
        
        if (!found) {
            return false; // No server state to compare
        }
        
        if (serverHash != clientHash) {
            m_desyncCounts[clientId]++;
            LOG_WARN("Desync detected for client {}: server={}, client={}", 
                     clientId, serverHash, clientHash);
            return true;
        }
    } else {
        if (serverIt->second != clientHash) {
            m_desyncCounts[clientId]++;
            LOG_WARN("Desync detected for client {}: server={}, client={}", 
                     clientId, serverIt->second, clientHash);
            return true;
        }
    }
    
    return false;
}

std::vector<std::string> DesyncDetector::getDesyncedClients() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::vector<std::string> desynced;
    for (const auto& [clientId, count] : m_desyncCounts) {
        if (count > 0) {
            desynced.push_back(clientId);
        }
    }
    
    return desynced;
}

void DesyncDetector::requestStateSync(const std::string& clientId) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_syncRequests[clientId] = true;
}

bool DesyncDetector::needsStateSync(const std::string& clientId) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_syncRequests.find(clientId);
    return it != m_syncRequests.end() && it->second;
}

size_t DesyncDetector::getDesyncCount(const std::string& clientId) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_desyncCounts.find(clientId);
    return it != m_desyncCounts.end() ? it->second : 0;
}

void DesyncDetector::resetDesyncCount(const std::string& clientId) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_desyncCounts[clientId] = 0;
    m_syncRequests[clientId] = false;
}

} // namespace snakegame

