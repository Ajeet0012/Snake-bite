#include "game/Food.hpp"
#include <cmath>

namespace snakebite {
namespace game {

Food::Food(const std::string& food_id, float x, float y, int value)
    : food_id_(food_id)
    , value_(value)
{
    position_.set_x(x);
    position_.set_y(y);
}

snakebite::Vector2 Food::getPosition() const {
    return position_;
}

std::string Food::getFoodId() const {
    return food_id_;
}

int Food::getValue() const {
    return value_;
}

void Food::setPosition(float x, float y) {
    position_.set_x(x);
    position_.set_y(y);
}

void Food::setValue(int value) {
    value_ = value;
}

snakebite::Food Food::toProto() const {
    snakebite::Food proto_food;
    proto_food.set_food_id(food_id_);
    proto_food.set_value(value_);
    
    snakebite::Vector2* proto_pos = proto_food.mutable_position();
    proto_pos->set_x(position_.x());
    proto_pos->set_y(position_.y());
    
    return proto_food;
}

Food Food::generateRandom(const std::string& food_id,
                          int world_width, int world_height,
                          std::mt19937& rng) {
    std::uniform_int_distribution<int> x_dist(0, world_width - 1);
    std::uniform_int_distribution<int> y_dist(0, world_height - 1);
    
    float x = static_cast<float>(x_dist(rng));
    float y = static_cast<float>(y_dist(rng));
    
    // Snap to grid
    x = std::round(x / 20.0f) * 20.0f;
    y = std::round(y / 20.0f) * 20.0f;
    
    return Food(food_id, x, y, 1);
}

} // namespace game
} // namespace snakebite

