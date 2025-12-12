#pragma once

#include <functional>
#include <thread>
#include <vector>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <future>
#include <atomic>
#include <memory>

namespace snakegame {

/**
 * ThreadPool - High-performance task scheduler with thread pool
 */
class ThreadPool {
public:
    using Task = std::function<void()>;

    explicit ThreadPool(size_t numThreads = std::thread::hardware_concurrency());
    ~ThreadPool();

    // Non-copyable
    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;

    // Submit tasks
    template<typename F, typename... Args>
    auto enqueue(F&& f, Args&&... args) -> std::future<typename std::result_of<F(Args...)>::type>;

    // Control
    void stop();
    void waitForCompletion();
    
    // Statistics
    size_t getQueueSize() const;
    size_t getActiveThreads() const { return m_activeThreads; }
    size_t getTotalTasks() const { return m_totalTasks; }

private:
    void workerThread();

    std::vector<std::thread> m_workers;
    std::queue<Task> m_tasks;
    std::mutex m_queueMutex;
    std::condition_variable m_condition;
    std::atomic<bool> m_stop{false};
    std::atomic<size_t> m_activeThreads{0};
    std::atomic<size_t> m_totalTasks{0};
};

// Template implementation
template<typename F, typename... Args>
auto ThreadPool::enqueue(F&& f, Args&&... args) 
    -> std::future<typename std::result_of<F(Args...)>::type> {
    
    using return_type = typename std::result_of<F(Args...)>::type;
    
    auto task = std::make_shared<std::packaged_task<return_type()>>(
        std::bind(std::forward<F>(f), std::forward<Args>(args)...)
    );

    std::future<return_type> result = task->get_future();

    {
        std::unique_lock<std::mutex> lock(m_queueMutex);
        if (m_stop) {
            throw std::runtime_error("ThreadPool is stopped");
        }

        m_tasks.emplace([task]() { (*task)(); });
        m_totalTasks++;
    }

    m_condition.notify_one();
    return result;
}

} // namespace snakegame

