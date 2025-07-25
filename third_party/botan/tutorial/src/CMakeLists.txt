cmake_minimum_required(VERSION 3.27)

project(botan_tutorial)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 20)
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

option(USE_MT_LIBS "Use mt or mtd runtime." OFF)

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
    if(USE_MT_LIBS)
        message(STATUS "[${PROJECT_NAME}] use mt or mtd lib")
        set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    else()
        message(STATUS "[${PROJECT_NAME}] use md or mdd")
    endif()
endif()

file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../.." BOTAN_DIR)

# botan prebuit
if (NOT EXISTS "${BOTAN_DIR}/prebuilt")
    message(FATAL_ERROR "[${PROJECT_NAME}] Botan Dir: ${BOTAN_DIR}")
endif()

if(WIN32)
    if(USE_MT_LIBS)
        set(BOTAN_CMAKE_DIR "${BOTAN_DIR}/prebuilt/win_static_x64_mt/lib/cmake/Botan-3.4.0")
    else()
        set(BOTAN_CMAKE_DIR "${BOTAN_DIR}/prebuilt/win_static_x64_md/lib/cmake/Botan-3.4.0")
    endif()
endif()
if(APPLE)
    set(BOTAN_CMAKE_DIR "${BOTAN_DIR}/prebuilt/mac_static_x64_release/lib/cmake/Botan-3.4.0")
endif()
if(NOT EXISTS "${BOTAN_CMAKE_DIR}/botan-config.cmake")
    message(FATAL_ERROR "[${PROJECT_NAME}] ${BOTAN_CMAKE_DIR}/botan-config.cmake not exist")
endif()
# botan include lib
find_package(botan HINTS ${BOTAN_CMAKE_DIR} REQUIRED)
get_target_property(LIB_BOTAN_RELEASE Botan::Botan-static LOCATION)
get_target_property(LIB_BOTAN_RELEASE_INCLUDES Botan::Botan-static INTERFACE_INCLUDE_DIRECTORIES)
if(WIN32)
    if(USE_MT_LIBS)
        string(REPLACE win_static_x64_mt win_static_x64_mtd LIB_BOTAN_DEBUG ${LIB_BOTAN_RELEASE})
        string(REPLACE win_static_x64_mt win_static_x64_mtd LIB_BOTAN_DEBUG_INCLUDES ${LIB_BOTAN_RELEASE_INCLUDES})
    else()
        string(REPLACE win_static_x64_md win_static_x64_mdd LIB_BOTAN_DEBUG ${LIB_BOTAN_RELEASE})
        string(REPLACE win_static_x64_md win_static_x64_mdd LIB_BOTAN_DEBUG_INCLUDES ${LIB_BOTAN_RELEASE_INCLUDES})
    endif()
endif()
message(STATUS "[${PROJECT_NAME}] LIB_BOTAN_RELEASE_INCLUDES: ${LIB_BOTAN_RELEASE_INCLUDES}")
message(STATUS "[${PROJECT_NAME}] LIB_BOTAN_DEBUG_INCLUDES: ${LIB_BOTAN_DEBUG_INCLUDES}")
message(STATUS "[${PROJECT_NAME}] LIB_BOTAN_RELEASE: ${LIB_BOTAN_RELEASE}")
message(STATUS "[${PROJECT_NAME}] LIB_BOTAN_DEBUG: ${LIB_BOTAN_DEBUG}")
set(LIB_BOTAN_LIBRARIES
    "$<$<NOT:$<CONFIG:DEBUG>>:${LIB_BOTAN_RELEASE}>"
    "$<$<CONFIG:DEBUG>:${LIB_BOTAN_DEBUG}>"
    )
set(LIB_BOTAN_INCLUDES
    "$<$<NOT:$<CONFIG:DEBUG>>:${LIB_BOTAN_RELEASE_INCLUDES}>"
    "$<$<CONFIG:DEBUG>:${LIB_BOTAN_DEBUG_INCLUDES}>"
    )

file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/botan_wrapper" BOTAN_WRAPPER_DIR)
set(BOTAN_WRAPPER_INCLUDES "${BOTAN_WRAPPER_DIR}/include")
include_directories(${BOTAN_WRAPPER_INCLUDES})

add_subdirectory(botan_wrapper)
add_subdirectory(hello_botan)
