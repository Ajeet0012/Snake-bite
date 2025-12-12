#include "RedisPool.hpp"
#include "core/Logger.hpp"
#include "../services/RedisClient.hpp"
#include <queue>
#include <condition_variable>

namespace snakegame {

RedisPool::RedisPool(const std::string& host, int port, const std::string& password,
                     size_t poolSize, size_t maxPoolSize)
    : m_host(host)
    , m_port(port)
    , m_password(password)
    , m_poolSize(poolSize)
    , m_maxPoolSize(maxPoolSize)
{
    initializePool();
}

RedisPool::~RedisPool() {
    std::lock_guard<std::mutex> lock(m_mutex);
    while (!m_pool.empty()) {
        m_pool.pop();
    }
}

void RedisPool::initializePool() {
    for (size_t i = 0; i < m_poolSize; ++i) {
        auto client = createConnection();
        if (client && client->isConnected()) {
            m_pool.push(client);
        }
    }
    LOG_INFO("Redis pool initialized with {} connections", m_pool.size());
}

std::shared_ptr<RedisClient> RedisPool::createConnection() {
    auto client = std::make_shared<RedisClient>(m_host, m_port, m_password);
    if (client->connect()) {
        return client;
    }
    return nullptr;
}

std::shared_ptr<RedisClient> RedisPool::acquire() {
    std::unique_lock<std::mutex> lock(m_mutex);
    
    // Wait for available connection
    m_condition.wait(lock, [this] { return !m_pool.empty() || m_activeConnections < m_maxPoolSize; });
    
    if (!m_pool.empty()) {
        auto client = m_pool.front();
        m_pool.pop();
        m_activeConnections++;
        return client;
    }
    
    // Create new connection if under max
    if (m_activeConnections < m_maxPoolSize) {
        m_activeConnections++;
        lock.unlock();
        return createConnection();
    }
    
    return nullptr;
}

void RedisPool::release(std::shared_ptr<RedisClient> client) {
    if (!client) {
        return;
    }
    
    std::lock_guard<std::mutex> lock(m_mutex);
    
    // Check if connection is still valid
    if (client->isConnected()) {
        m_pool.push(client);
    } else {
        // Try to reconnect
        if (client->connect()) {
            m_pool.push(client);
        }
    }
    
    m_activeConnections--;
    m_condition.notify_one();
}

template<typename Callback>
void RedisPool::executeAsync(std::function<void(std::shared_ptr<RedisClient>)> operation, Callback callback) {
    // TODO: Implement async execution with thread pool
    auto client = acquire();
    if (client) {
        operation(client);
        release(client);
        if (callback) {
            callback();
        }
    }
}

size_t RedisPool::getAvailableConnections() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_pool.size();
}

bool RedisPool::healthCheck() {
    auto client = acquire();
    if (!client) {
        return false;
    }
    
    bool healthy = client->isConnected();
    release(client);
    return healthy;
}

} // namespace snakegame

