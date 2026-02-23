cmake_minimum_required(VERSION 4.0)
project(Assignment4)

set(CMAKE_CXX_STANDARD 20)

# Collect all .cpp sources in src/ and add executable
file(GLOB SOURCES "${CMAKE_SOURCE_DIR}/src/*.cpp")
add_executable(Assignment4 ${SOURCES})

# Add include directory for headers
target_include_directories(Assignment4 PRIVATE ${CMAKE_SOURCE_DIR}/include)
