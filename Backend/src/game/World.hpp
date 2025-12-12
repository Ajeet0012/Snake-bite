#pragma once

#include <vector>
#include <memory>
#include <unordered_map>
#include <string>
#include "Snake.hpp"
#include "Food.hpp"
#include "proto/GameState.pb.h"

namespace snakebite {
namespace game {

class World {
public:
    World(int width, int height, int max_food = 10);
    
    void update(float delta_time);
    
    void addSnake(std::shared_ptr<Snake> snake);
    void removeSnake(const std::string& player_id);
    std::shared_ptr<Snake> getSnake(const std::string& player_id) const;
    
    void spawnFood();
    void removeFood(const std::string& food_id);
    std::vector<std::shared_ptr<Food>> getFoods() const;
    
    void checkCollisions();
    
    int getWidth() const;
    int getHeight() const;
    int getMaxFood() const;
    
    snakebite::GameState toProto(const std::string& game_id, 
                                 const std::string& room_id) const;

private:
    void checkSnakeFoodCollisions();
    void checkSnakeSnakeCollisions();
    std::string generateFoodId();
    
    int width_;
    int height_;
    int max_food_;
    int food_counter_;
    
    std::unordered_map<std::string, std::shared_ptr<Snake>> snakes_;
    std::unordered_map<std::string, std::shared_ptr<Food>> foods_;
    
    std::mt19937 rng_;
};

} // namespace game
} // namespace snakebite

