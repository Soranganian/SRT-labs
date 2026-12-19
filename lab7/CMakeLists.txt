cmake_minimum_required(VERSION 3.10)
project(lab7 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(UDPServer UDPServer.cpp)
add_executable(UDPClient UDPClient.cpp)
add_executable(TCPServer TCPServer.cpp)
add_executable(TCPClient TCPClient.cpp)
