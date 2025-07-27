cmake_minimum_required(VERSION 3.27)

project(zip7_wrapper)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_definitions(-DZ7_EXTERNAL_CODECS)

set(ZIP7_WRAPPER_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories(${ZIP7_WRAPPER_INCLUDE_DIR})
file(GLOB_RECURSE PUBLIC_HEADERS
    ${ZIP7_WRAPPER_INCLUDE_DIR}/*.h
    )
source_group(TREE ${ZIP7_WRAPPER_INCLUDE_DIR} PREFIX "Public API" FILES ${PUBLIC_HEADERS})

set(ZIP7_WRAPPER_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
include_directories(${ZIP7_WRAPPER_SRC_DIR})
file(GLOB_RECURSE ZIP7_WRAPPER_SOURCES
    ${ZIP7_WRAPPER_SRC_DIR}/*.h
    ${ZIP7_WRAPPER_SRC_DIR}/*.cc
    ${ZIP7_WRAPPER_SRC_DIR}/*.c
    )
if(APPLE)
    list(REMOVE_ITEM ZIP7_WRAPPER_SOURCES ${ZIP7_WRAPPER_SRC_DIR}/7z_detail/cpp/windows/registry.cc)
    list(REMOVE_ITEM ZIP7_WRAPPER_SOURCES ${ZIP7_WRAPPER_SRC_DIR}/7z_detail/cpp/windows/memory_lock.cc)
endif()
source_group(TREE ${ZIP7_WRAPPER_SRC_DIR} PREFIX "src" FILES ${ZIP7_WRAPPER_SOURCES})

if(WIN32 AND USE_PRE_COMPILE)
    # set(PRE_COMPILE_H "${CMAKE_CURRENT_BINARY_DIR}/PreCompile.h")
    # set(PRE_COMPILE_CPP "${CMAKE_CURRENT_BINARY_DIR}/PreCompile.cpp")
    # set(PRE_COMPILE_SOURCE_DIR_LIST 
    #     "${CMAKE_CURRENT_SOURCE_DIR}"
    #     )
    # set(PRE_COMPILE_CUSTOM_HEADER_LIST "7z_detail/cpp/common/common.h")
    # GeneratePreCompileFiles("${PRE_COMPILE_SOURCE_DIR_LIST}" "${PRE_COMPILE_H}" "${PRE_COMPILE_CPP}" "${PRE_COMPILE_CUSTOM_HEADER_LIST}")
    # list(APPEND ZIP7_WRAPPER_SOURCES ${PRE_COMPILE_CPP})

    set(PRE_COMPILE_H "${ZIP7_WRAPPER_SRC_DIR}/StdAfx.h")
    set(PRE_COMPILE_CPP "${ZIP7_WRAPPER_SRC_DIR}/StdAfx.cpp")
    list(APPEND ZIP7_WRAPPER_SOURCES ${PRE_COMPILE_CPP})
endif()

add_library(${PROJECT_NAME} SHARED ${ZIP7_WRAPPER_SOURCES} ${PUBLIC_HEADERS})
target_compile_definitions(${PROJECT_NAME} PUBLIC ZIP7_WRAPPER_COMPONENT_BUILD)
target_compile_definitions(${PROJECT_NAME} PRIVATE ZIP7_WRAPPER_IMPLEMENTATION)

target_compile_definitions(${PROJECT_NAME} PRIVATE Z7_LARGE_PAGES)

if(WIN32 AND USE_PRE_COMPILE)
    if (EXISTS "${PRE_COMPILE_H}" AND EXISTS "${PRE_COMPILE_CPP}")
        foreach(WRAPPER_SRC_FILE_PATH ${ZIP7_WRAPPER_SOURCES})
            get_filename_component(FILE_EXT_NAME "${WRAPPER_SRC_FILE_PATH}" EXT)
            if(".cc" STREQUAL "${FILE_EXT_NAME}")
                set_source_files_properties("${WRAPPER_SRC_FILE_PATH}" PROPERTIES 
                    COMPILE_FLAGS "/Yu${PRE_COMPILE_H} /FI${PRE_COMPILE_H}"
                    )
            endif()
        endforeach()
        set_source_files_properties("${PRE_COMPILE_CPP}" 
            PROPERTIES COMPILE_FLAGS "/YcStdAfx.h"
            )
    endif()
endif()
