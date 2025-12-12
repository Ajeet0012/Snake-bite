#pragma once

#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <memory>
#include <string>
#include <unordered_map>
#include <mutex>
#include <functional>

namespace beast = boost::beast;
namespace websocket = beast::websocket;
namespace net = boost::asio;
using tcp = boost::asio::ip::tcp;

namespace snakegame {

class WebSocketConnection;

/**
 * ConnectionManager - Manages all WebSocket connections
 */
class ConnectionManager {
public:
    using MessageHandler = std::function<void(const std::string& sessionId, 
                                               const std::string& message)>;

    ConnectionManager();
    ~ConnectionManager();

    void start(tcp::socket socket, MessageHandler handler);
    void remove(const std::string& sessionId);
    void send(const std::string& sessionId, const std::string& message);
    void broadcast(const std::string& message);
    void closeAll();
    size_t getConnectionCount() const;

private:
    std::unordered_map<std::string, std::shared_ptr<WebSocketConnection>> m_connections;
    mutable std::mutex m_mutex;
    MessageHandler m_messageHandler;
    std::atomic<size_t> m_nextSessionId{1};

    std::string generateSessionId();
};

} // namespace snakegame

