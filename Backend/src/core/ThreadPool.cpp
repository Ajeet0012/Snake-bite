#include "ThreadPool.hpp"
#include "Logger.hpp"
#include <stdexcept>

namespace snakegame {

ThreadPool::ThreadPool(size_t numThreads) {
    for (size_t i = 0; i < numThreads; ++i) {
        m_workers.emplace_back([this] { workerThread(); });
    }
    LOG_INFO("ThreadPool created with {} threads", numThreads);
}

ThreadPool::~ThreadPool() {
    stop();
}

void ThreadPool::workerThread() {
    while (true) {
        Task task;
        {
            std::unique_lock<std::mutex> lock(m_queueMutex);
            m_condition.wait(lock, [this] { 
                return m_stop || !m_tasks.empty(); 
            });

            if (m_stop && m_tasks.empty()) {
                return;
            }

            task = std::move(m_tasks.front());
            m_tasks.pop();
            m_activeThreads++;
        }

        try {
            task();
        } catch (const std::exception& e) {
            LOG_ERROR("Exception in thread pool task: {}", e.what());
        }

        m_activeThreads--;
    }
}

void ThreadPool::stop() {
    {
        std::unique_lock<std::mutex> lock(m_queueMutex);
        m_stop = true;
    }

    m_condition.notify_all();

    for (std::thread& worker : m_workers) {
        if (worker.joinable()) {
            worker.join();
        }
    }
}

void ThreadPool::waitForCompletion() {
    while (true) {
        std::unique_lock<std::mutex> lock(m_queueMutex);
        if (m_tasks.empty() && m_activeThreads == 0) {
            break;
        }
        lock.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

size_t ThreadPool::getQueueSize() const {
    std::lock_guard<std::mutex> lock(m_queueMutex);
    return m_tasks.size();
}

} // namespace snakegame

