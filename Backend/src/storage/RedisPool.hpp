#pragma once

#include "../services/RedisClient.hpp"
#include <memory>
#include <vector>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <thread>

namespace snakegame {

/**
 * RedisPool - Connection pool for Redis with async operations
 */
class RedisPool {
public:
    RedisPool(const std::string& host, int port, const std::string& password,
              size_t poolSize = 10, size_t maxPoolSize = 50);
    ~RedisPool();

    // Connection management
    std::shared_ptr<RedisClient> acquire();
    void release(std::shared_ptr<RedisClient> client);

    // Async operations
    template<typename Callback>
    void executeAsync(std::function<void(std::shared_ptr<RedisClient>)> operation, Callback callback);

    // Statistics
    size_t getActiveConnections() const { return m_activeConnections; }
    size_t getAvailableConnections() const;
    size_t getTotalConnections() const { return m_pool.size(); }

    // Health check
    bool healthCheck();

private:
    std::string m_host;
    int m_port;
    std::string m_password;
    size_t m_poolSize;
    size_t m_maxPoolSize;

    std::queue<std::shared_ptr<RedisClient>> m_pool;
    mutable std::mutex m_mutex;
    std::condition_variable m_condition;
    std::atomic<size_t> m_activeConnections{0};

    std::shared_ptr<RedisClient> createConnection();
    void initializePool();
};

} // namespace snakegame

