cmake_minimum_required(VERSION 3.10)
project(lab4 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(lab4 main.cpp)
target_link_libraries(lab4 Threads::Threads)

