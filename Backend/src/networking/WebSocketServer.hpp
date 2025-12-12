#pragma once

#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <memory>
#include <string>
#include <unordered_map>
#include <functional>
#include <thread>
#include <vector>

namespace beast = boost::beast;
namespace http = beast::http;
namespace websocket = beast::websocket;
namespace net = boost::asio;
using tcp = boost::asio::ip::tcp;

namespace snakegame {

class ConnectionManager;

/**
 * WebSocketServer - Handles WebSocket connections for real-time game communication
 */
class WebSocketServer {
public:
    using MessageHandler = std::function<void(const std::string& sessionId, 
                                               const std::string& message)>;

    WebSocketServer(const std::string& address, uint16_t port, size_t threads = 4);
    ~WebSocketServer();

    // Non-copyable
    WebSocketServer(const WebSocketServer&) = delete;
    WebSocketServer& operator=(const WebSocketServer&) = delete;

    // Server control
    void start();
    void stop();
    void run();

    // Message handling
    void setMessageHandler(MessageHandler handler);
    void sendMessage(const std::string& sessionId, const std::string& message);
    void broadcastMessage(const std::string& message);

    // Connection management
    size_t getConnectionCount() const;

private:
    void accept();
    void onAccept(beast::error_code ec, tcp::socket socket);

    std::string m_address;
    uint16_t m_port;
    size_t m_threads;
    net::io_context m_ioc;
    tcp::acceptor m_acceptor;
    std::unique_ptr<ConnectionManager> m_connectionManager;
    MessageHandler m_messageHandler;
    std::vector<std::thread> m_workerThreads;
    bool m_running;
};

} // namespace snakegame

