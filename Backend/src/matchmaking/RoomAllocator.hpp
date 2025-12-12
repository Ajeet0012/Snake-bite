#pragma once

#include <string>
#include <memory>
#include <vector>
#include <unordered_map>
#include <mutex>
#include <cstdint>

namespace snakegame {

class GameSession;

/**
 * RoomAllocator - Manages game room allocation and lifecycle
 */
class RoomAllocator {
public:
    RoomAllocator(int32_t worldWidth = 1000, int32_t worldHeight = 1000);
    ~RoomAllocator();

    // Room management
    std::string createRoom(int32_t maxPlayers = 10);
    bool removeRoom(const std::string& roomId);
    std::shared_ptr<GameSession> getRoom(const std::string& roomId);
    std::vector<std::string> getAvailableRooms() const;
    std::shared_ptr<GameSession> findRoomWithSpace() const;

    // Statistics
    size_t getRoomCount() const;
    size_t getTotalPlayerCount() const;

private:
    std::unordered_map<std::string, std::shared_ptr<GameSession>> m_rooms;
    mutable std::mutex m_mutex;
    int32_t m_worldWidth;
    int32_t m_worldHeight;
    std::atomic<size_t> m_nextRoomId{1};

    std::string generateRoomId();
};

} // namespace snakegame

