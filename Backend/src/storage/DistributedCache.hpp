#pragma once

#include "RedisPool.hpp"
#include <string>
#include <memory>
#include <unordered_map>
#include <mutex>
#include <chrono>
#include <functional>

namespace snakegame {

/**
 * DistributedCache - Distributed caching layer with TTL support
 */
class DistributedCache {
public:
    DistributedCache(std::shared_ptr<RedisPool> redisPool);
    ~DistributedCache();

    // Cache operations
    bool set(const std::string& key, const std::string& value, int ttl = 0);
    std::string get(const std::string& key);
    bool del(const std::string& key);
    bool exists(const std::string& key);

    // Hash operations
    bool hset(const std::string& key, const std::string& field, const std::string& value);
    std::string hget(const std::string& key, const std::string& field);
    std::unordered_map<std::string, std::string> hgetall(const std::string& key);

    // Local cache layer (L1 cache)
    void enableLocalCache(size_t maxSize = 1000, int ttl = 60);
    void clearLocalCache();

    // Statistics
    size_t getHitCount() const { return m_hitCount; }
    size_t getMissCount() const { return m_missCount; }
    double getHitRate() const;

private:
    struct LocalCacheEntry {
        std::string value;
        std::chrono::steady_clock::time_point expiry;
    };

    std::shared_ptr<RedisPool> m_redisPool;
    std::unordered_map<std::string, LocalCacheEntry> m_localCache;
    mutable std::mutex m_localCacheMutex;
    bool m_localCacheEnabled{false};
    size_t m_localCacheMaxSize{1000};
    int m_localCacheTTL{60};
    
    std::atomic<size_t> m_hitCount{0};
    std::atomic<size_t> m_missCount{0};

    bool isLocalCacheEntryValid(const LocalCacheEntry& entry) const;
    void evictLocalCacheIfNeeded();
};

} // namespace snakegame

