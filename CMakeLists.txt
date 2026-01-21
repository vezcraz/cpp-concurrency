cmake_minimum_required(VERSION 3.10)
project(CppConcurrency)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compiler flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -pthread")

# Chapter 2 examples
add_executable(main chapter02-managing-threads/main.cpp)
add_executable(join chapter02-managing-threads/join.cpp)
add_executable(detach chapter02-managing-threads/detach.cpp)
add_executable(function_call_operator chapter02-managing-threads/function_call_operator.cpp)
add_executable(no_thread_guard chapter02-managing-threads/no_thread_guard.cpp)
add_executable(thread_guard chapter02-managing-threads/thread_guard.cpp)

# Passing arguments examples
add_executable(passing_args_basic chapter02-managing-threads/passing_args_basic.cpp)
add_executable(passing_args_dangling chapter02-managing-threads/passing_args_dangling.cpp)
add_executable(passing_args_fixed chapter02-managing-threads/passing_args_fixed.cpp)
add_executable(passing_args_reference chapter02-managing-threads/passing_args_reference.cpp)
