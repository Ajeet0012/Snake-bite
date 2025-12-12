#include "ShardBalancer.hpp"
#include "core/Logger.hpp"
#include <numeric>
#include <limits>
#include <algorithm>

namespace snakegame {

ShardBalancer::ShardBalancer() {
}

ShardBalancer::~ShardBalancer() {
}

void ShardBalancer::addShard(const Shard& shard) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_shards[shard.id] = shard;
    m_regionShards[shard.regionId].push_back(shard.id);
    LOG_INFO("Added shard: {} in region {}", shard.id, shard.regionId);
}

void ShardBalancer::removeShard(const std::string& shardId) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_shards.find(shardId);
    if (it != m_shards.end()) {
        std::string regionId = it->second.regionId;
        m_shards.erase(it);
        
        auto& regionShards = m_regionShards[regionId];
        regionShards.erase(
            std::remove(regionShards.begin(), regionShards.end(), shardId),
            regionShards.end()
        );
    }
}

ShardBalancer::Shard ShardBalancer::getShard(const std::string& shardId) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_shards.find(shardId);
    if (it != m_shards.end()) {
        return it->second;
    }
    return {};
}

std::string ShardBalancer::selectShard(const std::string& regionId) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_regionShards.find(regionId);
    if (it == m_regionShards.end() || it->second.empty()) {
        // Fallback to any healthy shard
        return selectShardForRoom();
    }
    
    // Find least loaded shard in region
    std::string bestShard;
    double minLoadRatio = std::numeric_limits<double>::max();
    
    for (const std::string& shardId : it->second) {
        auto shardIt = m_shards.find(shardId);
        if (shardIt != m_shards.end() && shardIt->second.isHealthy) {
            double loadRatio = getLoadRatio(shardIt->second);
            if (loadRatio < minLoadRatio) {
                minLoadRatio = loadRatio;
                bestShard = shardId;
            }
        }
    }
    
    return bestShard;
}

std::string ShardBalancer::selectShardForRoom() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_shards.empty()) {
        return "";
    }
    
    std::string bestShard;
    double minLoadRatio = std::numeric_limits<double>::max();
    
    for (const auto& [id, shard] : m_shards) {
        if (!shard.isHealthy) {
            continue;
        }
        
        double loadRatio = getLoadRatio(shard);
        if (loadRatio < minLoadRatio) {
            minLoadRatio = loadRatio;
            bestShard = id;
        }
    }
    
    return bestShard;
}

void ShardBalancer::updateShardLoad(const std::string& shardId, int32_t load) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_shards.find(shardId);
    if (it != m_shards.end()) {
        it->second.currentLoad = load;
    }
}

std::vector<std::string> ShardBalancer::getOverloadedShards(double threshold) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::vector<std::string> overloaded;
    for (const auto& [id, shard] : m_shards) {
        if (getLoadRatio(shard) > threshold) {
            overloaded.push_back(id);
        }
    }
    
    return overloaded;
}

std::vector<std::string> ShardBalancer::getUnderloadedShards(double threshold) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::vector<std::string> underloaded;
    for (const auto& [id, shard] : m_shards) {
        if (getLoadRatio(shard) < threshold && shard.isHealthy) {
            underloaded.push_back(id);
        }
    }
    
    return underloaded;
}

bool ShardBalancer::needsRedistribution() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_shards.size() < 2) {
        return false;
    }
    
    auto overloaded = getOverloadedShards(0.8);
    auto underloaded = getUnderloadedShards(0.3);
    
    return !overloaded.empty() && !underloaded.empty();
}

void ShardBalancer::markShardUnhealthy(const std::string& shardId) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_shards.find(shardId);
    if (it != m_shards.end()) {
        it->second.isHealthy = false;
        LOG_WARN("Shard {} marked as unhealthy", shardId);
    }
}

void ShardBalancer::markShardHealthy(const std::string& shardId) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_shards.find(shardId);
    if (it != m_shards.end()) {
        it->second.isHealthy = true;
        LOG_INFO("Shard {} marked as healthy", shardId);
    }
}

std::vector<std::string> ShardBalancer::getHealthyShards() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::vector<std::string> healthy;
    for (const auto& [id, shard] : m_shards) {
        if (shard.isHealthy) {
            healthy.push_back(id);
        }
    }
    
    return healthy;
}

int32_t ShardBalancer::getTotalLoad() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    int32_t total = 0;
    for (const auto& [id, shard] : m_shards) {
        total += shard.currentLoad;
    }
    
    return total;
}

double ShardBalancer::getAverageLoad() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_shards.empty()) {
        return 0.0;
    }
    
    double totalRatio = 0.0;
    for (const auto& [id, shard] : m_shards) {
        totalRatio += getLoadRatio(shard);
    }
    
    return totalRatio / m_shards.size();
}

double ShardBalancer::getLoadRatio(const Shard& shard) const {
    if (shard.maxCapacity == 0) {
        return 1.0;
    }
    return shard.currentLoad / static_cast<double>(shard.maxCapacity);
}

} // namespace snakegame

