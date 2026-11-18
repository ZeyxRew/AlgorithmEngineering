cmake_minimum_required(VERSION 3.9 FATAL_ERROR)
project(fizzBuzz LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(catch)
add_subdirectory(fizzbuzz)

add_executable(fizzBuzz_tests catch_main.cpp catch_tests_fizzbuzz.cpp)
target_link_libraries(fizzBuzz_tests PRIVATE catch fizzbuzz)
