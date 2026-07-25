cmake_minimum_required(VERSION 3.16)
project(LibraryManagementSystem VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(library
    src/main.cpp
    src/LibraryManager.cpp
)

target_include_directories(library PRIVATE include)

if(MSVC)
    target_compile_options(library PRIVATE /W4 /permissive-)
else()
    target_compile_options(library PRIVATE -Wall -Wextra -Wpedantic)
endif()
