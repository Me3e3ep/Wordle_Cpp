cmake_minimum_required(VERSION 3.16)

project(Wordle LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(wordle
    main.cpp
    game.cpp
    guesser.cpp
)