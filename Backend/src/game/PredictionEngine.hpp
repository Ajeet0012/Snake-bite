#pragma once

#include "Snake.hpp"
#include <unordered_map>
#include <deque>
#include <cstdint>
#include <mutex>
#include "core/Time.hpp"

namespace snakegame {

/**
 * PredictionEngine - Client-side prediction for smooth gameplay
 */
class PredictionEngine {
public:
    struct InputCommand {
        int64_t timestamp;
        Direction direction;
        std::string playerId;
    };

    struct PredictedState {
        int64_t timestamp;
        Position position;
        Direction direction;
    };

    PredictionEngine();
    ~PredictionEngine();

    // Input handling
    void recordInput(const std::string& playerId, Direction direction, int64_t timestamp);
    void applyInput(const std::string& playerId, const InputCommand& command);

    // Prediction
    PredictedState predict(const std::string& playerId, int64_t targetTimestamp);
    void reconcile(const std::string& playerId, const Position& serverPosition, int64_t timestamp);

    // State management
    void setPlayerState(const std::string& playerId, const Position& position, Direction direction);
    PredictedState getCurrentState(const std::string& playerId) const;

    // Cleanup
    void cleanup(int64_t currentTime, int64_t maxAge = 1000);

private:
    mutable std::mutex m_mutex;
    std::unordered_map<std::string, std::deque<InputCommand>> m_inputHistory;
    std::unordered_map<std::string, PredictedState> m_currentStates;
    std::unordered_map<std::string, std::deque<PredictedState>> m_stateHistory;
    
    static constexpr size_t MAX_HISTORY = 100;
};

} // namespace snakegame

