#pragma once

#include "../services/DBClient.hpp"
#include <string>
#include <memory>
#include <vector>
#include <unordered_map>

namespace snakegame {

/**
 * Repository - Base repository pattern for data access
 */
class Repository {
public:
    Repository(std::shared_ptr<DBClient> client);
    virtual ~Repository();

protected:
    std::shared_ptr<DBClient> m_client;
};

/**
 * PlayerRepository - Manages player data
 */
class PlayerRepository : public Repository {
public:
    PlayerRepository(std::shared_ptr<DBClient> client);
    
    struct Player {
        std::string id;
        std::string name;
        int32_t score;
        int32_t level;
    };

    bool createPlayer(const Player& player);
    Player getPlayer(const std::string& playerId);
    bool updatePlayer(const Player& player);
    bool deletePlayer(const std::string& playerId);
};

/**
 * GameRepository - Manages game session data
 */
class GameRepository : public Repository {
public:
    GameRepository(std::shared_ptr<DBClient> client);
    
    struct GameRecord {
        std::string gameId;
        std::string roomId;
        std::vector<std::string> playerIds;
        int64_t startTime;
        int64_t endTime;
    };

    bool createGame(const GameRecord& game);
    GameRecord getGame(const std::string& gameId);
    bool updateGame(const GameRecord& game);
};

} // namespace snakegame

