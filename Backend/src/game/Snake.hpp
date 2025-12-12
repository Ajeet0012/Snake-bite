#pragma once

#include <vector>
#include <string>
#include "proto/GameState.pb.h"

namespace snakebite {
namespace game {

class Snake {
public:
    Snake(const std::string& player_id, const std::string& color, 
          float start_x, float start_y, int initial_length = 3);
    
    void update(float delta_time);
    void setDirection(const snakebite::Vector2& direction);
    void setDirection(float x, float y);
    
    void grow();
    bool checkSelfCollision() const;
    bool checkBoundaryCollision(int world_width, int world_height) const;
    
    const std::vector<snakebite::Vector2>& getSegments() const;
    snakebite::Vector2 getHead() const;
    snakebite::Vector2 getDirection() const;
    int getScore() const;
    bool isAlive() const;
    std::string getPlayerId() const;
    std::string getColor() const;
    
    void setAlive(bool alive);
    void addScore(int points);
    
    snakebite::Snake toProto() const;

private:
    void move(float delta_time);
    bool isValidDirection(const snakebite::Vector2& new_direction) const;
    
    std::string player_id_;
    std::string color_;
    std::vector<snakebite::Vector2> segments_;
    snakebite::Vector2 direction_;
    snakebite::Vector2 next_direction_;
    float speed_;
    float move_accumulator_;
    int score_;
    bool alive_;
    int initial_length_;
};

} // namespace game
} // namespace snakebite

