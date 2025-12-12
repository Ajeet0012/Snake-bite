#pragma once

#include <memory>
#include <vector>
#include "game.pb.h"
#include "GameSession.hpp"

namespace snakegame {

/**
 * GameStateSync - builds protobuf GameState snapshots for clients.
 */
class GameStateSync {
public:
    explicit GameStateSync(std::shared_ptr<GameSession> session);

    // Build and serialize the current game state
    std::vector<uint8_t> buildSerializedState();

private:
    std::shared_ptr<GameSession> m_session;
};

} // namespace snakegame

