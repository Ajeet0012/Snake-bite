#pragma once

#include "RESTController.hpp"
#include "../networking/HTTPHandler.hpp"
#include <string>
#include <memory>

namespace snakegame {

class GameSession;
class RoomAllocator;

/**
 * GameController - Handles game-related REST endpoints
 */
class GameController : public RESTController {
public:
    GameController(std::shared_ptr<RoomAllocator> roomAllocator);
    ~GameController();

    void registerRoutes(class HTTPHandler& handler) override;

private:
    std::shared_ptr<RoomAllocator> m_roomAllocator;

    http::response<http::string_body> handleGetGameState(
        const http::request<http::string_body>& req);
    http::response<http::string_body> handleGetRooms(
        const http::request<http::string_body>& req);
};

} // namespace snakegame

