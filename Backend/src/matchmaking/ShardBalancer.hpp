#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <cstdint>
#include <mutex>
#include <algorithm>
#include "RoomAllocator.hpp"

namespace snakegame {

/**
 * ShardBalancer - Hot-shard redistribution logic for load balancing
 */
class ShardBalancer {
public:
    struct Shard {
        std::string id;
        std::string regionId;
        int32_t currentLoad{0};
        int32_t maxCapacity{1000};
        int32_t activeRooms{0};
        bool isHealthy{true};
    };

    ShardBalancer();
    ~ShardBalancer();

    // Shard management
    void addShard(const Shard& shard);
    void removeShard(const std::string& shardId);
    Shard getShard(const std::string& shardId) const;

    // Load balancing
    std::string selectShard(const std::string& regionId) const;
    std::string selectShardForRoom() const;
    void updateShardLoad(const std::string& shardId, int32_t load);

    // Redistribution
    std::vector<std::string> getOverloadedShards(double threshold = 0.8) const;
    std::vector<std::string> getUnderloadedShards(double threshold = 0.3) const;
    bool needsRedistribution() const;

    // Health checks
    void markShardUnhealthy(const std::string& shardId);
    void markShardHealthy(const std::string& shardId);
    std::vector<std::string> getHealthyShards() const;

    // Statistics
    size_t getShardCount() const { return m_shards.size(); }
    int32_t getTotalLoad() const;
    double getAverageLoad() const;

private:
    mutable std::mutex m_mutex;
    std::unordered_map<std::string, Shard> m_shards;
    std::unordered_map<std::string, std::vector<std::string>> m_regionShards;
    
    double getLoadRatio(const Shard& shard) const;
};

} // namespace snakegame

