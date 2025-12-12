#include "WorldStateVersion.hpp"
#include "core/Logger.hpp"
#include "core/Time.hpp"
#include <algorithm>

namespace snakegame {

WorldStateVersion::WorldStateVersion() {
}

WorldStateVersion::~WorldStateVersion() {
}

int64_t WorldStateVersion::createVersion(const std::vector<uint8_t>& stateData) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    m_latestVersion++;
    
    StateVersion version;
    version.version = m_latestVersion;
    version.timestamp = Time::now().time_since_epoch().count();
    version.stateData = stateData;
    
    m_versions[m_latestVersion] = version;
    
    // Cleanup old versions
    if (m_versions.size() > MAX_VERSIONS) {
        auto oldest = std::min_element(m_versions.begin(), m_versions.end(),
            [](const auto& a, const auto& b) {
                return a.second.version < b.second.version;
            });
        if (oldest != m_versions.end()) {
            m_versions.erase(oldest);
        }
    }
    
    return m_latestVersion;
}

bool WorldStateVersion::getVersion(int64_t version, std::vector<uint8_t>& stateData) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_versions.find(version);
    if (it != m_versions.end()) {
        stateData = it->second.stateData;
        return true;
    }
    
    return false;
}

void WorldStateVersion::recordClientVersion(const std::string& clientId, int64_t version) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_clientVersions[clientId] = version;
}

int64_t WorldStateVersion::getClientVersion(const std::string& clientId) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_clientVersions.find(clientId);
    return it != m_clientVersions.end() ? it->second : 0;
}

std::vector<std::string> WorldStateVersion::getClientsBehind(int64_t minVersion) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::vector<std::string> behind;
    for (const auto& [clientId, version] : m_clientVersions) {
        if (version < minVersion) {
            behind.push_back(clientId);
        }
    }
    
    return behind;
}

void WorldStateVersion::cleanup(int64_t currentVersion, int64_t keepVersions) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    int64_t minVersion = currentVersion - keepVersions;
    
    auto it = m_versions.begin();
    while (it != m_versions.end()) {
        if (it->second.version < minVersion) {
            it = m_versions.erase(it);
        } else {
            ++it;
        }
    }
}

size_t WorldStateVersion::getVersionCount() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_versions.size();
}

} // namespace snakegame

