#include <gtest/gtest.h>
#include "../src/core/TickEngine.hpp"
#include "../src/core/Logger.hpp"
#include "../src/core/ConfigLoader.hpp"

using namespace snakegame;

TEST(TickEngineTest, StartStop) {
    TickEngine engine(60);
    EXPECT_FALSE(engine.isRunning());
    
    engine.start();
    EXPECT_TRUE(engine.isRunning());
    
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    engine.stop();
    EXPECT_FALSE(engine.isRunning());
}

TEST(TickEngineTest, TickCount) {
    TickEngine engine(100); // 100 TPS for faster testing
    int tickCount = 0;
    
    engine.registerCallback([&tickCount](int64_t tick, double delta) {
        tickCount++;
    });
    
    engine.start();
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    engine.stop();
    
    EXPECT_GT(tickCount, 0);
}

TEST(ConfigLoaderTest, LoadConfig) {
    auto config = ConfigLoader::load("config/config.yaml");
    // TODO: Add assertions when config file exists
}

TEST(LoggerTest, BasicLogging) {
    Logger::initialize(LogLevel::INFO, "", true);
    Logger::info("Test log message");
    Logger::error("Test error message");
    // No assertions - just verify no crashes
}

