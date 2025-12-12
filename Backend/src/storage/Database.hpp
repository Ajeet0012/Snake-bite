#pragma once

#include "../services/DBClient.hpp"
#include <memory>
#include <string>

namespace snakegame {

/**
 * Database - High-level database interface
 */
class Database {
public:
    Database(std::shared_ptr<DBClient> client);
    ~Database();

    // Initialize schema
    bool initializeSchema();

    // Health check
    bool healthCheck();

private:
    std::shared_ptr<DBClient> m_client;
};

} // namespace snakegame

