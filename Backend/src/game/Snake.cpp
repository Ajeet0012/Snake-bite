#include "game/Snake.hpp"
#include <algorithm>
#include <cmath>

namespace snakebite {
namespace game {

Snake::Snake(const std::string& player_id, const std::string& color,
             float start_x, float start_y, int initial_length)
    : player_id_(player_id)
    , color_(color)
    , direction_(1.0f, 0.0f)  // Start moving right
    , next_direction_(1.0f, 0.0f)
    , speed_(100.0f)  // pixels per second
    , move_accumulator_(0.0f)
    , score_(0)
    , alive_(true)
    , initial_length_(initial_length)
{
    // Initialize segments
    for (int i = 0; i < initial_length; ++i) {
        snakebite::Vector2 segment;
        segment.set_x(start_x - i * 20.0f);
        segment.set_y(start_y);
        segments_.push_back(segment);
    }
}

void Snake::update(float delta_time) {
    if (!alive_) {
        return;
    }
    
    // Update direction if valid
    if (isValidDirection(next_direction_)) {
        direction_ = next_direction_;
    }
    
    move_accumulator_ += delta_time * speed_;
    
    // Move snake when accumulator reaches threshold
    const float move_threshold = 20.0f;  // grid size
    if (move_accumulator_ >= move_threshold) {
        move(move_accumulator_ / speed_);
        move_accumulator_ = 0.0f;
    }
}

void Snake::setDirection(const snakebite::Vector2& direction) {
    next_direction_ = direction;
}

void Snake::setDirection(float x, float y) {
    next_direction_.set_x(x);
    next_direction_.set_y(y);
}

void Snake::grow() {
    if (segments_.empty()) {
        return;
    }
    
    // Add new segment at tail position
    snakebite::Vector2 tail = segments_.back();
    segments_.push_back(tail);
}

bool Snake::checkSelfCollision() const {
    if (segments_.size() < 4) {
        return false;
    }
    
    const auto& head = segments_[0];
    const float collision_threshold = 10.0f;
    
    for (size_t i = 4; i < segments_.size(); ++i) {
        const auto& segment = segments_[i];
        float dx = head.x() - segment.x();
        float dy = head.y() - segment.y();
        float distance = std::sqrt(dx * dx + dy * dy);
        
        if (distance < collision_threshold) {
            return true;
        }
    }
    
    return false;
}

bool Snake::checkBoundaryCollision(int world_width, int world_height) const {
    if (segments_.empty()) {
        return false;
    }
    
    const auto& head = segments_[0];
    return head.x() < 0 || head.x() >= world_width ||
           head.y() < 0 || head.y() >= world_height;
}

const std::vector<snakebite::Vector2>& Snake::getSegments() const {
    return segments_;
}

snakebite::Vector2 Snake::getHead() const {
    if (segments_.empty()) {
        snakebite::Vector2 empty;
        return empty;
    }
    return segments_[0];
}

snakebite::Vector2 Snake::getDirection() const {
    return direction_;
}

int Snake::getScore() const {
    return score_;
}

bool Snake::isAlive() const {
    return alive_;
}

std::string Snake::getPlayerId() const {
    return player_id_;
}

std::string Snake::getColor() const {
    return color_;
}

void Snake::setAlive(bool alive) {
    alive_ = alive;
}

void Snake::addScore(int points) {
    score_ += points;
}

snakebite::Snake Snake::toProto() const {
    snakebite::Snake proto_snake;
    proto_snake.set_player_id(player_id_);
    proto_snake.set_score(score_);
    proto_snake.set_alive(alive_);
    proto_snake.set_color(color_);
    
    snakebite::Vector2* proto_dir = proto_snake.mutable_direction();
    proto_dir->set_x(direction_.x());
    proto_dir->set_y(direction_.y());
    
    for (const auto& segment : segments_) {
        auto* proto_segment = proto_snake.add_segments();
        proto_segment->mutable_position()->set_x(segment.x());
        proto_segment->mutable_position()->set_y(segment.y());
    }
    
    return proto_snake;
}

void Snake::move(float delta_time) {
    if (segments_.empty()) {
        return;
    }
    
    // Calculate new head position
    snakebite::Vector2 new_head = segments_[0];
    new_head.set_x(new_head.x() + direction_.x() * speed_ * delta_time);
    new_head.set_y(new_head.y() + direction_.y() * speed_ * delta_time);
    
    // Move all segments
    for (size_t i = segments_.size() - 1; i > 0; --i) {
        segments_[i] = segments_[i - 1];
    }
    
    segments_[0] = new_head;
}

bool Snake::isValidDirection(const snakebite::Vector2& new_direction) const {
    // Prevent 180-degree turns
    float dot_product = direction_.x() * new_direction.x() + 
                       direction_.y() * new_direction.y();
    return dot_product >= 0.0f;
}

} // namespace game
} // namespace snakebite

