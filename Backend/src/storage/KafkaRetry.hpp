#pragma once

#include "../services/KafkaProducer.hpp"
#include <string>
#include <vector>
#include <queue>
#include <mutex>
#include <thread>
#include <atomic>
#include <chrono>
#include <functional>

namespace snakegame {

/**
 * KafkaRetry - Retry mechanism for Kafka message publishing
 */
class KafkaRetry {
public:
    struct RetryMessage {
        std::string topic;
        std::string key;
        std::string message;
        int attempt{0};
        std::chrono::steady_clock::time_point nextRetry;
    };

    KafkaRetry(std::shared_ptr<KafkaProducer> producer,
               int maxRetries = 3,
               int initialBackoffMs = 100);
    ~KafkaRetry();

    // Message publishing with retry
    bool publishWithRetry(const std::string& topic, const std::string& key, 
                         const std::string& message);
    bool publishWithRetry(const std::string& topic, const std::string& message);

    // Retry queue management
    void processRetryQueue();
    void startRetryProcessor();
    void stopRetryProcessor();

    // Statistics
    size_t getPendingRetries() const;
    size_t getTotalRetries() const { return m_totalRetries; }
    size_t getFailedMessages() const { return m_failedMessages; }

private:
    std::shared_ptr<KafkaProducer> m_producer;
    int m_maxRetries;
    int m_initialBackoffMs;

    std::queue<RetryMessage> m_retryQueue;
    mutable std::mutex m_mutex;
    std::thread m_retryThread;
    std::atomic<bool> m_running{false};

    std::atomic<size_t> m_totalRetries{0};
    std::atomic<size_t> m_failedMessages{0};

    int calculateBackoff(int attempt) const;
};

} // namespace snakegame

