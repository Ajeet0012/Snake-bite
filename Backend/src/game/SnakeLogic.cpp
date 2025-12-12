#include "SnakeLogic.hpp"
#include "Collision.hpp"
#include "core/Logger.hpp"
#include <algorithm>

namespace snakegame {

SnakeLogic::SnakeLogic(std::shared_ptr<GameSession> session,
                       std::shared_ptr<SpatialHashGrid> grid)
    : m_session(std::move(session))
    , m_grid(std::move(grid)) {
}

void SnakeLogic::handleInput(const std::string& playerId, Direction direction) {
    if (m_session) {
        m_session->handleInput(playerId, direction);
    }
}

void SnakeLogic::syncSpatialIndex() {
    if (!m_session || !m_grid) return;
    m_grid->clear();
    auto world = m_session->getWorld();
    if (!world) return;

    for (const auto& snake : world->getAllSnakes()) {
        if (!snake) continue;
        auto head = snake->getHead();
        m_grid->insert(snake->getPlayerId(), head);
    }
}

void SnakeLogic::update(double dt) {
    if (!m_session) return;

    // Update game session (moves snakes, spawns food, handles collisions)
    m_session->update(dt);

    // Refresh spatial hash for fast queries
    syncSpatialIndex();
}

PacketPipeline::Packet SnakeLogic::buildStatePacket(uint16_t type) const {
    // Build a simple binary snapshot using PacketPipeline
    // Here we just encode tick and snake count for illustration; extend as needed.
    struct SnapshotHeader {
        int64_t tick;
        uint32_t snakeCount;
    };

    SnapshotHeader header{};
    if (m_session) {
        header.tick = 0; // TODO: wire actual tick
        auto world = m_session->getWorld();
        header.snakeCount = world ? static_cast<uint32_t>(world->getAllSnakes().size()) : 0;
    }

    auto data = PacketPipeline::serialize(header);
    return PacketPipeline::createPacket(type, data);
}

} // namespace snakegame

