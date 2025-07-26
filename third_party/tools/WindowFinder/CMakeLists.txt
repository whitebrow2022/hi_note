cmake_minimum_required(VERSION 3.27)

project(WindowFinder)

message(STATUS "[${PROJECT_NAME}] begin")

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CONFIGURATION_TYPES Debug Release)

# Separate multiple Projects and put them into folders which are on top-level.
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# How do I make CMake output into a 'bin' dir?
#   The correct variable to set is CMAKE_RUNTIME_OUTPUT_DIRECTORY.
#   We use the following in our root CMakeLists.txt:
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

if(WIN32)
    # Target Windows 7
    add_definitions(-D_WIN32_WINNT=0x601)

    # unicode
    # add_definitions(-DUNICODE -D_UNICODE)
    add_definitions(-D_MBCS)

    # use mfc dll
    # add_definitions(-D_AFXDLL)
  
    # add compiler options
    add_compile_options(/Zi /utf-8)
    add_compile_options(/wd4189 /wd4100 /wd4310)
  
    # add linker options
    add_link_options(/DEBUG)
endif()

if(WIN32)
    # add compiler options
    add_compile_options(/W4 /WX)
endif()

set(WINDOW_FINDER_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
file(GLOB_RECURSE WINDOW_FINDER_SOURCES
    ${WINDOW_FINDER_SRC_DIR}/*.h
    ${WINDOW_FINDER_SRC_DIR}/*.cpp
    )
source_group(TREE ${WINDOW_FINDER_SRC_DIR} PREFIX "src" FILES ${WINDOW_FINDER_SOURCES})

set(WINDOW_FINDER_RES_DIR ${CMAKE_CURRENT_SOURCE_DIR}/res)
file(GLOB_RECURSE WINDOW_FINDER_RESS
    ${WINDOW_FINDER_RES_DIR}/*.bmp
    ${WINDOW_FINDER_RES_DIR}/*.cur
    ${WINDOW_FINDER_RES_DIR}/*.h
    ${WINDOW_FINDER_RES_DIR}/*.rc
    )
source_group(TREE ${WINDOW_FINDER_RES_DIR} PREFIX "res" FILES ${WINDOW_FINDER_RESS})

include_directories(${WINDOW_FINDER_RES_DIR})

add_executable(${PROJECT_NAME} ${WINDOW_FINDER_SOURCES} ${WINDOW_FINDER_RESS})

if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES 
        WIN32_EXECUTABLE TRUE
        )
    set_property(DIRECTORY ${CMAKE_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
endif()

message(STATUS "[${PROJECT_NAME}] end")
