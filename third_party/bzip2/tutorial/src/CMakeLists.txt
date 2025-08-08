cmake_minimum_required(VERSION 3.27)

project(bzip2_tutorial)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Separate multiple Projects and put them into folders which are on top-level.
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# How do I make CMake output into a 'bin' dir?
# The correct variable to set is CMAKE_RUNTIME_OUTPUT_DIRECTORY.
# We use the following in our root CMakeLists.txt:
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

option(USE_STATIC_LIBS "Use mt or mtd runtime." OFF)

if(WIN32)
    # Target Windows 7
    add_definitions(-D_WIN32_WINNT=0x601)
    
    # unicode
    add_definitions(-DUNICODE -D_UNICODE)
    
    # use mfc dll
    # add_definitions(-D_AFXDLL)
    
    # add compiler options
    add_compile_options(/Zi /utf-8)
    # add_compile_options(/wd4251 /wd4996)
    
    # generate asm
    # add_compile_options(/FA)
    
    # add linker options
    add_link_options(/DEBUG)
endif()
if(APPLE)
    set(CMAKE_XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY "")
endif()

if(WIN32)
    # add compiler options
    add_compile_options(/W4 /WX)
endif()

if(WIN32)
    if(USE_STATIC_LIBS)
        message(STATUS "[${PROJECT_NAME}] use mt or mtd lib")
        set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    else()
        message(STATUS "[${PROJECT_NAME}] use md or mdd")
    endif()
endif()

# spdlog
file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../spdlog/spdlog" SPDLOG_DIR)
message(STATUS "[${PROJECT_NAME}] SPDLOG_DIR Dir: ${SPDLOG_DIR}")
set(SPDLOG_INCLUDE_DIR "${SPDLOG_DIR}/include")
message(STATUS "[${PROJECT_NAME}] SPDLOG_INCLUDE_DIR Dir: ${SPDLOG_INCLUDE_DIR}")
# spdlog wrapper
file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../spdlog/tutorial/src/spdlog_wrapper" SPDLOG_WRAPPER_DIR)
message(STATUS "[${PROJECT_NAME}] SPDLOG_WRAPPER_DIR Dir: ${SPDLOG_WRAPPER_DIR}")

# bzip2
file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../bzip2" BZIP2_DIR)
message(STATUS "[${PROJECT_NAME}] BZIP2_DIR Dir: ${BZIP2_DIR}")
set(BZIP2_INCLUDE_DIR "${BZIP2_DIR}")
message(STATUS "[${PROJECT_NAME}] BZIP2_INCLUDE_DIR Dir: ${BZIP2_INCLUDE_DIR}")
set(BZIP2_SOURCE_DIR "${BZIP2_DIR}")
# BZip2 repository does not support cmake so we have to create the bzip2 library ourselves
set(BZIP2_SRC
    ${BZIP2_SOURCE_DIR}/blocksort.c
    ${BZIP2_SOURCE_DIR}/bzlib.c
    ${BZIP2_SOURCE_DIR}/compress.c
    ${BZIP2_SOURCE_DIR}/crctable.c
    ${BZIP2_SOURCE_DIR}/decompress.c
    ${BZIP2_SOURCE_DIR}/huffman.c
    ${BZIP2_SOURCE_DIR}/randtable.c)
set(BZIP2_HDR
    ${BZIP2_SOURCE_DIR}/bzlib.h
    ${BZIP2_SOURCE_DIR}/bzlib_private.h)
add_library(bzip2 STATIC ${BZIP2_SRC} ${BZIP2_HDR})
if(MSVC)
    target_compile_options(bzip2 PRIVATE /wd4244 /wd4127 /wd4100 /wd4996 /wd4267)
endif()

add_subdirectory("${SPDLOG_WRAPPER_DIR}" spdlog_wrapper)

add_subdirectory(bzip2_wrapper "bzip2_wrapper")
add_subdirectory(hello_bzip2 "hello_bzip2")

