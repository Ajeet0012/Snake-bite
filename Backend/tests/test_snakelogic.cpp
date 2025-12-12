#include <catch2/catch_test_macros.hpp>
#include "../src/game/SnakeLogic.hpp"
#include "../src/game/GameSession.hpp"
#include "../src/core/TickEngine.hpp"

using namespace snakegame;

TEST_CASE("SnakeLogic handles inputs and updates grid", "[snakelogic]") {
    auto session = std::make_shared<GameSession>("session-1", 200, 200);
    auto grid = std::make_shared<SpatialHashGrid>(200, 200, 20);
    SnakeLogic logic(session, grid);

    REQUIRE(session->addPlayer("p1", "player1"));
    session->start();
    logic.handleInput("p1", Direction::UP);
    logic.update(0.016);

    auto nearby = grid->getNearby(Position(0, 0), 200);
    REQUIRE_FALSE(nearby.empty());
}

