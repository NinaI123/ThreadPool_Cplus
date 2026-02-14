cmake_minimum_required(VERSION 3.10)
project(ThreadPool)

# Set C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# Create executable
add_executable(threadpool main.cpp)

# Link threading library (required on Linux/Mac)
if(NOT WIN32)
    find_package(Threads REQUIRED)
    target_link_libraries(threadpool Threads::Threads)
endif()
