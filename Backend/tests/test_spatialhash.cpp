#include <catch2/catch_test_macros.hpp>
#include "../src/game/SpatialHashGrid.hpp"
#include <algorithm>

using namespace snakegame;

TEST_CASE("SpatialHashGrid insert and nearby query", "[spatialhash]") {
    SpatialHashGrid grid(1000, 1000, 50);
    grid.insert("entity1", Position(100, 100));
    grid.insert("entity2", Position(150, 150));
    grid.insert("entity3", Position(500, 500));

    auto nearby = grid.getNearby(Position(120, 120), 100);
    REQUIRE(nearby.size() >= 2);
}

TEST_CASE("SpatialHashGrid update moves entity between cells", "[spatialhash]") {
    SpatialHashGrid grid(1000, 1000, 50);
    grid.insert("entity1", Position(100, 100));
    grid.update("entity1", Position(100, 100), Position(200, 200));

    auto nearby = grid.getNearby(Position(200, 200), 10);
    REQUIRE(std::find(nearby.begin(), nearby.end(), "entity1") != nearby.end());
}

TEST_CASE("SpatialHashGrid remove evicts entity", "[spatialhash]") {
    SpatialHashGrid grid(1000, 1000, 50);
    grid.insert("entity1", Position(100, 100));
    grid.insert("entity2", Position(150, 150));
    REQUIRE(grid.getEntityCount() == 2);

    grid.remove("entity1");
    REQUIRE(grid.getEntityCount() == 1);
    auto nearby = grid.getNearby(Position(100, 100), 10);
    REQUIRE(std::find(nearby.begin(), nearby.end(), "entity1") == nearby.end());
}

TEST_CASE("SpatialHashGrid region query returns contents", "[spatialhash]") {
    SpatialHashGrid grid(1000, 1000, 50);
    grid.insert("entity1", Position(100, 100));
    grid.insert("entity2", Position(150, 150));
    grid.insert("entity3", Position(500, 500));

    auto inRegion = grid.getInRegion(Position(50, 50), Position(200, 200));
    REQUIRE(inRegion.size() >= 2);
    REQUIRE(std::find(inRegion.begin(), inRegion.end(), "entity1") != inRegion.end());
    REQUIRE(std::find(inRegion.begin(), inRegion.end(), "entity2") != inRegion.end());
}

