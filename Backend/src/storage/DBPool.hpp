#pragma once

#include "../services/DBClient.hpp"
#include <memory>
#include <vector>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>

namespace snakegame {

/**
 * DBPool - Connection pool for database operations
 */
class DBPool {
public:
    DBPool(const std::string& host, int port, const std::string& database,
           const std::string& user, const std::string& password,
           size_t poolSize = 10, size_t maxPoolSize = 50);
    ~DBPool();

    // Connection management
    std::shared_ptr<DBClient> acquire();
    void release(std::shared_ptr<DBClient> client);

    // Health check
    bool healthCheck();

    // Statistics
    size_t getActiveConnections() const { return m_activeConnections; }
    size_t getAvailableConnections() const;
    size_t getTotalConnections() const { return m_pool.size(); }

private:
    std::string m_host;
    int m_port;
    std::string m_database;
    std::string m_user;
    std::string m_password;
    size_t m_poolSize;
    size_t m_maxPoolSize;

    std::queue<std::shared_ptr<DBClient>> m_pool;
    mutable std::mutex m_mutex;
    std::condition_variable m_condition;
    std::atomic<size_t> m_activeConnections{0};

    std::shared_ptr<DBClient> createConnection();
    void initializePool();
};

} // namespace snakegame

