cmake_minimum_required(VERSION 4.0)
project(LayingGrass)

set(CMAKE_CXX_STANDARD 20)

add_executable(LayingGrass main.cpp
        game.cpp
        game.hpp
        board.cpp
        board.hpp
        square.cpp
        square.hpp
        player.cpp
        player.hpp
        Tile.cpp
	Tile.h)
