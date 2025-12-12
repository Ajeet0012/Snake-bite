#include "core/TickEngine.hpp"
#include <iostream>

namespace snakebite {
namespace core {

TickEngine::TickEngine(int ticks_per_second)
    : ticks_per_second_(ticks_per_second)
    , tick_interval_(1000 / ticks_per_second)
    , running_(false)
    , paused_(false)
    , current_tick_(0)
    , delta_time_(0.0)
{
}

TickEngine::~TickEngine() {
    stop();
}

void TickEngine::start() {
    if (running_) {
        return;
    }
    
    running_ = true;
    paused_ = false;
    current_tick_ = 0;
    last_tick_time_ = std::chrono::high_resolution_clock::now();
    
    tick_thread_ = std::thread(&TickEngine::tickLoop, this);
}

void TickEngine::stop() {
    if (!running_) {
        return;
    }
    
    running_ = false;
    cv_.notify_all();
    
    if (tick_thread_.joinable()) {
        tick_thread_.join();
    }
}

void TickEngine::pause() {
    std::lock_guard<std::mutex> lock(mutex_);
    paused_ = true;
}

void TickEngine::resume() {
    std::lock_guard<std::mutex> lock(mutex_);
    paused_ = false;
    cv_.notify_all();
}

void TickEngine::setTickCallback(TickCallback callback) {
    std::lock_guard<std::mutex> lock(mutex_);
    tick_callback_ = std::move(callback);
}

int64_t TickEngine::getCurrentTick() const {
    return current_tick_.load();
}

double TickEngine::getDeltaTime() const {
    return delta_time_;
}

bool TickEngine::isRunning() const {
    return running_.load();
}

void TickEngine::tickLoop() {
    while (running_) {
        {
            std::unique_lock<std::mutex> lock(mutex_);
            cv_.wait(lock, [this] { return !paused_ || !running_; });
        }
        
        if (!running_) {
            break;
        }
        
        auto current_time = std::chrono::high_resolution_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            current_time - last_tick_time_
        ).count();
        
        delta_time_ = elapsed / 1000.0;
        last_tick_time_ = current_time;
        
        if (tick_callback_) {
            tick_callback_(current_tick_.load(), delta_time_);
        }
        
        current_tick_++;
        
        std::this_thread::sleep_for(tick_interval_);
    }
}

} // namespace core
} // namespace snakebite

