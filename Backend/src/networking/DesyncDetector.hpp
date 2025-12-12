#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>
#include <mutex>
#include "core/Time.hpp"

namespace snakegame {

/**
 * DesyncDetector - Detects desynchronization between client and server
 */
class DesyncDetector {
public:
    struct StateHash {
        int64_t timestamp;
        uint64_t hash;
    };

    DesyncDetector();
    ~DesyncDetector();

    // State tracking
    uint64_t computeStateHash(const std::vector<uint8_t>& state);
    void recordServerState(int64_t timestamp, uint64_t hash);
    void recordClientState(const std::string& clientId, int64_t timestamp, uint64_t hash);

    // Desync detection
    bool checkDesync(const std::string& clientId, int64_t timestamp, uint64_t clientHash);
    std::vector<std::string> getDesyncedClients() const;

    // Reconciliation
    void requestStateSync(const std::string& clientId);
    bool needsStateSync(const std::string& clientId) const;

    // Statistics
    size_t getDesyncCount(const std::string& clientId) const;
    void resetDesyncCount(const std::string& clientId);

private:
    mutable std::mutex m_mutex;
    std::unordered_map<int64_t, uint64_t> m_serverStates;
    std::unordered_map<std::string, std::vector<StateHash>> m_clientStates;
    std::unordered_map<std::string, size_t> m_desyncCounts;
    std::unordered_map<std::string, bool> m_syncRequests;
    
    static constexpr size_t MAX_STATE_HISTORY = 100;
    static constexpr uint64_t DESYNC_THRESHOLD = 0; // Exact match required
};

} // namespace snakegame

