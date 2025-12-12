#include "HTTPHandler.hpp"
#include "core/Logger.hpp"

namespace snakegame {

HTTPHandler::HTTPHandler() {
}

HTTPHandler::~HTTPHandler() {
}

http::response<http::string_body> HTTPHandler::handleRequest(
    const http::request<http::string_body>& req) {
    
    std::string target = std::string(req.target());
    
    // Find matching route
    auto it = m_routes.find(target);
    if (it != m_routes.end()) {
        return it->second(req);
    }

    return notFound(req);
}

void HTTPHandler::registerRoute(const std::string& path, RequestHandler handler) {
    m_routes[path] = handler;
}

http::response<http::string_body> HTTPHandler::notFound(
    const http::request<http::string_body>& req) const {
    
    http::response<http::string_body> res{http::status::not_found, req.version()};
    res.set(http::field::server, "SnakeGame-Backend");
    res.set(http::field::content_type, "application/json");
    res.keep_alive(req.keep_alive());
    res.body() = R"({"error": "Not Found"})";
    res.prepare_payload();
    return res;
}

http::response<http::string_body> HTTPHandler::badRequest(
    const http::request<http::string_body>& req, 
    const std::string& reason) const {
    
    http::response<http::string_body> res{http::status::bad_request, req.version()};
    res.set(http::field::server, "SnakeGame-Backend");
    res.set(http::field::content_type, "application/json");
    res.keep_alive(req.keep_alive());
    res.body() = R"({"error": ")" + reason + R"("})";
    res.prepare_payload();
    return res;
}

} // namespace snakegame

