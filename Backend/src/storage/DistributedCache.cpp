#include "DistributedCache.hpp"
#include "core/Logger.hpp"
#include <algorithm>
#include <chrono>

namespace snakegame {

DistributedCache::DistributedCache(std::shared_ptr<RedisPool> redisPool)
    : m_redisPool(redisPool)
{
}

DistributedCache::~DistributedCache() {
}

bool DistributedCache::set(const std::string& key, const std::string& value, int ttl) {
    // Update local cache if enabled
    if (m_localCacheEnabled) {
        std::lock_guard<std::mutex> lock(m_localCacheMutex);
        evictLocalCacheIfNeeded();
        
        LocalCacheEntry entry;
        entry.value = value;
        entry.expiry = std::chrono::steady_clock::now() + std::chrono::seconds(ttl > 0 ? ttl : m_localCacheTTL);
        m_localCache[key] = entry;
    }
    
    // Update distributed cache
    auto client = m_redisPool->acquire();
    if (!client) {
        return false;
    }
    
    bool success = client->set(key, value, ttl);
    m_redisPool->release(client);
    
    return success;
}

std::string DistributedCache::get(const std::string& key) {
    // Check local cache first
    if (m_localCacheEnabled) {
        std::lock_guard<std::mutex> lock(m_localCacheMutex);
        auto it = m_localCache.find(key);
        if (it != m_localCache.end() && isLocalCacheEntryValid(it->second)) {
            m_hitCount++;
            return it->second.value;
        }
    }
    
    // Check distributed cache
    auto client = m_redisPool->acquire();
    if (!client) {
        m_missCount++;
        return "";
    }
    
    std::string value = client->get(key);
    m_redisPool->release(client);
    
    if (!value.empty()) {
        m_hitCount++;
        
        // Update local cache
        if (m_localCacheEnabled) {
            std::lock_guard<std::mutex> lock(m_localCacheMutex);
            LocalCacheEntry entry;
            entry.value = value;
            entry.expiry = std::chrono::steady_clock::now() + std::chrono::seconds(m_localCacheTTL);
            m_localCache[key] = entry;
        }
    } else {
        m_missCount++;
    }
    
    return value;
}

bool DistributedCache::del(const std::string& key) {
    // Remove from local cache
    if (m_localCacheEnabled) {
        std::lock_guard<std::mutex> lock(m_localCacheMutex);
        m_localCache.erase(key);
    }
    
    // Remove from distributed cache
    auto client = m_redisPool->acquire();
    if (!client) {
        return false;
    }
    
    bool success = client->del(key);
    m_redisPool->release(client);
    
    return success;
}

bool DistributedCache::exists(const std::string& key) {
    // Check local cache
    if (m_localCacheEnabled) {
        std::lock_guard<std::mutex> lock(m_localCacheMutex);
        auto it = m_localCache.find(key);
        if (it != m_localCache.end() && isLocalCacheEntryValid(it->second)) {
            return true;
        }
    }
    
    // Check distributed cache
    auto client = m_redisPool->acquire();
    if (!client) {
        return false;
    }
    
    bool exists = client->exists(key);
    m_redisPool->release(client);
    
    return exists;
}

bool DistributedCache::hset(const std::string& key, const std::string& field, const std::string& value) {
    auto client = m_redisPool->acquire();
    if (!client) {
        return false;
    }
    
    bool success = client->hset(key, field, value);
    m_redisPool->release(client);
    
    return success;
}

std::string DistributedCache::hget(const std::string& key, const std::string& field) {
    auto client = m_redisPool->acquire();
    if (!client) {
        return "";
    }
    
    std::string value = client->hget(key, field);
    m_redisPool->release(client);
    
    return value;
}

std::unordered_map<std::string, std::string> DistributedCache::hgetall(const std::string& key) {
    auto client = m_redisPool->acquire();
    if (!client) {
        return {};
    }
    
    auto result = client->hgetall(key);
    m_redisPool->release(client);
    
    return result;
}

void DistributedCache::enableLocalCache(size_t maxSize, int ttl) {
    std::lock_guard<std::mutex> lock(m_localCacheMutex);
    m_localCacheEnabled = true;
    m_localCacheMaxSize = maxSize;
    m_localCacheTTL = ttl;
}

void DistributedCache::clearLocalCache() {
    std::lock_guard<std::mutex> lock(m_localCacheMutex);
    m_localCache.clear();
}

double DistributedCache::getHitRate() const {
    size_t total = m_hitCount + m_missCount;
    if (total == 0) {
        return 0.0;
    }
    return static_cast<double>(m_hitCount) / total;
}

bool DistributedCache::isLocalCacheEntryValid(const LocalCacheEntry& entry) const {
    return std::chrono::steady_clock::now() < entry.expiry;
}

void DistributedCache::evictLocalCacheIfNeeded() {
    if (m_localCache.size() < m_localCacheMaxSize) {
        return;
    }
    
    // Remove expired entries first
    auto it = m_localCache.begin();
    while (it != m_localCache.end()) {
        if (!isLocalCacheEntryValid(it->second)) {
            it = m_localCache.erase(it);
        } else {
            ++it;
        }
    }
    
    // If still over limit, remove oldest entries
    if (m_localCache.size() >= m_localCacheMaxSize) {
        // Simple eviction: remove first 10% of entries
        size_t toRemove = m_localCache.size() / 10;
        auto it = m_localCache.begin();
        for (size_t i = 0; i < toRemove && it != m_localCache.end(); ++i) {
            it = m_localCache.erase(it);
        }
    }
}

} // namespace snakegame

