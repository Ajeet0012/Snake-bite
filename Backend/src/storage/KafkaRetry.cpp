#include "KafkaRetry.hpp"
#include "core/Logger.hpp"
#include <cmath>
#include <queue>
#include <thread>

namespace snakegame {

KafkaRetry::KafkaRetry(std::shared_ptr<KafkaProducer> producer,
                       int maxRetries, int initialBackoffMs)
    : m_producer(producer)
    , m_maxRetries(maxRetries)
    , m_initialBackoffMs(initialBackoffMs)
{
}

KafkaRetry::~KafkaRetry() {
    stopRetryProcessor();
}

bool KafkaRetry::publishWithRetry(const std::string& topic, const std::string& key,
                                  const std::string& message) {
    if (!m_producer || !m_producer->isConnected()) {
        LOG_ERROR("Kafka producer not connected");
        return false;
    }

    // Try immediate publish
    if (m_producer->publish(topic, key, message)) {
        return true;
    }

    // Add to retry queue
    RetryMessage retryMsg;
    retryMsg.topic = topic;
    retryMsg.key = key;
    retryMsg.message = message;
    retryMsg.attempt = 0;
    retryMsg.nextRetry = std::chrono::steady_clock::now() + 
                        std::chrono::milliseconds(calculateBackoff(0));

    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_retryQueue.push(retryMsg);
    }

    return false;
}

bool KafkaRetry::publishWithRetry(const std::string& topic, const std::string& message) {
    return publishWithRetry(topic, "", message);
}

void KafkaRetry::processRetryQueue() {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_retryQueue.empty()) {
        return;
    }

    auto now = std::chrono::steady_clock::now();
    std::queue<RetryMessage> newQueue;

    while (!m_retryQueue.empty()) {
        RetryMessage msg = m_retryQueue.front();
        m_retryQueue.pop();

        if (now >= msg.nextRetry) {
            // Try to publish
            if (m_producer && m_producer->isConnected() && 
                m_producer->publish(msg.topic, msg.key, msg.message)) {
                // Success
                continue;
            }

            // Failed, increment attempt
            msg.attempt++;
            m_totalRetries++;

            if (msg.attempt < m_maxRetries) {
                // Schedule retry
                msg.nextRetry = now + std::chrono::milliseconds(calculateBackoff(msg.attempt));
                newQueue.push(msg);
            } else {
                // Max retries exceeded
                m_failedMessages++;
                LOG_ERROR("Failed to publish message after {} retries", m_maxRetries);
            }
        } else {
            // Not time to retry yet
            newQueue.push(msg);
        }
    }

    m_retryQueue = newQueue;
}

void KafkaRetry::startRetryProcessor() {
    if (m_running) {
        return;
    }

    m_running = true;
    m_retryThread = std::thread([this]() {
        while (m_running) {
            processRetryQueue();
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    });

    LOG_INFO("Kafka retry processor started");
}

void KafkaRetry::stopRetryProcessor() {
    if (!m_running) {
        return;
    }

    m_running = false;
    if (m_retryThread.joinable()) {
        m_retryThread.join();
    }

    LOG_INFO("Kafka retry processor stopped");
}

size_t KafkaRetry::getPendingRetries() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_retryQueue.size();
}

int KafkaRetry::calculateBackoff(int attempt) const {
    // Exponential backoff: initialBackoff * 2^attempt
    return m_initialBackoffMs * static_cast<int>(std::pow(2, attempt));
}

} // namespace snakegame

