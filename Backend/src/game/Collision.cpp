#include "game/Collision.hpp"
#include <cmath>
#include <algorithm>

namespace snakebite {
namespace game {

bool Collision::checkPointCircle(const snakebite::Vector2& point,
                                 const snakebite::Vector2& circle_center,
                                 float radius) {
    float dx = point.x() - circle_center.x();
    float dy = point.y() - circle_center.y();
    float distance_sq = dx * dx + dy * dy;
    return distance_sq <= radius * radius;
}

bool Collision::checkCircleCircle(const snakebite::Vector2& center1, float radius1,
                                  const snakebite::Vector2& center2, float radius2) {
    float dx = center1.x() - center2.x();
    float dy = center1.y() - center2.y();
    float distance_sq = dx * dx + dy * dy;
    float radius_sum = radius1 + radius2;
    return distance_sq <= radius_sum * radius_sum;
}

bool Collision::checkPointRectangle(const snakebite::Vector2& point,
                                    const snakebite::Vector2& rect_pos,
                                    float rect_width, float rect_height) {
    return point.x() >= rect_pos.x() &&
           point.x() <= rect_pos.x() + rect_width &&
           point.y() >= rect_pos.y() &&
           point.y() <= rect_pos.y() + rect_height;
}

float Collision::distance(const snakebite::Vector2& a, const snakebite::Vector2& b) {
    float dx = a.x() - b.x();
    float dy = a.y() - b.y();
    return std::sqrt(dx * dx + dy * dy);
}

bool Collision::checkSnakeFood(const std::vector<snakebite::Vector2>& snake_segments,
                               const snakebite::Vector2& food_pos,
                               float threshold) {
    if (snake_segments.empty()) {
        return false;
    }
    
    const auto& head = snake_segments[0];
    return distance(head, food_pos) < threshold;
}

bool Collision::checkSnakeSnake(const std::vector<snakebite::Vector2>& snake1_segments,
                                const std::vector<snakebite::Vector2>& snake2_segments,
                                float threshold) {
    if (snake1_segments.empty() || snake2_segments.empty()) {
        return false;
    }
    
    const auto& head1 = snake1_segments[0];
    
    // Check head1 against all segments of snake2
    for (const auto& segment : snake2_segments) {
        if (distance(head1, segment) < threshold) {
            return true;
        }
    }
    
    return false;
}

} // namespace game
} // namespace snakebite

