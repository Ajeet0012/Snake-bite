#include "WebSocketConnection.hpp"
#include "core/Logger.hpp"

namespace snakegame {

WebSocketConnection::WebSocketConnection(tcp::socket socket, const std::string& sessionId)
    : m_ws(std::move(socket))
    , m_sessionId(sessionId)
    , m_closed(false)
{
}

WebSocketConnection::~WebSocketConnection() {
    close();
}

void WebSocketConnection::start() {
    m_ws.set_option(
        websocket::stream_base::timeout::suggested(
            beast::role_type::server
        )
    );

    m_ws.async_accept(
        [self = shared_from_this()](beast::error_code ec) {
            self->onAccept(ec);
        }
    );
}

void WebSocketConnection::onAccept(beast::error_code ec) {
    if (ec) {
        LOG_ERROR("WebSocket accept error for {}: {}", m_sessionId, ec.message());
        return;
    }

    LOG_DEBUG("WebSocket connection accepted: {}", m_sessionId);
    doRead();
}

void WebSocketConnection::doRead() {
    m_ws.async_read(
        m_buffer,
        [self = shared_from_this()](beast::error_code ec, std::size_t bytesTransferred) {
            self->onRead(ec, bytesTransferred);
        }
    );
}

void WebSocketConnection::onRead(beast::error_code ec, std::size_t bytesTransferred) {
    if (ec == websocket::error::closed) {
        LOG_DEBUG("WebSocket closed: {}", m_sessionId);
        if (m_closeHandler) {
            m_closeHandler();
        }
        return;
    }

    if (ec) {
        LOG_ERROR("WebSocket read error for {}: {}", m_sessionId, ec.message());
        return;
    }

    std::string message = beast::make_printable(m_buffer.data());
    m_buffer.consume(m_buffer.size());

    if (m_messageHandler) {
        m_messageHandler(message);
    }

    if (!m_closed) {
        doRead();
    }
}

void WebSocketConnection::send(const std::string& message) {
    if (m_closed) {
        return;
    }

    auto self = shared_from_this();
    m_ws.async_write(
        net::buffer(message),
        [self](beast::error_code ec, std::size_t bytesTransferred) {
            self->onWrite(ec, bytesTransferred);
        }
    );
}

void WebSocketConnection::onWrite(beast::error_code ec, std::size_t bytesTransferred) {
    if (ec) {
        LOG_ERROR("WebSocket write error for {}: {}", m_sessionId, ec.message());
    }
}

void WebSocketConnection::close() {
    if (m_closed) {
        return;
    }

    m_closed = true;
    beast::error_code ec;
    m_ws.close(websocket::close_code::normal, ec);
}

void WebSocketConnection::setMessageHandler(MessageHandler handler) {
    m_messageHandler = handler;
}

void WebSocketConnection::setCloseHandler(CloseHandler handler) {
    m_closeHandler = handler;
}

} // namespace snakegame

