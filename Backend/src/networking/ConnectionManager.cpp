#include "ConnectionManager.hpp"
#include "WebSocketConnection.hpp"
#include "core/Logger.hpp"
#include <sstream>
#include <iomanip>

namespace snakegame {

ConnectionManager::ConnectionManager() {
}

ConnectionManager::~ConnectionManager() {
    closeAll();
}

void ConnectionManager::start(tcp::socket socket, MessageHandler handler) {
    m_messageHandler = handler;
    std::string sessionId = generateSessionId();
    
    auto connection = std::make_shared<WebSocketConnection>(
        std::move(socket), sessionId
    );

    connection->setMessageHandler([this, sessionId](const std::string& message) {
        if (m_messageHandler) {
            m_messageHandler(sessionId, message);
        }
    });

    connection->setCloseHandler([this, sessionId]() {
        remove(sessionId);
    });

    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_connections[sessionId] = connection;
    }

    connection->start();
    LOG_INFO("New connection established: {}", sessionId);
}

void ConnectionManager::remove(const std::string& sessionId) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_connections.find(sessionId);
    if (it != m_connections.end()) {
        m_connections.erase(it);
        LOG_INFO("Connection removed: {}", sessionId);
    }
}

void ConnectionManager::send(const std::string& sessionId, const std::string& message) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_connections.find(sessionId);
    if (it != m_connections.end()) {
        it->second->send(message);
    }
}

void ConnectionManager::broadcast(const std::string& message) {
    std::lock_guard<std::mutex> lock(m_mutex);
    for (const auto& [sessionId, connection] : m_connections) {
        connection->send(message);
    }
}

void ConnectionManager::closeAll() {
    std::lock_guard<std::mutex> lock(m_mutex);
    for (const auto& [sessionId, connection] : m_connections) {
        connection->close();
    }
    m_connections.clear();
}

size_t ConnectionManager::getConnectionCount() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_connections.size();
}

std::string ConnectionManager::generateSessionId() {
    size_t id = m_nextSessionId++;
    std::ostringstream oss;
    oss << "session_" << std::setfill('0') << std::setw(8) << id;
    return oss.str();
}

} // namespace snakegame

