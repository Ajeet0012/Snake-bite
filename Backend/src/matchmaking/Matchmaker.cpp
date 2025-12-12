#include "Matchmaker.hpp"
#include "../game/GameSession.hpp"
#include "core/Logger.hpp"
#include <chrono>
#include <sstream>
#include <iomanip>

namespace snakegame {

Matchmaker::Matchmaker(std::shared_ptr<RoomAllocator> roomAllocator)
    : m_roomAllocator(roomAllocator)
{
}

Matchmaker::~Matchmaker() {
    stop();
}

MatchmakingResult Matchmaker::queuePlayer(const MatchmakingRequest& request) {
    std::lock_guard<std::mutex> lock(m_queueMutex);
    
    // Check if player is already queued
    for (const auto& queued : m_queue) {
        if (queued.playerId == request.playerId) {
            return getMatchmakingStatus(request.playerId);
        }
    }

    m_queue.push(request);
    LOG_INFO("Player {} queued for matchmaking", request.playerId);

    MatchmakingResult result;
    result.matchId = "match_" + std::to_string(m_nextMatchId++);
    result.status = "queued";
    result.estimatedWaitTime = 5; // seconds

    {
        std::lock_guard<std::mutex> matchLock(m_matchesMutex);
        m_activeMatches[request.playerId] = result;
    }

    return result;
}

bool Matchmaker::cancelMatchmaking(const std::string& playerId) {
    std::lock_guard<std::mutex> queueLock(m_queueMutex);
    
    // Remove from queue
    std::queue<MatchmakingRequest> newQueue;
    bool found = false;
    
    while (!m_queue.empty()) {
        auto req = m_queue.front();
        m_queue.pop();
        if (req.playerId != playerId) {
            newQueue.push(req);
        } else {
            found = true;
        }
    }
    m_queue = newQueue;

    // Remove from active matches
    {
        std::lock_guard<std::mutex> matchLock(m_matchesMutex);
        m_activeMatches.erase(playerId);
    }

    if (found) {
        LOG_INFO("Matchmaking cancelled for player {}", playerId);
    }

    return found;
}

MatchmakingResult Matchmaker::getMatchmakingStatus(const std::string& playerId) {
    std::lock_guard<std::mutex> lock(m_matchesMutex);
    auto it = m_activeMatches.find(playerId);
    if (it != m_activeMatches.end()) {
        return it->second;
    }

    MatchmakingResult result;
    result.status = "not_found";
    return result;
}

void Matchmaker::start() {
    if (m_running) {
        return;
    }

    m_running = true;
    m_matchmakingThread = std::thread(&Matchmaker::matchmakingLoop, this);
    LOG_INFO("Matchmaker started");
}

void Matchmaker::stop() {
    if (!m_running) {
        return;
    }

    m_running = false;
    if (m_matchmakingThread.joinable()) {
        m_matchmakingThread.join();
    }
    LOG_INFO("Matchmaker stopped");
}

void Matchmaker::matchmakingLoop() {
    while (m_running) {
        processQueue();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void Matchmaker::processQueue() {
    std::lock_guard<std::mutex> queueLock(m_queueMutex);
    
    if (m_queue.empty()) {
        return;
    }

    // Process up to 10 players at a time
    for (int i = 0; i < 10 && !m_queue.empty(); ++i) {
        auto request = m_queue.front();
        m_queue.pop();

        auto room = findOrCreateRoom(request);
        if (room) {
            if (room->addPlayer(request.playerId, request.playerName)) {
                MatchmakingResult result;
                result.matchId = "match_" + std::to_string(m_nextMatchId++);
                result.roomId = room->getSessionId();
                result.status = "matched";
                result.estimatedWaitTime = 0;
                result.playerIds = room->getPlayerIds();

                {
                    std::lock_guard<std::mutex> matchLock(m_matchesMutex);
                    m_activeMatches[request.playerId] = result;
                }

                LOG_INFO("Player {} matched to room {}", request.playerId, result.roomId);
            } else {
                // Room full, re-queue
                m_queue.push(request);
            }
        }
    }
}

std::shared_ptr<GameSession> Matchmaker::findOrCreateRoom(const MatchmakingRequest& request) {
    // Try to find existing room with space
    auto room = m_roomAllocator->findRoomWithSpace();
    if (room) {
        return room;
    }

    // Create new room
    std::string roomId = m_roomAllocator->createRoom();
    auto newRoom = m_roomAllocator->getRoom(roomId);
    if (newRoom) {
        newRoom->start();
    }
    return newRoom;
}

} // namespace snakegame

