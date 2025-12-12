#include "DBPool.hpp"
#include "core/Logger.hpp"
#include "../services/DBClient.hpp"

namespace snakegame {

DBPool::DBPool(const std::string& host, int port, const std::string& database,
               const std::string& user, const std::string& password,
               size_t poolSize, size_t maxPoolSize)
    : m_host(host)
    , m_port(port)
    , m_database(database)
    , m_user(user)
    , m_password(password)
    , m_poolSize(poolSize)
    , m_maxPoolSize(maxPoolSize)
{
    initializePool();
}

DBPool::~DBPool() {
    std::lock_guard<std::mutex> lock(m_mutex);
    while (!m_pool.empty()) {
        m_pool.pop();
    }
}

void DBPool::initializePool() {
    for (size_t i = 0; i < m_poolSize; ++i) {
        auto client = createConnection();
        if (client && client->isConnected()) {
            m_pool.push(client);
        }
    }
    LOG_INFO("Database pool initialized with {} connections", m_pool.size());
}

std::shared_ptr<DBClient> DBPool::createConnection() {
    auto client = std::make_shared<DBClient>(m_host, m_port, m_database, m_user, m_password);
    if (client->connect()) {
        return client;
    }
    return nullptr;
}

std::shared_ptr<DBClient> DBPool::acquire() {
    std::unique_lock<std::mutex> lock(m_mutex);
    
    m_condition.wait(lock, [this] { 
        return !m_pool.empty() || m_activeConnections < m_maxPoolSize; 
    });
    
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

void DBPool::release(std::shared_ptr<DBClient> client) {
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

bool DBPool::healthCheck() {
    auto client = acquire();
    if (!client) {
        return false;
    }
    
    bool healthy = client->isConnected();
    release(client);
    return healthy;
}

size_t DBPool::getAvailableConnections() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_pool.size();
}

} // namespace snakegame

