#include "GameStateSync.hpp"
#include "core/Logger.hpp"
#include "Food.hpp"
#include "Snake.hpp"

namespace snakegame {

GameStateSync::GameStateSync(std::shared_ptr<GameSession> session)
    : m_session(std::move(session)) {}

std::vector<uint8_t> GameStateSync::buildSerializedState() {
    snakegame::GameState protoState;

    auto world = m_session ? m_session->getWorld() : nullptr;
    if (world) {
        protoState.set_world_width(world->getWidth());
        protoState.set_world_height(world->getHeight());
    }

    auto snakes = world ? world->getAllSnakes() : std::vector<std::shared_ptr<Snake>>{};
    for (const auto& snake : snakes) {
        if (!snake) continue;
        auto* ps = protoState.add_snakes();
        ps->set_player_id(snake->getPlayerId());
        ps->set_name(snake->getName());
        ps->set_score(snake->getScore());
        ps->set_alive(snake->isAlive());
        ps->set_direction(static_cast<snakegame::PlayerMovement::Direction>(snake->getDirection()));
        for (const auto& segment : snake->getBody()) {
            auto* seg = ps->add_segments();
            seg->set_x(segment.x);
            seg->set_y(segment.y);
        }
    }

    auto foods = world ? world->getAllFood() : std::vector<std::shared_ptr<Food>>{};
    for (const auto& food : foods) {
        if (!food) continue;
        auto* pf = protoState.add_foods();
        pf->set_id(food->getId());
        pf->set_x(food->getPosition().x);
        pf->set_y(food->getPosition().y);
        pf->set_value(food->getValue());
    }

    std::vector<uint8_t> buffer(protoState.ByteSizeLong());
    if (!protoState.SerializeToArray(buffer.data(), static_cast<int>(buffer.size()))) {
        LOG_ERROR("Failed to serialize GameState proto");
        return {};
    }
    return buffer;
}

} // namespace snakegame

