#include "Repository.hpp"
#include "core/Logger.hpp"

namespace snakegame {

Repository::Repository(std::shared_ptr<DBClient> client)
    : m_client(client)
{
}

Repository::~Repository() {
}

PlayerRepository::PlayerRepository(std::shared_ptr<DBClient> client)
    : Repository(client)
{
}

bool PlayerRepository::createPlayer(const Player& player) {
    // TODO: Implement INSERT query
    std::string query = "INSERT INTO players (id, name, score, level) VALUES ('" +
                       player.id + "', '" + player.name + "', " +
                       std::to_string(player.score) + ", " +
                       std::to_string(player.level) + ")";
    auto result = m_client->executeQuery(query);
    return result.success;
}

PlayerRepository::Player PlayerRepository::getPlayer(const std::string& playerId) {
    Player player;
    // TODO: Implement SELECT query
    std::string query = "SELECT * FROM players WHERE id = '" + playerId + "'";
    auto result = m_client->executeQuery(query);
    // TODO: Parse result into Player object
    return player;
}

bool PlayerRepository::updatePlayer(const Player& player) {
    // TODO: Implement UPDATE query
    return true;
}

bool PlayerRepository::deletePlayer(const std::string& playerId) {
    // TODO: Implement DELETE query
    return true;
}

GameRepository::GameRepository(std::shared_ptr<DBClient> client)
    : Repository(client)
{
}

bool GameRepository::createGame(const GameRecord& game) {
    // TODO: Implement INSERT query
    return true;
}

GameRepository::GameRecord GameRepository::getGame(const std::string& gameId) {
    GameRecord game;
    // TODO: Implement SELECT query
    return game;
}

bool GameRepository::updateGame(const GameRecord& game) {
    // TODO: Implement UPDATE query
    return true;
}

} // namespace snakegame

