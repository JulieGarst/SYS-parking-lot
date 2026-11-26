cmake_minimum_required(VERSION 3.15...4.11)

project(PLCS VERSION 1.0
             DESCRIPTION "Parking Lot Control System"
             LANGUAGES CXX)

set(CMAKE_CXX_FLAGS "-Wall -pthread")   # pthread fordi vi bruger std::thread

set(CMAKE_CXX_STANDARD 11)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/build/bin")

add_subdirectory(Activity2/Single_car)
add_subdirectory(Activity2/multiple_car)
add_subdirectory(Activity3)
