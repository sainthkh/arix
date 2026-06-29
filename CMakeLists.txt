cmake_minimum_required(VERSION 3.16)
project(arixRoot)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(vendors/doctest)
add_subdirectory(lib)
add_subdirectory(test)
add_subdirectory(src)
