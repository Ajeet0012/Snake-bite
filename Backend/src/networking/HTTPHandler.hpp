#pragma once

#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>
#include <boost/beast/version.hpp>
#include <string>
#include <functional>

namespace beast = boost::beast;
namespace http = beast::http;

namespace snakegame {

/**
 * HTTPHandler - Handles HTTP requests for REST API
 */
class HTTPHandler {
public:
    using RequestHandler = std::function<http::response<http::string_body>(
        const http::request<http::string_body>&)>;

    HTTPHandler();
    ~HTTPHandler();

    http::response<http::string_body> handleRequest(
        const http::request<http::string_body>& req);

    void registerRoute(const std::string& path, RequestHandler handler);

private:
    std::unordered_map<std::string, RequestHandler> m_routes;

    http::response<http::string_body> notFound(
        const http::request<http::string_body>& req) const;
    http::response<http::string_body> badRequest(
        const http::request<http::string_body>& req, 
        const std::string& reason) const;
};

} // namespace snakegame

