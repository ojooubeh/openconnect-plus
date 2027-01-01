# Generate build timestamp source once per build tree.
# Using an OUTPUT-based custom command prevents CPack's preinstall step from
# rewriting timestamp.cpp on every invocation and causing needless rebuilds.

set(BUILD_TIMESTAMP_SOURCE "${CMAKE_CURRENT_BINARY_DIR}/src/timestamp.cpp")

add_custom_command(
    OUTPUT "${BUILD_TIMESTAMP_SOURCE}"
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}/src"
    COMMAND "${CMAKE_COMMAND}"
        "-DINPUT_DIR=${CMAKE_CURRENT_SOURCE_DIR}/src"
        "-DOUTPUT_DIR=${CMAKE_CURRENT_BINARY_DIR}/src"
        "-DBUILD_TYPE=${CMAKE_BUILD_TYPE}"
        -P "${CMAKE_SOURCE_DIR}/CMake/Includes/build_timestamp_generate.cmake"
    DEPENDS "${CMAKE_SOURCE_DIR}/CMake/Includes/build_timestamp_generate.cmake"
    COMMENT "Generating build timestamp..."
    VERBATIM
)

add_custom_target(build_timestamp DEPENDS "${BUILD_TIMESTAMP_SOURCE}")

set_source_files_properties(
    "${BUILD_TIMESTAMP_SOURCE}" PROPERTIES
    GENERATED TRUE
)

add_dependencies(${PROJECT_NAME} build_timestamp)
