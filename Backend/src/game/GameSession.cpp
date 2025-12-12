#include "game/GameSession.hpp"
#include <random>
#include <algorithm>

namespace snakebite {
namespace game {

constexpr const char* GameSession::COLORS[];
constexpr int GameSession::NUM_COLORS;

GameSession::GameSession(const std::string& game_id, const std::string& room_id,
                         int world_width, int world_height)
    : game_id_(game_id)
    , room_id_(room_id)
    , world_(std::make_unique<World>(world_width, world_height))
    , active_(true)
    , next_color_index_(0)
{
}

void GameSession::update(float delta_time) {
    if (!active_) {
        return;
    }
    
    world_->update(delta_time);
    
    // Check if game should end (all players dead or disconnected)
    int alive_count = 0;
    for (const auto& player_id : player_ids_) {
        auto snake = world_->getSnake(player_id);
        if (snake && snake->isAlive()) {
            alive_count++;
        }
    }
    
    if (alive_count == 0 && !player_ids_.empty()) {
        active_ = false;
    }
}

bool GameSession::addPlayer(const std::string& player_id, const std::string& color) {
    if (player_ids_.find(player_id) != player_ids_.end()) {
        return false;  // Player already in game
    }
    
    std::string player_color = color.empty() ? COLORS[next_color_index_ % NUM_COLORS] : color;
    next_color_index_++;
    
    // Generate random starting position
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> x_dist(100.0f, 700.0f);
    std::uniform_real_distribution<float> y_dist(100.0f, 500.0f);
    
    float start_x = x_dist(gen);
    float start_y = y_dist(gen);
    
    // Snap to grid
    start_x = std::round(start_x / 20.0f) * 20.0f;
    start_y = std::round(start_y / 20.0f) * 20.0f;
    
    auto snake = std::make_shared<Snake>(player_id, player_color, start_x, start_y);
    world_->addSnake(snake);
    player_ids_.insert(player_id);
    
    return true;
}

void GameSession::removePlayer(const std::string& player_id) {
    world_->removeSnake(player_id);
    player_ids_.erase(player_id);
}

bool GameSession::isPlayerInGame(const std::string& player_id) const {
    return player_ids_.find(player_id) != player_ids_.end();
}

void GameSession::processInput(const std::string& player_id,
                               const snakebite::Vector2& direction) {
    auto snake = world_->getSnake(player_id);
    if (snake && snake->isAlive()) {
        snake->setDirection(direction);
    }
}

snakebite::GameState GameSession::getGameState() const {
    return world_->toProto(game_id_, room_id_);
}

std::string GameSession::getGameId() const {
    return game_id_;
}

std::string GameSession::getRoomId() const {
    return room_id_;
}

bool GameSession::isActive() const {
    return active_;
}

void GameSession::setActive(bool active) {
    active_ = active;
}

int GameSession::getPlayerCount() const {
    return static_cast<int>(player_ids_.size());
}

} // namespace game
} // namespace snakebite

