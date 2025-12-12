#pragma once

#include <string>
#include <memory>
#include <vector>
#include <unordered_map>

namespace snakegame {

struct QueryResult {
    std::vector<std::unordered_map<std::string, std::string>> rows;
    bool success;
    std::string error;
};

/**
 * DBClient - Interface for database operations
 */
class DBClient {
public:
    DBClient(const std::string& host, int port, const std::string& database,
             const std::string& user, const std::string& password);
    ~DBClient();

    // Connection
    bool connect();
    void disconnect();
    bool isConnected() const { return m_connected; }

    // Query execution
    QueryResult executeQuery(const std::string& query);
    QueryResult executePrepared(const std::string& query, 
                                const std::vector<std::string>& params);

    // Transaction management
    bool beginTransaction();
    bool commit();
    bool rollback();

private:
    std::string m_host;
    int m_port;
    std::string m_database;
    std::string m_user;
    std::string m_password;
    bool m_connected;
    void* m_connection; // Database connection handle

    bool initializeConnection();
};

} // namespace snakegame

