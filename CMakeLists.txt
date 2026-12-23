cmake_minimum_required(VERSION 3.16)

project(mathlib LANGUAGES CXX)

add_library(mathlib INTERFACE)

target_compile_features(mathlib INTERFACE cxx_std_17)

target_include_directories(mathlib INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}
)

enable_testing()

add_executable(arithmetic_test tests/arithmetic.cpp)

target_link_libraries(arithmetic_test PRIVATE mathlib)

target_compile_options(arithmetic_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME arithmetic_test COMMAND arithmetic_test)

add_executable(core_test tests/core.cpp)

target_link_libraries(core_test PRIVATE mathlib)

target_compile_options(core_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME core_test COMMAND core_test)