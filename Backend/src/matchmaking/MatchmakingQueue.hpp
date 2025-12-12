#pragma once

#include <string>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <optional>

namespace snakegame {

struct MatchmakingJob {
    std::string playerId;
    std::string playerName;
    int32_t mmr{1500};
    std::string region;
};

/**
 * MatchmakingQueue - thread-safe FIFO queue for matchmaking jobs.
 */
class MatchmakingQueue {
public:
    void push(const MatchmakingJob& job);
    std::optional<MatchmakingJob> pop();
    size_t size() const;

private:
    mutable std::mutex m_mutex;
    std::condition_variable m_cv;
    std::queue<MatchmakingJob> m_queue;
};

} // namespace snakegame

