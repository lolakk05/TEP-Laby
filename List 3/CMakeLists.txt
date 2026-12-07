cmake_minimum_required(VERSION 4.3)
project(List_3_)

set(CMAKE_CXX_STANDARD 98)

add_executable(List_3_ main.cpp Node.cpp Tree.cpp
        UIInterface.cpp
        UIInterface.h
        constants.h)
