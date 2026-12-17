cmake_minimum_required(VERSION 3.10)
project(lab5 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(lab5 main.cpp)
target_link_libraries(lab5 Threads::Threads)

