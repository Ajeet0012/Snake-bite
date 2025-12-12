#pragma once

#include <cstdint>
#include <unordered_map>
#include <string>
#include <mutex>
#include <vector>

namespace snakegame {

/**
 * WorldStateVersion - Manages world state versioning for rollback and reconciliation
 */
class WorldStateVersion {
public:
    struct StateVersion {
        int64_t version;
        int64_t timestamp;
        std::vector<uint8_t> stateData;
    };

    WorldStateVersion();
    ~WorldStateVersion();

    // Version management
    int64_t createVersion(const std::vector<uint8_t>& stateData);
    bool getVersion(int64_t version, std::vector<uint8_t>& stateData) const;
    int64_t getLatestVersion() const { return m_latestVersion; }

    // Client synchronization
    void recordClientVersion(const std::string& clientId, int64_t version);
    int64_t getClientVersion(const std::string& clientId) const;
    std::vector<std::string> getClientsBehind(int64_t minVersion) const;

    // Cleanup
    void cleanup(int64_t currentVersion, int64_t keepVersions = 100);

    // Statistics
    size_t getVersionCount() const;
    size_t getClientCount() const { return m_clientVersions.size(); }

private:
    mutable std::mutex m_mutex;
    std::unordered_map<int64_t, StateVersion> m_versions;
    std::unordered_map<std::string, int64_t> m_clientVersions;
    int64_t m_latestVersion{0};
    
    static constexpr size_t MAX_VERSIONS = 1000;
};

} // namespace snakegame

