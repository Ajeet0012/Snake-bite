#pragma once

#include <string>
#include <memory>
#include <vector>
#include <functional>

namespace snakegame {

/**
 * KafkaProducer - Interface for Kafka event streaming
 */
class KafkaProducer {
public:
    using DeliveryCallback = std::function<void(bool success, const std::string& error)>;

    KafkaProducer(const std::string& brokers, const std::string& topicPrefix);
    ~KafkaProducer();

    // Connection
    bool connect();
    void disconnect();
    bool isConnected() const { return m_connected; }

    // Message publishing
    bool publish(const std::string& topic, const std::string& key, const std::string& message);
    bool publish(const std::string& topic, const std::string& message);
    bool publishAsync(const std::string& topic, const std::string& key, 
                     const std::string& message, DeliveryCallback callback);

    // Topic management
    std::string getFullTopicName(const std::string& topic) const;

private:
    std::string m_brokers;
    std::string m_topicPrefix;
    bool m_connected;
    void* m_producer; // rdkafka producer handle

    bool initializeProducer();
};

} // namespace snakegame

