cmake_minimum_required(VERSION 4.2)
project(lab5_cpp)

set(CMAKE_CXX_STANDARD 20)

add_executable(lab5_cpp main.cpp)

find_package(OpenMP REQUIRED)

if(OpenMP_CXX_FOUND)
    target_compile_options(lab5_cpp PRIVATE ${OpenMP_CXX_FLAGS})
    target_link_options(lab5_cpp PRIVATE ${OpenMP_CXX_FLAGS})
    target_link_libraries(lab5_cpp PRIVATE OpenMP::OpenMP_CXX)
endif()