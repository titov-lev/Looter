cmake_minimum_required(VERSION 4.3)
project(looter C)

set(CMAKE_C_STANDARD 11)

add_executable(looter src/game.c
        src/world.c
        src/main.c
        h_files/game.h
        h_files/world.h
        src/render.c
        h_files/render.h
)
