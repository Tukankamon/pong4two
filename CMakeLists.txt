cmake_minimum_required(VERSION 3.16)

project(pong C)

set(CMAKE_C_STANDARD 99)

add_executable(pong
    src/main.c
    src/utils.c
)

target_link_libraries(pong raylib)
