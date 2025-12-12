#pragma once

#include "SnakeLogic.hpp"
#include "GameSession.hpp"
#include "SpatialHashGrid.hpp"
#include "core/TickEngine.hpp"
#include <memory>
#include <functional>
#include <atomic>
#include <vector>

namespace snakegame {

/**
 * GameLoop - coordinates the TickEngine and high-level game update flow.
 */
class GameLoop {
public:
    using UpdateHook = std::function<void(int64_t tick, double dt)>;

    GameLoop(std::shared_ptr<GameSession> session,
             std::shared_ptr<TickEngine> tickEngine,
             std::shared_ptr<SnakeLogic> snakeLogic);

    ~GameLoop();

    void start();
    void stop();

    void addHook(UpdateHook hook);

private:
    std::shared_ptr<GameSession> m_session;
    std::shared_ptr<TickEngine> m_tickEngine;
    std::shared_ptr<SnakeLogic> m_snakeLogic;
    std::vector<UpdateHook> m_hooks;
    std::atomic<bool> m_running{false};

    void onTick(int64_t tick, double dt);
};

} // namespace snakegame

