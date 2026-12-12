cmake_minimum_required(VERSION 3.15)
project(P3_RealTimeBatchOS_Simulator)

set(CMAKE_CXX_STANDARD 14)

add_executable(P3_RealTimeBatchOS_Simulator arrayheap-student-proj5.h driver-proj5.cpp process-proj5.cpp arrayheap-prof-proj5.h process-proj5.h)