cmake_minimum_required(VERSION 3.24)

project(qt-slot-simulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default output layout (helps packaging and running)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

option(QTSS_BUILD_APP "Build Qt GUI application" ON)
option(QTSS_BUILD_TESTS "Build tests" ON)

add_subdirectory(core)

if (QTSS_BUILD_APP)
    add_subdirectory(app-qt)
endif()

include(CTest)
if (BUILD_TESTING AND QTSS_BUILD_TESTS)
    add_subdirectory(tests)
endif()
