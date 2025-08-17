cmake_minimum_required(VERSION 3.27)

project(detours)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_SUPPRESS_REGENERATION ON)

# Separate multiple Projects and put them into folders which are on top-level.
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# How do I make CMake output into a 'bin' dir?
#   The correct variable to set is CMAKE_RUNTIME_OUTPUT_DIRECTORY.
#   We use the following in our root CMakeLists.txt:
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(LIB_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../detours/src)

include_directories(${LIB_SRC_DIR})
file(GLOB_RECURSE LIB_SOURCES
    ${LIB_SRC_DIR}/*.h
    ${LIB_SRC_DIR}/*.cpp
    ${LIB_SRC_DIR}/*.c
    )
list(FILTER LIB_SOURCES EXCLUDE REGEX ".*uimports(.)*")
source_group(TREE ${LIB_SRC_DIR} PREFIX "detours" FILES ${LIB_SOURCES})


add_library(${PROJECT_NAME} STATIC ${LIB_SOURCES})
