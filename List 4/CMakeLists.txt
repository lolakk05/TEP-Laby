cmake_minimum_required(VERSION 4.3)
project(List_4)

set(CMAKE_CXX_STANDARD 98)

add_executable(List_4 main.cpp
        Error.cpp
        Error.h
        Result.h
        UIInterface.cpp
        UIInterface.h
        Tree.cpp
        Tree.h
        constants.h
        Node.cpp
        Node.h
        ResultSaver.cpp
        ResultSaver.h
        ResultSaver.tpp)
