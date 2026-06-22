cmake_minimum_required(VERSION 3.10.0)
project(STLlike 
    VERSION 0.1.0 
    DESCRIPTION "First complete implementation of STLlike"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 11)

# Choose Implementation
set(Implementation "SequentialMap" CACHE STRING "3 choices: SequentialMap, LinkedMap and AVLTreeMap")
set_property(CACHE Implementation PROPERTY STRINGS "SequentialMap" "LinkedMap" "AVLTreeMap")
option(TIMING OFF) # OFF or ON

add_library(${PROJECT_NAME} INTERFACE)
target_sources(${PROJECT_NAME} PUBLIC FILE_SET HEADERS)
target_include_directories(${PROJECT_NAME} INTERFACE "./LibraryFile/")

target_compile_definitions(${PROJECT_NAME} INTERFACE "Implementation=${Implementation}" "TIMING=$<BOOL:${TIMING}>")
 
if (${TIMING} STREQUAL "ON")
    file(MAKE_DIRECTORY "${CMAKE_SOURCE_DIR}/Log/")
    set(LogDir "./Log/")
    target_compile_definitions(${PROJECT_NAME} INTERFACE "LogDir=${LogDir}")
endif()