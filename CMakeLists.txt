cmake_minimum_required(VERSION 4.0)
project(laba3)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(laba3
        cat.cc
        cat.h
        city.cc
        city.h
        input.cc
        input.h
        main.cc
        name.cc
        name.h
        person.cc
        person.h
        route.cc
        route.h
        tasks.cc
        tasks.h)
