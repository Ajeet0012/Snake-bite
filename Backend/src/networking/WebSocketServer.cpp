#include "WebSocketServer.hpp"
#include "ConnectionManager.hpp"
#include "core/Logger.hpp"
#include <boost/asio/strand.hpp>

namespace snakegame {

WebSocketServer::WebSocketServer(const std::string& address, uint16_t port, size_t threads)
    : m_address(address)
    , m_port(port)
    , m_threads(threads)
    , m_ioc(threads)
    , m_acceptor(m_ioc)
    , m_connectionManager(std::make_unique<ConnectionManager>())
    , m_running(false)
{
}

WebSocketServer::~WebSocketServer() {
    stop();
}

void WebSocketServer::start() {
    if (m_running) {
        return;
    }

    beast::error_code ec;
    tcp::endpoint endpoint(net::ip::make_address(m_address), m_port);

    m_acceptor.open(endpoint.protocol(), ec);
    if (ec) {
        LOG_ERROR("Failed to open acceptor: {}", ec.message());
        return;
    }

    m_acceptor.set_option(net::socket_base::reuse_address(true), ec);
    m_acceptor.bind(endpoint, ec);
    if (ec) {
        LOG_ERROR("Failed to bind to {}:{}: {}", m_address, m_port, ec.message());
        return;
    }

    m_acceptor.listen(net::socket_base::max_listen_connections, ec);
    if (ec) {
        LOG_ERROR("Failed to listen: {}", ec.message());
        return;
    }

    m_running = true;
    accept();

    // Start worker threads
    for (size_t i = 0; i < m_threads; ++i) {
        m_workerThreads.emplace_back([this]() {
            m_ioc.run();
        });
    }

    LOG_INFO("WebSocket server started on {}:{}", m_address, m_port);
}

void WebSocketServer::stop() {
    if (!m_running) {
        return;
    }

    m_running = false;
    m_ioc.stop();

    for (auto& thread : m_workerThreads) {
        if (thread.joinable()) {
            thread.join();
        }
    }

    m_connectionManager->closeAll();
    LOG_INFO("WebSocket server stopped");
}

void WebSocketServer::run() {
    // Block until stopped
    for (auto& thread : m_workerThreads) {
        if (thread.joinable()) {
            thread.join();
        }
    }
}

void WebSocketServer::accept() {
    m_acceptor.async_accept(
        net::make_strand(m_ioc),
        [this](beast::error_code ec, tcp::socket socket) {
            onAccept(ec, std::move(socket));
        }
    );
}

void WebSocketServer::onAccept(beast::error_code ec, tcp::socket socket) {
    if (ec) {
        LOG_ERROR("Accept error: {}", ec.message());
    } else {
        m_connectionManager->start(std::move(socket), m_messageHandler);
    }

    if (m_running) {
        accept();
    }
}

void WebSocketServer::setMessageHandler(MessageHandler handler) {
    m_messageHandler = handler;
}

void WebSocketServer::sendMessage(const std::string& sessionId, const std::string& message) {
    m_connectionManager->send(sessionId, message);
}

void WebSocketServer::broadcastMessage(const std::string& message) {
    m_connectionManager->broadcast(message);
}

size_t WebSocketServer::getConnectionCount() const {
    return m_connectionManager->getConnectionCount();
}

} // namespace snakegame

