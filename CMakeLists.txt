cmake_minimum_required(VERSION 3.15)

# Tell CMake this is your project
project(DegreeSeperation)

# Use C++17
set(CMAKE_CXX_STANDARD 17)

# Your main file
add_executable(DegreeSeperation src/main.cpp src/data.cpp src/loadFiles.cpp)


# Tell CMake where to find headers
target_include_directories(DegreeSeperation PRIVATE include)

