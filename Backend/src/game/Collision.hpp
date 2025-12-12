#pragma once

#include "proto/GameState.pb.h"
#include <vector>

namespace snakebite {
namespace game {

class Collision {
public:
    struct CollisionResult {
        bool collided = false;
        std::string collider_id;
        std::string collided_with_id;
    };
    
    static bool checkPointCircle(const snakebite::Vector2& point,
                                 const snakebite::Vector2& circle_center,
                                 float radius);
    
    static bool checkCircleCircle(const snakebite::Vector2& center1, float radius1,
                                  const snakebite::Vector2& center2, float radius2);
    
    static bool checkPointRectangle(const snakebite::Vector2& point,
                                    const snakebite::Vector2& rect_pos,
                                    float rect_width, float rect_height);
    
    static float distance(const snakebite::Vector2& a, const snakebite::Vector2& b);
    
    static bool checkSnakeFood(const std::vector<snakebite::Vector2>& snake_segments,
                               const snakebite::Vector2& food_pos,
                               float threshold = 15.0f);
    
    static bool checkSnakeSnake(const std::vector<snakebite::Vector2>& snake1_segments,
                                const std::vector<snakebite::Vector2>& snake2_segments,
                                float threshold = 15.0f);

private:
    Collision() = default;
};

} // namespace game
} // namespace snakebite

