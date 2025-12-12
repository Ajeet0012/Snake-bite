#pragma once

#include <string>
#include <unordered_map>
#include <mutex>
#include <atomic>
#include <chrono>
#include <functional>
#include "core/Time.hpp"

namespace snakegame {

/**
 * CircuitBreaker - Circuit breaker pattern for external service resilience
 */
class CircuitBreaker {
public:
    enum class State {
        CLOSED,    // Normal operation
        OPEN,      // Failing, reject requests
        HALF_OPEN  // Testing if service recovered
    };

    struct Config {
        int failureThreshold{5};        // Open circuit after N failures
        int successThreshold{2};         // Close circuit after N successes
        int timeoutMs{60000};            // Timeout before trying half-open
        int windowSizeMs{60000};          // Time window for failure counting
    };

    CircuitBreaker(const std::string& serviceName, const Config& config = Config());
    ~CircuitBreaker();

    // Execute operation with circuit breaker protection
    template<typename T>
    T execute(std::function<T()> operation, std::function<T()> fallback = nullptr);

    // Manual control
    void recordSuccess();
    void recordFailure();
    void reset();

    // State queries
    State getState() const { return m_state; }
    std::string getStateString() const;
    bool isOpen() const { return m_state == State::OPEN; }
    bool isClosed() const { return m_state == State::CLOSED; }
    bool isHalfOpen() const { return m_state == State::HALF_OPEN; }

    // Statistics
    int getFailureCount() const { return m_failureCount; }
    int getSuccessCount() const { return m_successCount; }
    int64_t getLastFailureTime() const { return m_lastFailureTime; }

private:
    std::string m_serviceName;
    Config m_config;
    
    std::atomic<State> m_state{State::CLOSED};
    std::atomic<int> m_failureCount{0};
    std::atomic<int> m_successCount{0};
    std::atomic<int64_t> m_lastFailureTime{0};
    std::atomic<int64_t> m_lastStateChange{0};
    
    mutable std::mutex m_mutex;

    void transitionToOpen();
    void transitionToHalfOpen();
    void transitionToClosed();
    bool shouldTransitionToHalfOpen() const;
};

// Template implementation
template<typename T>
T CircuitBreaker::execute(std::function<T()> operation, std::function<T()> fallback) {
    if (m_state == State::OPEN) {
        if (shouldTransitionToHalfOpen()) {
            transitionToHalfOpen();
        } else {
            // Circuit is open, use fallback or throw
            if (fallback) {
                return fallback();
            }
            throw std::runtime_error("Circuit breaker is OPEN for service: " + m_serviceName);
        }
    }

    try {
        T result = operation();
        recordSuccess();
        return result;
    } catch (...) {
        recordFailure();
        if (fallback) {
            return fallback();
        }
        throw;
    }
}

} // namespace snakegame

