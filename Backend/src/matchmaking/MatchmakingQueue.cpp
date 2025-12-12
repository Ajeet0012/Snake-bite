#include "MatchmakingQueue.hpp"

namespace snakegame {

void MatchmakingQueue::push(const MatchmakingJob& job) {
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_queue.push(job);
    }
    m_cv.notify_one();
}

std::optional<MatchmakingJob> MatchmakingQueue::pop() {
    std::unique_lock<std::mutex> lock(m_mutex);
    if (m_queue.empty()) {
        return std::nullopt;
    }
    auto job = m_queue.front();
    m_queue.pop();
    return job;
}

size_t MatchmakingQueue::size() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_queue.size();
}

} // namespace snakegame

