#include "RoomAllocator.hpp"
#include "../game/GameSession.hpp"
#include "core/Logger.hpp"
#include <sstream>
#include <iomanip>

namespace snakegame {

RoomAllocator::RoomAllocator(int32_t worldWidth, int32_t worldHeight)
    : m_worldWidth(worldWidth)
    , m_worldHeight(worldHeight)
{
}

RoomAllocator::~RoomAllocator() {
}

std::string RoomAllocator::createRoom(int32_t maxPlayers) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::string roomId = generateRoomId();
    auto session = std::make_shared<GameSession>(roomId, m_worldWidth, m_worldHeight);
    m_rooms[roomId] = session;

    LOG_INFO("Created room: {}", roomId);
    return roomId;
}

bool RoomAllocator::removeRoom(const std::string& roomId) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_rooms.find(roomId);
    if (it != m_rooms.end()) {
        it->second->stop();
        m_rooms.erase(it);
        LOG_INFO("Removed room: {}", roomId);
        return true;
    }
    return false;
}

std::shared_ptr<GameSession> RoomAllocator::getRoom(const std::string& roomId) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_rooms.find(roomId);
    if (it != m_rooms.end()) {
        return it->second;
    }
    return nullptr;
}

std::vector<std::string> RoomAllocator::getAvailableRooms() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    std::vector<std::string> available;

    for (const auto& [roomId, session] : m_rooms) {
        if (!session->isFull() && session->isRunning()) {
            available.push_back(roomId);
        }
    }

    return available;
}

std::shared_ptr<GameSession> RoomAllocator::findRoomWithSpace() const {
    std::lock_guard<std::mutex> lock(m_mutex);

    for (const auto& [roomId, session] : m_rooms) {
        if (!session->isFull() && session->isRunning()) {
            return session;
        }
    }

    return nullptr;
}

size_t RoomAllocator::getRoomCount() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_rooms.size();
}

size_t RoomAllocator::getTotalPlayerCount() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    size_t total = 0;
    for (const auto& [roomId, session] : m_rooms) {
        total += session->getPlayerCount();
    }
    return total;
}

std::string RoomAllocator::generateRoomId() {
    size_t id = m_nextRoomId++;
    std::ostringstream oss;
    oss << "room_" << std::setfill('0') << std::setw(8) << id;
    return oss.str();
}

} // namespace snakegame

