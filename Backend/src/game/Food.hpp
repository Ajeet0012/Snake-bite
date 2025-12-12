#pragma once

#include <string>
#include <random>
#include "proto/GameState.pb.h"

namespace snakebite {
namespace game {

class Food {
public:
    Food(const std::string& food_id, float x, float y, int value = 1);
    
    snakebite::Vector2 getPosition() const;
    std::string getFoodId() const;
    int getValue() const;
    
    void setPosition(float x, float y);
    void setValue(int value);
    
    snakebite::Food toProto() const;
    
    static Food generateRandom(const std::string& food_id, 
                               int world_width, int world_height,
                               std::mt19937& rng);

private:
    std::string food_id_;
    snakebite::Vector2 position_;
    int value_;
};

} // namespace game
} // namespace snakebite

