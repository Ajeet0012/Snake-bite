cmake_minimum_required(VERSION 3.20)
project(SnakeBiteBackend VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build options
option(BUILD_TESTS "Build unit tests" ON)
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/src)
include_directories(${CMAKE_BINARY_DIR}/proto)

# Find dependencies
find_package(Protobuf REQUIRED)
find_package(Boost REQUIRED COMPONENTS system filesystem thread)
find_package(Threads REQUIRED)
find_package(OpenSSL REQUIRED)

# Redis and Kafka (assuming hiredis and librdkafka)
find_path(HIREDIS_INCLUDE_DIR hiredis/hiredis.h)
find_library(HIREDIS_LIBRARY hiredis)
find_path(RDKAFKA_INCLUDE_DIR librdkafka/rdkafka.h)
find_library(RDKAFKA_LIBRARY rdkafka)

# Protobuf generation
set(PROTO_FILES
    proto/GameState.proto
    proto/InputEvent.proto
    proto/Matchmaking.proto
)

protobuf_generate_cpp(PROTO_SRCS PROTO_HDRS ${PROTO_FILES})

# Source files
set(CORE_SOURCES
    src/core/TickEngine.cpp
    src/core/Logger.cpp
    src/core/ConfigLoader.cpp
)

set(GAME_SOURCES
    src/game/Snake.cpp
    src/game/Food.cpp
    src/game/World.cpp
    src/game/Collision.cpp
    src/game/GameSession.cpp
)

set(NETWORKING_SOURCES
    src/networking/WebSocketServer.cpp
    src/networking/WebSocketSession.cpp
    src/networking/HTTPHandler.cpp
    src/networking/ConnectionManager.cpp
)

set(MATCHMAKING_SOURCES
    src/matchmaking/RoomAllocator.cpp
    src/matchmaking/Matchmaker.cpp
    src/matchmaking/GameRoom.cpp
)

set(SERVICES_SOURCES
    src/services/RedisClient.cpp
    src/services/KafkaProducer.cpp
    src/services/DBClient.cpp
)

set(STORAGE_SOURCES
    src/storage/PlayerRepository.cpp
    src/storage/GameRepository.cpp
)

set(UTILS_SOURCES
    src/utils/Serializer.cpp
    src/utils/Validator.cpp
    src/utils/MathUtils.cpp
)

set(API_SOURCES
    src/api/GameAPI.cpp
    src/api/MatchmakingAPI.cpp
    src/api/HealthAPI.cpp
)

set(MAIN_SOURCE
    src/main.cpp
)

# Create library
add_library(snakebite_core STATIC
    ${CORE_SOURCES}
    ${GAME_SOURCES}
    ${NETWORKING_SOURCES}
    ${MATCHMAKING_SOURCES}
    ${SERVICES_SOURCES}
    ${STORAGE_SOURCES}
    ${UTILS_SOURCES}
    ${API_SOURCES}
    ${PROTO_SRCS}
)

target_link_libraries(snakebite_core
    ${Protobuf_LIBRARIES}
    Boost::system
    Boost::filesystem
    Boost::thread
    Threads::Threads::Threads
    OpenSSL::SSL
    OpenSSL::Crypto
    ${HIREDIS_LIBRARY}
    ${RDKAFKA_LIBRARY}
)

target_include_directories(snakebite_core PUBLIC
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_BINARY_DIR}/proto
    ${Protobuf_INCLUDE_DIRS}
    ${Boost_INCLUDE_DIRS}
    ${HIREDIS_INCLUDE_DIR}
    ${RDKAFKA_INCLUDE_DIR}
)

# Executable
add_executable(snakebite_server ${MAIN_SOURCE})
target_link_libraries(snakebite_server snakebite_core)

# Tests
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# Installation
install(TARGETS snakebite_server
    RUNTIME DESTINATION bin
)

install(DIRECTORY config/
    DESTINATION etc/snakebite
)

