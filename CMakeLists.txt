cmake_minimum_required(VERSION 3.15)
project(ParetoDijkstra VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files
set(SOURCES
    src/main.cpp
    src/graph.cpp
    src/generator.cpp
    src/pareto.cpp
)

# Main executable
add_executable(pareto-dijkstra ${SOURCES})
target_include_directories(pareto-dijkstra PRIVATE src)

# Testing
enable_testing()

add_executable(test_f1_04 tests/test_f1_04.cpp src/graph.cpp)
target_include_directories(test_f1_04 PRIVATE src)
add_test(NAME test_f1_04 COMMAND test_f1_04)

add_executable(test_f1_05 tests/test_f1_05.cpp src/graph.cpp)
target_include_directories(test_f1_05 PRIVATE src)
add_test(NAME test_f1_05 COMMAND test_f1_05)

add_executable(test_loadmap tests/test_loadmap.cpp src/generator.cpp)
target_include_directories(test_loadmap PRIVATE src)
add_test(NAME test_loadmap COMMAND test_loadmap WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

add_executable(test_f1_07 tests/test_f1_07.cpp src/generator.cpp)
target_include_directories(test_f1_07 PRIVATE src)
add_test(NAME test_f1_07 COMMAND test_f1_07)

add_executable(test_f1_09 tests/test_f1_09.cpp src/generator.cpp src/graph.cpp)
target_include_directories(test_f1_09 PRIVATE src)
add_test(NAME test_f1_09 COMMAND test_f1_09 WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})