#include "CircuitBreaker.hpp"
#include "core/Logger.hpp"
#include <stdexcept>

namespace snakegame {

CircuitBreaker::CircuitBreaker(const std::string& serviceName, const Config& config)
    : m_serviceName(serviceName)
    , m_config(config)
{
}

CircuitBreaker::~CircuitBreaker() {
}

void CircuitBreaker::recordSuccess() {
    if (m_state == State::HALF_OPEN) {
        m_successCount++;
        if (m_successCount >= m_config.successThreshold) {
            transitionToClosed();
        }
    } else if (m_state == State::CLOSED) {
        // Reset failure count on success
        m_failureCount = 0;
    }
}

void CircuitBreaker::recordFailure() {
    m_failureCount++;
    m_lastFailureTime = Time::now().time_since_epoch().count();
    
    if (m_state == State::HALF_OPEN) {
        transitionToOpen();
    } else if (m_state == State::CLOSED) {
        if (m_failureCount >= m_config.failureThreshold) {
            transitionToOpen();
        }
    }
}

void CircuitBreaker::reset() {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_state = State::CLOSED;
    m_failureCount = 0;
    m_successCount = 0;
    m_lastFailureTime = 0;
    m_lastStateChange = Time::now().time_since_epoch().count();
}

std::string CircuitBreaker::getStateString() const {
    switch (m_state) {
        case State::CLOSED: return "CLOSED";
        case State::OPEN: return "OPEN";
        case State::HALF_OPEN: return "HALF_OPEN";
        default: return "UNKNOWN";
    }
}

void CircuitBreaker::transitionToOpen() {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_state != State::OPEN) {
        m_state = State::OPEN;
        m_lastStateChange = Time::now().time_since_epoch().count();
        m_successCount = 0;
        LOG_WARN("Circuit breaker OPEN for service: {}", m_serviceName);
    }
}

void CircuitBreaker::transitionToHalfOpen() {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_state == State::OPEN) {
        m_state = State::HALF_OPEN;
        m_lastStateChange = Time::now().time_since_epoch().count();
        m_successCount = 0;
        m_failureCount = 0;
        LOG_INFO("Circuit breaker HALF_OPEN for service: {}", m_serviceName);
    }
}

void CircuitBreaker::transitionToClosed() {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_state == State::HALF_OPEN) {
        m_state = State::CLOSED;
        m_lastStateChange = Time::now().time_since_epoch().count();
        m_failureCount = 0;
        m_successCount = 0;
        LOG_INFO("Circuit breaker CLOSED for service: {}", m_serviceName);
    }
}

bool CircuitBreaker::shouldTransitionToHalfOpen() const {
    if (m_state != State::OPEN) {
        return false;
    }
    
    int64_t now = Time::now().time_since_epoch().count();
    int64_t elapsed = now - m_lastStateChange;
    
    return elapsed >= m_config.timeoutMs;
}

} // namespace snakegame

