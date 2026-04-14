cmake_minimum_required(VERSION 3.15)
project(swarm_lab CXX)

set(CMAKE_CXX_STANDARD 20)

find_package(Crow CONFIG REQUIRED)

add_executable(server main.cpp)
target_link_libraries(server PRIVATE Crow::Crow)
