#pragma once

#include <string>
#include <memory>
#include <unordered_set>
#include "World.hpp"
#include "proto/GameState.pb.h"

namespace snakebite {
namespace game {

class GameSession {
public:
    GameSession(const std::string& game_id, const std::string& room_id,
                int world_width = 800, int world_height = 600);
    
    void update(float delta_time);
    
    bool addPlayer(const std::string& player_id, const std::string& color);
    void removePlayer(const std::string& player_id);
    bool isPlayerInGame(const std::string& player_id) const;
    
    void processInput(const std::string& player_id, 
                     const snakebite::Vector2& direction);
    
    snakebite::GameState getGameState() const;
    std::string getGameId() const;
    std::string getRoomId() const;
    
    bool isActive() const;
    void setActive(bool active);
    
    int getPlayerCount() const;

private:
    std::string game_id_;
    std::string room_id_;
    std::unique_ptr<World> world_;
    std::unordered_set<std::string> player_ids_;
    bool active_;
    int next_color_index_;
    
    static constexpr const char* COLORS[] = {
        "#FF0000", "#00FF00", "#0000FF", "#FFFF00",
        "#FF00FF", "#00FFFF", "#FFA500", "#800080"
    };
    static constexpr int NUM_COLORS = 8;
};

} // namespace game
} // namespace snakebite

