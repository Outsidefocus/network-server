cmake_minimum_required(VERSION 4.0)
project(network)

set(CMAKE_CXX_STANDARD 14)

include_directories(src)
include_directories(src/common)

add_executable(network
        src/common/SocketCommon.cpp
        src/common/SocketCommon.h
        src/server/TCPServer.cpp
        src/server/TCPServer.h
        src/server/main.cpp
        src/client/TCPClient.cpp
        src/client/TCPClient.h
        src/client/main.cpp)
