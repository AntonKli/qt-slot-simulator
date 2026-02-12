cmake_minimum_required(VERSION 3.24)
project(qt-slot-simulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(core)
add_subdirectory(app-qt)

enable_testing()
add_subdirectory(tests)
