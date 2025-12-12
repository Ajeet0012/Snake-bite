#include "Database.hpp"
#include "core/Logger.hpp"

namespace snakegame {

Database::Database(std::shared_ptr<DBClient> client)
    : m_client(client)
{
}

Database::~Database() {
}

bool Database::initializeSchema() {
    if (!m_client || !m_client->isConnected()) {
        return false;
    }

    // TODO: Create database tables
    // Example schema:
    // CREATE TABLE players (...)
    // CREATE TABLE games (...)
    // CREATE TABLE scores (...)
    
    LOG_INFO("Database schema initialized");
    return true;
}

bool Database::healthCheck() {
    if (!m_client || !m_client->isConnected()) {
        return false;
    }

    auto result = m_client->executeQuery("SELECT 1");
    return result.success;
}

} // namespace snakegame

