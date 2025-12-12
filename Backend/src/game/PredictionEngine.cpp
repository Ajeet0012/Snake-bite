#include "PredictionEngine.hpp"
#include "core/Logger.hpp"
#include "core/Time.hpp"
#include <algorithm>

namespace snakegame {

PredictionEngine::PredictionEngine() {
}

PredictionEngine::~PredictionEngine() {
}

void PredictionEngine::recordInput(const std::string& playerId, Direction direction, int64_t timestamp) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    InputCommand cmd;
    cmd.timestamp = timestamp;
    cmd.direction = direction;
    cmd.playerId = playerId;
    
    m_inputHistory[playerId].push_back(cmd);
    
    // Limit history
    if (m_inputHistory[playerId].size() > MAX_HISTORY) {
        m_inputHistory[playerId].pop_front();
    }
    
    // Apply immediately
    applyInput(playerId, cmd);
}

void PredictionEngine::applyInput(const std::string& playerId, const InputCommand& command) {
    auto stateIt = m_currentStates.find(playerId);
    if (stateIt == m_currentStates.end()) {
        return;
    }
    
    PredictedState& state = stateIt->second;
    state.direction = command.direction;
    state.timestamp = command.timestamp;
    
    // Move based on direction
    switch (command.direction) {
        case Direction::UP:
            state.position.y -= 1;
            break;
        case Direction::DOWN:
            state.position.y += 1;
            break;
        case Direction::LEFT:
            state.position.x -= 1;
            break;
        case Direction::RIGHT:
            state.position.x += 1;
            break;
    }
    
    // Record state
    m_stateHistory[playerId].push_back(state);
    if (m_stateHistory[playerId].size() > MAX_HISTORY) {
        m_stateHistory[playerId].pop_front();
    }
}

PredictionEngine::PredictedState PredictionEngine::predict(
    const std::string& playerId, int64_t targetTimestamp) {
    
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto stateIt = m_currentStates.find(playerId);
    if (stateIt == m_currentStates.end()) {
        return {};
    }
    
    PredictedState current = stateIt->second;
    
    // Apply all inputs up to target timestamp
    auto& inputs = m_inputHistory[playerId];
    for (const auto& input : inputs) {
        if (input.timestamp > current.timestamp && input.timestamp <= targetTimestamp) {
            applyInput(playerId, input);
            current = m_currentStates[playerId];
        }
    }
    
    return current;
}

void PredictionEngine::reconcile(const std::string& playerId, 
                                  const Position& serverPosition, 
                                  int64_t timestamp) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto stateIt = m_currentStates.find(playerId);
    if (stateIt == m_currentStates.end()) {
        return;
    }
    
    PredictedState& current = stateIt->second;
    
    // Find predicted state at server timestamp
    auto& history = m_stateHistory[playerId];
    auto it = std::find_if(history.rbegin(), history.rend(),
        [timestamp](const PredictedState& state) {
            return state.timestamp <= timestamp;
        });
    
    if (it != history.rend()) {
        // Check for divergence
        int32_t dx = std::abs(it->position.x - serverPosition.x);
        int32_t dy = std::abs(it->position.y - serverPosition.y);
        
        if (dx > 2 || dy > 2) {
            // Significant divergence, snap to server position
            current.position = serverPosition;
            current.timestamp = timestamp;
            
            // Remove inputs that were already processed by server
            auto& inputs = m_inputHistory[playerId];
            inputs.erase(
                std::remove_if(inputs.begin(), inputs.end(),
                    [timestamp](const InputCommand& cmd) {
                        return cmd.timestamp <= timestamp;
                    }),
                inputs.end()
            );
            
            LOG_DEBUG("Reconciled player {} position", playerId);
        }
    }
}

void PredictionEngine::setPlayerState(const std::string& playerId, 
                                     const Position& position, 
                                     Direction direction) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    PredictedState state;
    state.position = position;
    state.direction = direction;
    state.timestamp = Time::now().time_since_epoch().count();
    
    m_currentStates[playerId] = state;
}

PredictionEngine::PredictedState PredictionEngine::getCurrentState(const std::string& playerId) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_currentStates.find(playerId);
    if (it != m_currentStates.end()) {
        return it->second;
    }
    
    return {};
}

void PredictionEngine::cleanup(int64_t currentTime, int64_t maxAge) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    for (auto& [playerId, inputs] : m_inputHistory) {
        inputs.erase(
            std::remove_if(inputs.begin(), inputs.end(),
                [currentTime, maxAge](const InputCommand& cmd) {
                    return currentTime - cmd.timestamp > maxAge;
                }),
            inputs.end()
        );
    }
    
    for (auto& [playerId, states] : m_stateHistory) {
        states.erase(
            std::remove_if(states.begin(), states.end(),
                [currentTime, maxAge](const PredictedState& state) {
                    return currentTime - state.timestamp > maxAge;
                }),
            states.end()
        );
    }
}

} // namespace snakegame

