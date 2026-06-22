cmake_minimum_required(VERSION 4.3.2) # Need backward-compatibility check
project(DSAMajorAssignment 
    VERSION 0.1.0 
    DESCRIPTION "STLlike demonstration"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 11)

# Build path
set(PROJECT_BUILD_PATH "${CMAKE_SOURCE_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BUILD_PATH}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BUILD_PATH}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BUILD_PATH}")

add_executable(${PROJECT_NAME} "demo_app.cpp")

# Include
add_subdirectory(STLlike)
target_link_libraries(${PROJECT_NAME} PRIVATE STLlike)

# Flags
if(
  (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC") OR
  (CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
)
  target_compile_options(${PROJECT_NAME} PRIVATE /W2)
elseif(
  (CMAKE_CXX_COMPILER_ID STREQUAL "GNU") OR
  (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
)
  target_compile_options(${PROJECT_NAME} PRIVATE -Wall)
endif()