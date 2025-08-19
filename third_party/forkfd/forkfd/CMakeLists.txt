cmake_minimum_required(VERSION 3.27)

project(forkfd)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})

set(FORKFD_DIR "${CMAKE_CURRENT_SOURCE_DIR}")

set(FORKFD_C_SRC_DIR "${FORKFD_DIR}")

set(FORKFD_SRC 
    ${FORKFD_C_SRC_DIR}/forkfd.c
    ${FORKFD_C_SRC_DIR}/forkfd.h
    )

if(APPLE)
    # list(APPEND FORKFD_SRC "${FORKFD_C_SRC_DIR}/forkfd_freebsd.c")
endif()

source_group(TREE ${FORKFD_DIR} PREFIX "forkfd" FILES ${FORKFD_SRC})

add_library(${PROJECT_NAME} STATIC ${FORKFD_SRC})
