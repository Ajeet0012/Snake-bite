#pragma once

#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <memory>
#include <string>
#include <functional>

namespace beast = boost::beast;
namespace websocket = beast::websocket;
namespace net = boost::asio;
using tcp = boost::asio::ip::tcp;

namespace snakegame {

/**
 * WebSocketConnection - Represents a single WebSocket connection
 */
class WebSocketConnection : public std::enable_shared_from_this<WebSocketConnection> {
public:
    using MessageHandler = std::function<void(const std::string& message)>;
    using CloseHandler = std::function<void()>;

    WebSocketConnection(tcp::socket socket, const std::string& sessionId);
    ~WebSocketConnection();

    void start();
    void send(const std::string& message);
    void close();
    void setMessageHandler(MessageHandler handler);
    void setCloseHandler(CloseHandler handler);
    const std::string& getSessionId() const { return m_sessionId; }

private:
    void onAccept(beast::error_code ec);
    void doRead();
    void onRead(beast::error_code ec, std::size_t bytesTransferred);
    void onWrite(beast::error_code ec, std::size_t bytesTransferred);

    websocket::stream<beast::tcp_stream> m_ws;
    beast::flat_buffer m_buffer;
    std::string m_sessionId;
    MessageHandler m_messageHandler;
    CloseHandler m_closeHandler;
    bool m_closed;
};

} // namespace snakegame

