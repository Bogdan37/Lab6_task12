cmake_minimum_required(VERSION 3.14)


project(Lab6_task12)


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


set(SOURCES
        main.cpp
        player.cpp
        game.h
        task.h
)


add_executable(Lab6_task12 ${SOURCES})


if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")

    target_compile_options(Lab6_task12 PRIVATE -fcoroutines)
endif()