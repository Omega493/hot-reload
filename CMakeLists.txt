cmake_minimum_required(VERSION 3.16)

project("hot_reload_demo")

add_library(calc SHARED "src/logic/calc.h" "src/logic/calc.cpp")

target_compile_definitions(calc PRIVATE CALC_EXPORTS)
add_executable(hot_reload_demo "src/hot_reload_demo.cpp")
