cmake_minimum_required(VERSION 3.27)

project(TestFindProcDLL)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Separate multiple Projects and put them into folders which are on top-level.
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# How do I make CMake output into a 'bin' dir?
#   The correct variable to set is CMAKE_RUNTIME_OUTPUT_DIRECTORY.
#   We use the following in our root CMakeLists.txt:
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

if(WIN32)
    # Target Windows 7
    add_definitions(-D_WIN32_WINNT=0x601)

    # unicode
    add_definitions(-DUNICODE -D_UNICODE)

    # use mfc dll
    # add_definitions(-D_AFXDLL)
  
    # add compiler options
    add_compile_options(/Zi /utf-8)
    add_compile_options(/wd4996)
  
    # add linker options
    add_link_options(/DEBUG)
endif()

if(WIN32)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
    # add compiler options
    add_compile_options(/W4 /WX)
endif()

set(NSIS_PLUGIN_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../find_proc/core)
include_directories(${NSIS_PLUGIN_SRC_DIR})
file(GLOB_RECURSE NSIS_PLUGIN_SOURCES
    ${NSIS_PLUGIN_SRC_DIR}/*.h
    ${NSIS_PLUGIN_SRC_DIR}/*.cc
    )
source_group(TREE ${NSIS_PLUGIN_SRC_DIR} PREFIX "core" FILES ${NSIS_PLUGIN_SOURCES})

set(NSIS_PLUGIN_TEST_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR})
file(GLOB_RECURSE NSIS_PLUGIN_TEST_SOURCES
    ${NSIS_PLUGIN_TEST_SRC_DIR}/*.h
    ${NSIS_PLUGIN_TEST_SRC_DIR}/*.cc
    )
source_group(TREE ${NSIS_PLUGIN_TEST_SRC_DIR} PREFIX "test" FILES ${NSIS_PLUGIN_TEST_SOURCES})

add_executable(${PROJECT_NAME} ${NSIS_PLUGIN_TEST_SOURCES} ${NSIS_PLUGIN_SOURCES})
add_dependencies(${PROJECT_NAME} FindProcDLL)

set_target_properties(${PROJECT_NAME} PROPERTIES FOLDER "tests")
