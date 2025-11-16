######################################################################

# Use following 2 commands to finish test

# [1]: `cmake -B build`

# [2]: `cmake --build build --target run`

######################################################################


# Need CMake version >= 3.22
cmake_minimum_required(VERSION 3.22)

# Prevent in-source builds (force out-of-source build in ./build/)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
  message(FATAL_ERROR "In-source builds are not allowed. Please use 'cmake -B build'.")
endif()

# Project name (use current directory name)
get_filename_component(USER_CURRENT_WORKING_DIR ${CMAKE_SOURCE_DIR} NAME)
project(${USER_CURRENT_WORKING_DIR})

# Include header search path
include_directories(${CMAKE_SOURCE_DIR}/../../include)

# Build target for C++98 test
add_executable(
    "${PROJECT_NAME}_cpp98"
    ${CMAKE_SOURCE_DIR}/test_cpp98.cpp
)
set_target_properties(
    "${PROJECT_NAME}_cpp98"
    PROPERTIES
    CXX_STANDARD 98
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

# Build target for C++11 test
add_executable(
    "${PROJECT_NAME}_cpp11"
    ${CMAKE_SOURCE_DIR}/test_cpp11.cpp
)
set_target_properties(
    "${PROJECT_NAME}_cpp11"
    PROPERTIES
    CXX_STANDARD 11
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

# Custom target to run tests and save results
add_custom_target(
    run
    COMMAND $<TARGET_FILE:${PROJECT_NAME}_cpp98> > ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_results.txt 2>&1
    COMMAND $<TARGET_FILE:${PROJECT_NAME}_cpp11> >> ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_results.txt 2>&1
    DEPENDS "${PROJECT_NAME}_cpp98" "${PROJECT_NAME}_cpp11"
    COMMENT "Running tests and saving results to < build/${PROJECT_NAME}_results.txt > ..."
)

# if use MSVC, use /utf-8, use standard __cplusplus
if(MSVC)
  target_compile_options(
    "${PROJECT_NAME}_cpp98" PRIVATE
    /utf-8
    /Zc:__cplusplus
    /Zc:preprocessor
    /sdl
    /permissive-
  )
  target_compile_options(
    "${PROJECT_NAME}_cpp11" PRIVATE
    /utf-8
    /Zc:__cplusplus
    /Zc:preprocessor
    /sdl
    /permissive-
  )
endif()

