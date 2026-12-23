set(command "${CMAKE_COMMAND}" --build "${build_dir}" --target "${target}")
if(NOT "${config}" STREQUAL "")
    list(APPEND command --config "${config}")
endif()

execute_process(
    COMMAND ${command}
    RESULT_VARIABLE result
    OUTPUT_VARIABLE output
    ERROR_VARIABLE error
)

if("${result}" STREQUAL "0")
    message(FATAL_ERROR "${target} unexpectedly compiled successfully")
endif()

string(FIND "${output}\n${error}" "${expected}" diagnostic_position)
if(diagnostic_position EQUAL -1)
    message(FATAL_ERROR
        "${target} failed for an unexpected reason:\n${output}\n${error}")
endif()

message(STATUS "${target} failed with the expected diagnostic")
