cmake_minimum_required(VERSION 3.10)
project(zmq_benchmark)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find libzmq using pkg-config
find_package(PkgConfig REQUIRED)
pkg_check_modules(ZMQ REQUIRED libzmq)

# Add include directories and link directories
include_directories(${ZMQ_INCLUDE_DIRS})
link_directories(${ZMQ_LIBRARY_DIRS})

# Build ping server
add_executable(ping_server ping_server.cpp)
target_link_libraries(ping_server ${ZMQ_LIBRARIES})

# Build ping client
add_executable(ping_client ping_client.cpp)
target_link_libraries(ping_client ${ZMQ_LIBRARIES})

