#include "GameLoop.hpp"
#include "core/Logger.hpp"

namespace snakegame {

GameLoop::GameLoop(std::shared_ptr<GameSession> session,
                   std::shared_ptr<TickEngine> tickEngine,
                   std::shared_ptr<SnakeLogic> snakeLogic)
    : m_session(std::move(session))
    , m_tickEngine(std::move(tickEngine))
    , m_snakeLogic(std::move(snakeLogic)) {
}

GameLoop::~GameLoop() {
    stop();
}

void GameLoop::start() {
    if (m_running.exchange(true)) {
        return;
    }

    m_tickEngine->registerCallback(
        [this](int64_t tick, double dt) { onTick(tick, dt); });
    m_tickEngine->start();
    LOG_INFO("GameLoop started");
}

void GameLoop::stop() {
    if (!m_running.exchange(false)) {
        return;
    }
    m_tickEngine->stop();
    LOG_INFO("GameLoop stopped");
}

void GameLoop::addHook(UpdateHook hook) {
    m_hooks.push_back(std::move(hook));
}

void GameLoop::onTick(int64_t tick, double dt) {
    if (!m_running) {
        return;
    }

    // Advance simulation
    if (m_snakeLogic) {
        m_snakeLogic->update(dt);
    }

    // Hooks
    for (const auto& hook : m_hooks) {
        hook(tick, dt);
    }
}

} // namespace snakegame

