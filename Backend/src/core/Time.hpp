#pragma once

#include <chrono>
#include <cstdint>
#include <thread>

namespace snakegame {

/**
 * Time - High-precision timing utilities using steady_clock
 */
class Time {
public:
    using Clock = std::chrono::steady_clock;
    using TimePoint = Clock::time_point;
    using Duration = Clock::duration;
    using Nanoseconds = std::chrono::nanoseconds;
    using Microseconds = std::chrono::microseconds;
    using Milliseconds = std::chrono::milliseconds;
    using Seconds = std::chrono::seconds;

    // Get current time point
    static TimePoint now() {
        return Clock::now();
    }

    // Get elapsed time since start
    static int64_t elapsedNanoseconds(TimePoint start) {
        return std::chrono::duration_cast<Nanoseconds>(now() - start).count();
    }

    static int64_t elapsedMicroseconds(TimePoint start) {
        return std::chrono::duration_cast<Microseconds>(now() - start).count();
    }

    static int64_t elapsedMilliseconds(TimePoint start) {
        return std::chrono::duration_cast<Milliseconds>(now() - start).count();
    }

    static double elapsedSeconds(TimePoint start) {
        return std::chrono::duration<double>(now() - start).count();
    }

    // Convert durations
    template<typename ToDuration, typename FromDuration>
    static int64_t convert(FromDuration duration) {
        return std::chrono::duration_cast<ToDuration>(duration).count();
    }

    // Sleep utilities
    static void sleepNanoseconds(int64_t ns) {
        std::this_thread::sleep_for(Nanoseconds(ns));
    }

    static void sleepMicroseconds(int64_t us) {
        std::this_thread::sleep_for(Microseconds(us));
    }

    static void sleepMilliseconds(int64_t ms) {
        std::this_thread::sleep_for(Milliseconds(ms));
    }

    static void sleepSeconds(double seconds) {
        std::this_thread::sleep_for(std::chrono::duration<double>(seconds));
    }

    // High-resolution timer
    class Timer {
    public:
        Timer() : m_start(Time::now()) {}
        
        void reset() {
            m_start = Time::now();
        }

        int64_t elapsedNs() const {
            return Time::elapsedNanoseconds(m_start);
        }

        double elapsedMs() const {
            return Time::elapsedMicroseconds(m_start) / 1000.0;
        }

        double elapsedSec() const {
            return Time::elapsedSeconds(m_start);
        }

    private:
        TimePoint m_start;
    };
};

} // namespace snakegame

