cmake_minimum_required(VERSION 3.15)
project(Lab_6)

set(CMAKE_CXX_STANDARD 20)

add_executable(Lab_6 IntArray.cpp Driver.cpp IntArray.h SerializableIfc.h ContainerIfc.h ProfArray.h ProfArray.cpp)