#pragma once

#include <string>
#include <memory>
#include <functional>
#include <unordered_map>

namespace snakegame {

/**
 * RedisClient - Interface for Redis operations
 */
class RedisClient {
public:
    RedisClient(const std::string& host, int port, const std::string& password = "");
    ~RedisClient();

    // Connection
    bool connect();
    void disconnect();
    bool isConnected() const { return m_connected; }

    // String operations
    bool set(const std::string& key, const std::string& value, int ttl = 0);
    std::string get(const std::string& key);
    bool del(const std::string& key);
    bool exists(const std::string& key);

    // Hash operations
    bool hset(const std::string& key, const std::string& field, const std::string& value);
    std::string hget(const std::string& key, const std::string& field);
    std::unordered_map<std::string, std::string> hgetall(const std::string& key);

    // Set operations
    bool sadd(const std::string& key, const std::string& member);
    bool srem(const std::string& key, const std::string& member);
    std::vector<std::string> smembers(const std::string& key);

    // Expiration
    bool expire(const std::string& key, int seconds);

private:
    std::string m_host;
    int m_port;
    std::string m_password;
    bool m_connected;
    void* m_context; // Redis context (hiredis)

    bool executeCommand(const std::string& command);
};

} // namespace snakegame

