cmake_minimum_required(VERSION 4.3)
project(List_4)

set(CMAKE_CXX_STANDARD 98)

add_executable(List_4 main.cpp
        Error.cpp
        Error.h
        Result.h
        Result.tpp)
