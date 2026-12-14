cmake_minimum_required(VERSION 3.15)
project(lynxhack_spatial LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(pybind11 CONFIG REQUIRED)

pybind11_add_module(lynxhack_spatial cpp_engine/bindings.cpp)

target_include_directories(lynxhack_spatial PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/contracts
    ${CMAKE_CURRENT_SOURCE_DIR}/cpp_engine
)