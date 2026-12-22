cmake_minimum_required(VERSION 3.28)
project(Arkanoid)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.1
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(Arkanoid main.cpp
        game.cpp
        menu.cpp
        paletka.h
        pilka.h
        Stone.h
        game.h
        menu.h
        GameState.h)
target_link_libraries(Arkanoid PRIVATE SFML::Graphics)

add_executable(Testy testy.cpp)
target_link_libraries(Testy PRIVATE SFML::Graphics)