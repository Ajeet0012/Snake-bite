#include "core/Logger.hpp"
#include "core/ConfigLoader.hpp"
#include "core/TickEngine.hpp"
#include "networking/WebSocketServer.hpp"
#include "matchmaking/Matchmaker.hpp"
#include <iostream>
#include <signal.h>

std::unique_ptr<snakegame::WebSocketServer> g_server;
std::unique_ptr<snakegame::TickEngine> g_tickEngine;

void signalHandler(int signal) {
    LOG_INFO("Received signal {}, shutting down...", signal);
    if (g_server) {
        g_server->stop();
    }
    if (g_tickEngine) {
        g_tickEngine->stop();
    }
    exit(0);
}

int main(int argc, char* argv[]) {
    // Setup signal handlers
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);

    try {
        // Initialize logger
        snakegame::Logger::initialize();
        LOG_INFO("Starting Snake Game Backend Server");

        // Load configuration
        auto config = snakegame::ConfigLoader::load("config/config.yaml");
        if (!config) {
            LOG_ERROR("Failed to load configuration");
            return 1;
        }

        // Initialize tick engine
        g_tickEngine = std::make_unique<snakegame::TickEngine>(
            config->getInt("game.tick_rate", 60)
        );

        // Initialize WebSocket server
        g_server = std::make_unique<snakegame::WebSocketServer>(
            config->getString("server.host", "0.0.0.0"),
            config->getInt("server.websocket_port", 8081),
            config->getInt("server.threads", 4)
        );

        // Start tick engine
        g_tickEngine->start();

        // Start server
        LOG_INFO("Starting WebSocket server on port {}", 
                 config->getInt("server.websocket_port", 8081));
        g_server->start();

        // Run event loop
        g_server->run();

    } catch (const std::exception& e) {
        LOG_ERROR("Fatal error: {}", e.what());
        return 1;
    }

    return 0;
}

