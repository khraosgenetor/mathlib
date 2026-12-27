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

# Each target is intentionally ill-formed and excluded from ordinary builds.
# CTest passes only when compilation fails with the expected diagnostic.
function(add_core_negative_test name macro expected)
    set(target core_negative_${name})
    add_executable(${target} EXCLUDE_FROM_ALL tests/core_negative.cpp)
    target_link_libraries(${target} PRIVATE mathlib)
    target_compile_definitions(${target} PRIVATE ${macro})

    add_test(NAME ${target}
        COMMAND "${CMAKE_COMMAND}"
        "-Dbuild_dir=${CMAKE_BINARY_DIR}"
        "-Dtarget=${target}"
        "-Dconfig=$<CONFIG>"
        "-Dexpected=${expected}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_compile_failure.cmake"
    )
    set_tests_properties(${target} PROPERTIES RUN_SERIAL TRUE)
endfunction()

add_core_negative_test(unsupported_range TEST_UNSUPPORTED_RANGE
    "No signed integer type can represent all input types")

add_core_negative_test(bool TEST_BOOL
    "Expected numeric types excluding bool")

add_core_negative_test(non_numeric TEST_NON_NUMERIC
    "Expected numeric types excluding bool")

add_core_negative_test(variadic_unsupported_range TEST_VARIADIC_UNSUPPORTED_RANGE
    "No signed integer type can represent all input types")

add_core_negative_test(variadic_bool TEST_VARIADIC_BOOL
    "Expected numeric types excluding bool")

add_core_negative_test(variadic_non_numeric TEST_VARIADIC_NON_NUMERIC
    "Expected numeric types excluding bool")

add_core_negative_test(single_bool TEST_SINGLE_BOOL
    "Expected numeric types excluding bool")

add_core_negative_test(single_non_numeric TEST_SINGLE_NON_NUMERIC
    "Expected numeric types excluding bool")

add_executable(algebra_test tests/algebra.cpp)

target_link_libraries(algebra_test PRIVATE mathlib)

target_compile_options(algebra_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME algebra_test COMMAND algebra_test)

add_test(
    NAME algebra_stress_fp_test
    COMMAND algebra_test --stress-fp
)
