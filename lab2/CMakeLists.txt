cmake_minimum_required(VERSION 3.10)
project(lab2 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(lab2 main.cpp)
target_link_libraries(lab2 Threads::Threads)

add_executable(lab2_nomutex main_nomutex.cpp)
target_link_libraries(lab2_nomutex Threads::Threads)
