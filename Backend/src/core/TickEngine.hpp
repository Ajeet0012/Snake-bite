#pragma once

#include <functional>
#include <chrono>
#include <thread>
#include <atomic>
#include <mutex>
#include <condition_variable>

namespace snakebite {
namespace core {

class TickEngine {
public:
    using TickCallback = std::function<void(int64_t tick_number, double delta_time)>;

    TickEngine(int ticks_per_second = 60);
    ~TickEngine();

    void start();
    void stop();
    void pause();
    void resume();

    void setTickCallback(TickCallback callback);
    
    int64_t getCurrentTick() const;
    double getDeltaTime() const;
    bool isRunning() const;

private:
    void tickLoop();

    int ticks_per_second_;
    std::chrono::milliseconds tick_interval_;
    
    std::atomic<bool> running_;
    std::atomic<bool> paused_;
    std::atomic<int64_t> current_tick_;
    
    std::thread tick_thread_;
    std::mutex mutex_;
    std::condition_variable cv_;
    
    TickCallback tick_callback_;
    
    std::chrono::high_resolution_clock::time_point last_tick_time_;
    double delta_time_;
};

} // namespace core
} // namespace snakebite

