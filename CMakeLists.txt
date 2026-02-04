cmake_minimum_required(VERSION 3.10)

# Project Name
project(SenaPool)

# Use C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Define the executable and source files
add_executable(sena-pool src/main.cpp)

# Output build info
message(STATUS "Configuring SenaPool build...")