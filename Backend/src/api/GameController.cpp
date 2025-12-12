#include "GameController.hpp"
#include "../matchmaking/RoomAllocator.hpp"
#include "../networking/HTTPHandler.hpp"
#include "../core/Logger.hpp"
#include <boost/beast/http.hpp>

namespace http = boost::beast::http;

namespace snakegame {

GameController::GameController(std::shared_ptr<RoomAllocator> roomAllocator)
    : m_roomAllocator(roomAllocator)
{
}

GameController::~GameController() {
}

void GameController::registerRoutes(HTTPHandler& handler) {
    handler.registerRoute("/api/game/state", 
        [this](const auto& req) { return handleGetGameState(req); });
    handler.registerRoute("/api/game/rooms",
        [this](const auto& req) { return handleGetRooms(req); });
}

http::response<http::string_body> GameController::handleGetGameState(
    const http::request<http::string_body>& req) {
    
    http::response<http::string_body> res{http::status::ok, req.version()};
    res.set(http::field::content_type, "application/json");
    res.body() = R"({"status": "ok"})";
    res.prepare_payload();
    return res;
}

http::response<http::string_body> GameController::handleGetRooms(
    const http::request<http::string_body>& req) {
    
    http::response<http::string_body> res{http::status::ok, req.version()};
    res.set(http::field::content_type, "application/json");
    
    auto rooms = m_roomAllocator->getAvailableRooms();
    std::string json = R"({"rooms": [)";
    for (size_t i = 0; i < rooms.size(); ++i) {
        json += "\"" + rooms[i] + "\"";
        if (i < rooms.size() - 1) json += ", ";
    }
    json += "]}";
    
    res.body() = json;
    res.prepare_payload();
    return res;
}

} // namespace snakegame

