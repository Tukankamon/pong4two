cmake_minimum_required(VERSION 3.16)

project(pong C)

set(CMAKE_C_STANDARD 17)

add_library(pong_shared STATIC
    src/shared/utils.c
)
target_include_directories(pong_shared PUBLIC src/shared)

# Client
add_executable(client
    src/client/main.c
)
target_link_libraries(client PRIVATE pong_shared raylib)
target_include_directories(client PRIVATE src/client)

# Server
add_executable(server
    src/server/main.c
)
target_link_libraries(server PRIVATE pong_shared raylib)
target_include_directories(server PRIVATE src/server)
