cmake_minimum_required(VERSION 4.4)
project(aoc C)

set(CMAKE_C_STANDARD 11)

add_executable(aoc runner/main.c
        common/solution.h)
