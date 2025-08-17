cmake_minimum_required(VERSION 3.27)

project(detours_wrapper)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(EXISTS "${DETOURS_INCLUDE_DIR}/detours.h")
    message(STATUS "[${PROJECT_NAME}] DETOURS_INCLUDE_DIR Dir: ${DETOURS_INCLUDE_DIR}")
else()
    message(FATAL_ERROR "[${PROJECT_NAME}] DETOURS_INCLUDE_DIR Dir: ${DETOURS_INCLUDE_DIR}")
endif()

set(WRAPPER_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories(${WRAPPER_INCLUDE_DIR})
file(GLOB_RECURSE PUBLIC_HEADERS
    ${WRAPPER_INCLUDE_DIR}/*.h
    )
source_group(TREE ${WRAPPER_INCLUDE_DIR} PREFIX "Public API" FILES ${PUBLIC_HEADERS})

set(WRAPPER_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
file(GLOB_RECURSE WRAPPER_SOURCES
    ${WRAPPER_SRC_DIR}/*.h
    ${WRAPPER_SRC_DIR}/*.cc
    ${WRAPPER_SRC_DIR}/*.c
    )
source_group(TREE ${WRAPPER_SRC_DIR} PREFIX "src" FILES ${WRAPPER_SOURCES})

if(USE_STATIC_LIBS)
    add_library(${PROJECT_NAME} STATIC ${WRAPPER_SOURCES} ${PUBLIC_HEADERS})

    target_link_libraries(${PROJECT_NAME} PUBLIC detours)
else()
    add_library(${PROJECT_NAME} SHARED ${WRAPPER_SOURCES} ${PUBLIC_HEADERS})
    target_compile_definitions(${PROJECT_NAME} PUBLIC DETOURS_WRAPPER_COMPONENT_BUILD)
    target_compile_definitions(${PROJECT_NAME} PRIVATE DETOURS_WRAPPER_IMPLEMENTATION)
    
    target_link_libraries(${PROJECT_NAME} PRIVATE detours)
endif()
target_link_libraries(${PROJECT_NAME} PRIVATE spdlog_wrapper)
if(WIN32)
    # To disable deprecation, use _CRT_SECURE_NO_WARNING
    target_compile_definitions(${PROJECT_NAME} PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

if(WIN32)
    # set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

target_include_directories(${PROJECT_NAME} PRIVATE ${DETOURS_INCLUDE_DIR})
target_include_directories(${PROJECT_NAME} PUBLIC ${WRAPPER_INCLUDE_DIR})

if(WIN32)
    # target_link_libraries(${PROJECT_NAME} PUBLIC Ws2_32.lib Crypt32.lib)
endif()