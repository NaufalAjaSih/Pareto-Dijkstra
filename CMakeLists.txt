cmake_minimum_required(VERSION 3.15)
project(ParetoDijkstra VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files
set(SOURCES
    src/main.cpp
    src/core/graph.cpp
    src/core/pareto_dijkstra.cpp
    src/core/dijkstra.cpp
    src/generator/map_generator.cpp
    src/validator/brute_force.cpp
    src/utils/json_exporter.cpp
)

# Main executable
add_executable(pareto-dijkstra ${SOURCES})
target_include_directories(pareto-dijkstra PRIVATE src)

# Testing (optional, bisa ditambahkan nanti)
# enable_testing()
# add_executable(test_dominates tests/test_dominates.cpp src/core/pareto_dijkstra.cpp)