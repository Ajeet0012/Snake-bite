#include <gtest/gtest.h>
#include "../src/game/Snake.hpp"
#include "../src/game/Food.hpp"
#include "../src/game/World.hpp"
#include "../src/game/Collision.hpp"

using namespace snakegame;

TEST(SnakeTest, Creation) {
    Snake snake("player1", "TestPlayer", Position(10, 10));
    EXPECT_TRUE(snake.isAlive());
    EXPECT_EQ(snake.getPlayerId(), "player1");
    EXPECT_EQ(snake.getScore(), 0);
}

TEST(SnakeTest, Movement) {
    Snake snake("player1", "TestPlayer", Position(10, 10));
    Position initialHead = snake.getHead();
    
    snake.move();
    Position newHead = snake.getHead();
    
    EXPECT_NE(initialHead.x, newHead.x);
}

TEST(SnakeTest, DirectionChange) {
    Snake snake("player1", "TestPlayer", Position(10, 10));
    snake.changeDirection(Direction::UP);
    snake.move();
    
    Position head = snake.getHead();
    EXPECT_LT(head.y, 10); // Should move up (decrease y)
}

TEST(FoodTest, Creation) {
    Food food(1, Position(5, 5), 10);
    EXPECT_EQ(food.getId(), 1);
    EXPECT_EQ(food.getValue(), 10);
    EXPECT_EQ(food.getPosition().x, 5);
    EXPECT_EQ(food.getPosition().y, 5);
}

TEST(WorldTest, AddSnake) {
    World world(100, 100);
    auto snake = std::make_shared<Snake>("player1", "Test", Position(50, 50));
    
    world.addSnake(snake);
    EXPECT_EQ(world.getAllSnakes().size(), 1);
}

TEST(WorldTest, FoodCollision) {
    World world(100, 100);
    auto snake = std::make_shared<Snake>("player1", "Test", Position(10, 10));
    world.addSnake(snake);
    
    auto food = std::make_shared<Food>(1, Position(10, 10), 5);
    world.addFood(food);
    
    auto collided = world.checkFoodCollisions(Position(10, 10));
    EXPECT_EQ(collided.size(), 1);
}

