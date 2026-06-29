cmake_minimum_required(VERSION 3.16)
project(arixTest)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(arixTest
    scanner.cpp
)

target_link_libraries(arixTest PRIVATE arixLib doctest)