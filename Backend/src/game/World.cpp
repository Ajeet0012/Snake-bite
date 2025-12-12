#include "game/World.hpp"
#include <random>
#include <chrono>
#include <algorithm>

namespace snakebite {
namespace game {

World::World(int width, int height, int max_food)
    : width_(width)
    , height_(height)
    , max_food_(max_food)
    , food_counter_(0)
    , rng_(std::chrono::steady_clock::now().time_since_epoch().count())
{
}

void World::update(float delta_time) {
    // Update all snakes
    for (auto& [player_id, snake] : snakes_) {
        if (snake && snake->isAlive()) {
            snake->update(delta_time);
        }
    }
    
    // Check collisions
    checkCollisions();
    
    // Maintain food count
    while (static_cast<int>(foods_.size()) < max_food_) {
        spawnFood();
    }
}

void World::addSnake(std::shared_ptr<Snake> snake) {
    if (snake) {
        snakes_[snake->getPlayerId()] = snake;
    }
}

void World::removeSnake(const std::string& player_id) {
    snakes_.erase(player_id);
}

std::shared_ptr<Snake> World::getSnake(const std::string& player_id) const {
    auto it = snakes_.find(player_id);
    return (it != snakes_.end()) ? it->second : nullptr;
}

void World::spawnFood() {
    std::string food_id = generateFoodId();
    auto food = std::make_shared<Food>(
        Food::generateRandom(food_id, width_, height_, rng_)
    );
    foods_[food_id] = food;
}

void World::removeFood(const std::string& food_id) {
    foods_.erase(food_id);
}

std::vector<std::shared_ptr<Food>> World::getFoods() const {
    std::vector<std::shared_ptr<Food>> result;
    result.reserve(foods_.size());
    for (const auto& [id, food] : foods_) {
        result.push_back(food);
    }
    return result;
}

void World::checkCollisions() {
    checkSnakeFoodCollisions();
    checkSnakeSnakeCollisions();
    
    // Check boundary and self collisions for each snake
    for (auto& [player_id, snake] : snakes_) {
        if (!snake || !snake->isAlive()) {
            continue;
        }
        
        if (snake->checkSelfCollision() || 
            snake->checkBoundaryCollision(width_, height_)) {
            snake->setAlive(false);
        }
    }
}

void World::checkSnakeFoodCollisions() {
    const float collision_threshold = 15.0f;
    
    for (auto& [player_id, snake] : snakes_) {
        if (!snake || !snake->isAlive()) {
            continue;
        }
        
        auto head = snake->getHead();
        
        for (auto it = foods_.begin(); it != foods_.end();) {
            auto& [food_id, food] = *it;
            auto food_pos = food->getPosition();
            
            float dx = head.x() - food_pos.x();
            float dy = head.y() - food_pos.y();
            float distance = std::sqrt(dx * dx + dy * dy);
            
            if (distance < collision_threshold) {
                snake->grow();
                snake->addScore(food->getValue());
                it = foods_.erase(it);
            } else {
                ++it;
            }
        }
    }
}

void World::checkSnakeSnakeCollisions() {
    const float collision_threshold = 15.0f;
    
    std::vector<std::shared_ptr<Snake>> snake_list;
    for (const auto& [id, snake] : snakes_) {
        if (snake && snake->isAlive()) {
            snake_list.push_back(snake);
        }
    }
    
    for (size_t i = 0; i < snake_list.size(); ++i) {
        for (size_t j = i + 1; j < snake_list.size(); ++j) {
            auto snake1 = snake_list[i];
            auto snake2 = snake_list[j];
            
            auto head1 = snake1->getHead();
            auto segments2 = snake2->getSegments();
            
            // Check if snake1's head collides with snake2's body
            for (const auto& segment : segments2) {
                float dx = head1.x() - segment.x();
                float dy = head1.y() - segment.y();
                float distance = std::sqrt(dx * dx + dy * dy);
                
                if (distance < collision_threshold) {
                    snake1->setAlive(false);
                    break;
                }
            }
            
            // Check if snake2's head collides with snake1's body
            if (snake2->isAlive()) {
                auto head2 = snake2->getHead();
                auto segments1 = snake1->getSegments();
                
                for (const auto& segment : segments1) {
                    float dx = head2.x() - segment.x();
                    float dy = head2.y() - segment.y();
                    float distance = std::sqrt(dx * dx + dy * dy);
                    
                    if (distance < collision_threshold) {
                        snake2->setAlive(false);
                        break;
                    }
                }
            }
        }
    }
}

int World::getWidth() const {
    return width_;
}

int World::getHeight() const {
    return height_;
}

int World::getMaxFood() const {
    return max_food_;
}

snakebite::GameState World::toProto(const std::string& game_id,
                                    const std::string& room_id) const {
    snakebite::GameState game_state;
    game_state.set_game_id(game_id);
    game_state.set_room_id(room_id);
    game_state.set_world_width(width_);
    game_state.set_world_height(height_);
    game_state.set_timestamp(std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count());
    
    for (const auto& [player_id, snake] : snakes_) {
        if (snake) {
            auto* proto_snake = game_state.add_snakes();
            *proto_snake = snake->toProto();
        }
    }
    
    for (const auto& [food_id, food] : foods_) {
        if (food) {
            auto* proto_food = game_state.add_foods();
            *proto_food = food->toProto();
        }
    }
    
    return game_state;
}

std::string World::generateFoodId() {
    return "food_" + std::to_string(++food_counter_);
}

} // namespace game
} // namespace snakebite

