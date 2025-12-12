cmake_minimum_required(VERSION 3.20)

include(FetchContent)

FetchContent_Declare(
  catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.5.4
)
FetchContent_MakeAvailable(catch2)

set(TEST_SOURCES
    test_ecs.cpp
    test_spatialhash.cpp
    test_tickengine.cpp
    test_packetpipeline.cpp
    test_snakelogic.cpp
)

add_executable(backend_tests ${TEST_SOURCES})
target_link_libraries(backend_tests PRIVATE backend_lib Catch2::Catch2WithMain)
target_include_directories(backend_tests PRIVATE ${CMAKE_SOURCE_DIR}/src)

include(CTest)
include(Catch)
catch_discover_tests(backend_tests)

