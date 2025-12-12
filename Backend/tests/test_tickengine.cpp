#include <catch2/catch_test_macros.hpp>
#include "../src/core/TickEngine.hpp"
#include <thread>
#include <chrono>
#include <atomic>

using namespace snakegame;

TEST_CASE("TickEngine runs at expected rate", "[tickengine]") {
    TickEngine engine(100); // 100 TPS
    std::atomic<int> tickCount{0};
    engine.registerCallback([&tickCount](int64_t, double) { tickCount++; });

    engine.start();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    engine.stop();

    REQUIRE(tickCount.load() >= 8);
    REQUIRE(tickCount.load() <= 20);
}

TEST_CASE("TickEngine pauses and resumes", "[tickengine]") {
    TickEngine engine(60);
    std::atomic<int> tickCount{0};
    engine.registerCallback([&tickCount](int64_t, double) { tickCount++; });

    engine.start();
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    engine.pause();
    int pausedCount = tickCount.load();
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    REQUIRE(tickCount.load() == pausedCount);

    engine.resume();
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    engine.stop();
    REQUIRE(tickCount.load() > pausedCount);
}

