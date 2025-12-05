cmake_minimum_required(VERSION 3.10)
project(feed_processor)

set(CMAKE_CXX_STANDARD 17)

find_package(PkgConfig REQUIRED)
pkg_check_modules(ZMQ REQUIRED libzmq)

# Include directories
include_directories(/opt/homebrew/include)
include_directories(${ZMQ_INCLUDE_DIRS})
include_directories(${CMAKE_SOURCE_DIR}/include)

# Library search path (IMPORTANT FIX)
link_directories(/opt/homebrew/lib)

add_executable(feed_processor
    src/main.cpp
    src/indicators.cpp
)

target_link_libraries(feed_processor
    zmq
    sqlite3
)

