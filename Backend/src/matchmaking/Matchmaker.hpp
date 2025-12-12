#pragma once

#include "RoomAllocator.hpp"
#include <string>
#include <memory>
#include <queue>
#include <unordered_map>
#include <mutex>
#include <thread>
#include <atomic>
#include <cstdint>

namespace snakegame {

struct MatchmakingRequest {
    std::string playerId;
    std::string playerName;
    int32_t skillLevel;
    std::string matchType; // "quick", "ranked", "custom"
};

struct MatchmakingResult {
    std::string matchId;
    std::string roomId;
    std::string status; // "queued", "matched", "in_progress"
    int32_t estimatedWaitTime;
    std::vector<std::string> playerIds;
};

/**
 * Matchmaker - Handles player matchmaking logic
 */
class Matchmaker {
public:
    Matchmaker(std::shared_ptr<RoomAllocator> roomAllocator);
    ~Matchmaker();

    // Matchmaking
    MatchmakingResult queuePlayer(const MatchmakingRequest& request);
    bool cancelMatchmaking(const std::string& playerId);
    MatchmakingResult getMatchmakingStatus(const std::string& playerId);

    // Matchmaking loop
    void start();
    void stop();

private:
    void matchmakingLoop();
    void processQueue();
    std::shared_ptr<GameSession> findOrCreateRoom(const MatchmakingRequest& request);

    std::shared_ptr<RoomAllocator> m_roomAllocator;
    std::queue<MatchmakingRequest> m_queue;
    std::unordered_map<std::string, MatchmakingResult> m_activeMatches;
    std::mutex m_queueMutex;
    std::mutex m_matchesMutex;
    std::thread m_matchmakingThread;
    std::atomic<bool> m_running{false};
    std::atomic<size_t> m_nextMatchId{1};
};

} // namespace snakegame

