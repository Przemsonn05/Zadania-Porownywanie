cmake_minimum_required(VERSION 3.12)
project(zadanie1 CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(program main.cpp)

if(MSVC)
  target_compile_options(program PRIVATE /W4 /utf-8 /permissive-)
else()
  target_compile_options(program PRIVATE -Wall -Wextra -pedantic)
endif()
