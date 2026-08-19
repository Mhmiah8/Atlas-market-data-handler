cmake_minimum_required(VERSION 3.20)

project(atlas LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(atlas
    src/main.cpp
    src/metrics.cpp
    src/order_book.cpp
)
