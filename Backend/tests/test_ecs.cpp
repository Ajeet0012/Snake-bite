#include <catch2/catch_test_macros.hpp>
#include "../src/core/ECS.hpp"
#include <algorithm>

using namespace snakegame;

struct PositionComponent {
    int32_t x{}, y{};
    PositionComponent(int32_t xIn = 0, int32_t yIn = 0) : x(xIn), y(yIn) {}
};

struct VelocityComponent {
    int32_t vx{}, vy{};
    VelocityComponent(int32_t vxIn = 0, int32_t vyIn = 0) : vx(vxIn), vy(vyIn) {}
};

TEST_CASE("ECS creates unique valid entities", "[ecs]") {
    ECS ecs;
    Entity e1 = ecs.createEntity();
    Entity e2 = ecs.createEntity();
    REQUIRE(e1 != 0);
    REQUIRE(e2 != 0);
    REQUIRE(e1 != e2);
    REQUIRE(ecs.isValid(e1));
    REQUIRE(ecs.isValid(e2));
}

TEST_CASE("ECS adds and retrieves components", "[ecs]") {
    ECS ecs;
    Entity entity = ecs.createEntity();
    ecs.registerComponent<PositionComponent>();
    ecs.addComponent(entity, PositionComponent(10, 20));

    REQUIRE(ecs.hasComponent<PositionComponent>(entity));
    auto& pos = ecs.getComponent<PositionComponent>(entity);
    CHECK(pos.x == 10);
    CHECK(pos.y == 20);
}

TEST_CASE("ECS queries entities by signature", "[ecs]") {
    ECS ecs;
    ecs.registerComponent<PositionComponent>();
    ecs.registerComponent<VelocityComponent>();

    Entity e1 = ecs.createEntity();
    Entity e2 = ecs.createEntity();
    Entity e3 = ecs.createEntity();

    ecs.addComponent(e1, PositionComponent(1, 1));
    ecs.addComponent(e1, VelocityComponent(1, 1));
    ecs.addComponent(e2, PositionComponent(2, 2));
    ecs.addComponent(e2, VelocityComponent(2, 2));
    ecs.addComponent(e3, PositionComponent(3, 3));

    auto entities = ecs.getEntitiesWith<PositionComponent, VelocityComponent>();
    REQUIRE(entities.size() == 2);
    REQUIRE(std::find(entities.begin(), entities.end(), e1) != entities.end());
    REQUIRE(std::find(entities.begin(), entities.end(), e2) != entities.end());
}

