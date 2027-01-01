cmake_minimum_required(VERSION 3.15)
project(lynxhack_spatial LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Python COMPONENTS Interpreter Development.Module REQUIRED) 
add_subdirectory(extern/pybind11)

add_library(llf_core STATIC 
    cpp_engine/address_normalizer.cpp 
    cpp_engine/spatial_store.cpp 
    cpp_engine/fuzzy_match.cpp
    cpp_engine/kd_tree.hpp
)



target_include_directories(llf_core PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/contracts
    ${CMAKE_CURRENT_SOURCE_DIR}/cpp_engine
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)

pybind11_add_module(lynxhack_spatial cpp_engine/bindings.cpp)
target_link_libraries(lynxhack_spatial PRIVATE llf_core)

add_executable(address_normalizer_test tests/cpp_engine_address_normalizer_test.cpp)
target_link_libraries(address_normalizer_test PRIVATE llf_core)

add_executable(fuzzy_matcher_test tests/fuzzy_matcher_test.cpp)
target_link_libraries(fuzzy_matcher_test PRIVATE llf_core)

add_executable(spatial_store_test tests/spatial_store_test.cpp)
target_link_libraries(spatial_store_test PRIVATE llf_core)

add_executable(kd_tree_test tests/kd_tree_test.cpp)
target_link_libraries(kd_tree_test PRIVATE llf_core)
