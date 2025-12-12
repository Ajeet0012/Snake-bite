#pragma once

#include "GameSession.hpp"
#include "SpatialHashGrid.hpp"
#include "../networking/PacketPipeline.hpp"
#include <memory>
#include <unordered_map>

namespace snakegame {

/**
 * SnakeLogic - orchestrates per-tick snake updates, collisions, and scoring.
 */
class SnakeLogic {
public:
    SnakeLogic(std::shared_ptr<GameSession> session,
               std::shared_ptr<SpatialHashGrid> grid);

    void update(double dt);
    void handleInput(const std::string& playerId, Direction direction);

    // Serialize current state for broadcast
    PacketPipeline::Packet buildStatePacket(uint16_t type) const;

private:
    std::shared_ptr<GameSession> m_session;
    std::shared_ptr<SpatialHashGrid> m_grid;

    void syncSpatialIndex();
};

} // namespace snakegame

