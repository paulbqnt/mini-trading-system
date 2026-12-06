cmake_minimum_required(VERSION 4.3)
project(MiniTradingSystem LANGUAGES CXX)
add_subdirectory(external/gtest)
set(CMAKE_CXX_STANDARD 23)
add_executable(MiniTradingSystem 
    src/market_data.cpp
)
target_link_libraries(MiniTradingSystem gtest_main)
include(GoogleTest)
gtest_discover_tests(MiniTradingSystem)
enable_testing()