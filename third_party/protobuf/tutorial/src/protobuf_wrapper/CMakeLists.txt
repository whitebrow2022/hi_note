cmake_minimum_required(VERSION 3.27)

project(protobuf_wrapper)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(EXISTS "${PROTOBUF_INCLUDE_DIR}/google/protobuf/port.h")
    message(STATUS "[${PROJECT_NAME}] PROTOBUF_INCLUDE_DIR Dir: ${PROTOBUF_INCLUDE_DIR}")
else()
    message(FATAL_ERROR "[${PROJECT_NAME}] PROTOBUF_INCLUDE_DIR Dir: ${PROTOBUF_INCLUDE_DIR}")
endif()

#
set(ABSL_INCLUDE_DIR "${PROTOBUF_DIR}/third_party/abseil-cpp")
# proto files
set(PROTO_PROTO_DIR ${CMAKE_CURRENT_SOURCE_DIR}/proto)
file(GLOB_RECURSE PROTO_PROTOS
    ${PROTO_PROTO_DIR}/*.proto
    )
source_group(TREE ${PROTO_PROTO_DIR} PREFIX "proto" FILES ${PROTO_PROTOS})
# 
set(PROTO_GEN_DIR ${CMAKE_CURRENT_BINARY_DIR}/protobuf_generated)
set(PROTOC_PATH protoc)
foreach(PROTO_FILE ${PROTO_PROTOS})
    get_filename_component(PROTO_NAME ${PROTO_FILE} NAME_WE)
    set(GENERATED_SRC ${PROTO_GEN_DIR}/${PROTO_NAME}.pb.cc)
    set(GENERATED_HEADER ${PROTO_GEN_DIR}/${PROTO_NAME}.pb.h)

    add_custom_command(
        OUTPUT ${GENERATED_SRC} ${GENERATED_HEADER}
        COMMAND ${PROTOC_PATH}
        ARGS --cpp_out=${PROTO_GEN_DIR} --proto_path=${PROTO_PROTO_DIR} ${PROTO_FILE}
        DEPENDS ${PROTO_FILE}
        COMMENT "Generating ${PROTO_NAME}.pb.cc and ${PROTO_NAME}.pb.h"
    )

    list(APPEND PROTO_GENERATED_SRCS ${GENERATED_SRC})
    list(APPEND PROTO_GENERATED_HDRS ${GENERATED_HEADER})
endforeach()

include_directories(${PROTO_GEN_DIR})
# proto
include_directories(${PROTOBUF_INCLUDE_DIR})

if(WIN32)
  add_compile_options(/wd4100 /wd4127 /wd4267 /wd4458)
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
    add_library(${PROJECT_NAME} STATIC ${WRAPPER_SOURCES} ${PUBLIC_HEADERS} ${PROTO_GENERATED_SRCS} ${PROTO_GENERATED_HDRS})

    target_link_libraries(${PROJECT_NAME} PUBLIC libprotobuf)
    target_include_directories(${PROJECT_NAME} PUBLIC ${ABSL_INCLUDE_DIR})
else()
    add_library(${PROJECT_NAME} SHARED ${WRAPPER_SOURCES} ${PUBLIC_HEADERS} ${PROTO_GENERATED_SRCS} ${PROTO_GENERATED_HDRS})
    target_compile_definitions(${PROJECT_NAME} PUBLIC PROTOBUF_WRAPPER_COMPONENT_BUILD)
    target_compile_definitions(${PROJECT_NAME} PRIVATE PROTOBUF_WRAPPER_IMPLEMENTATION)
    
    target_link_libraries(${PROJECT_NAME} PRIVATE libprotobuf)
    target_include_directories(${PROJECT_NAME} PUBLIC ${ABSL_INCLUDE_DIR})
endif()
if(WIN32)
    # To disable deprecation, use _CRT_SECURE_NO_WARNING
    target_compile_definitions(${PROJECT_NAME} PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

if(WIN32)
    # set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

target_include_directories(${PROJECT_NAME} PRIVATE ${PROTOBUF_INCLUDE_DIR})
target_include_directories(${PROJECT_NAME} PUBLIC ${WRAPPER_INCLUDE_DIR})
target_link_libraries(${PROJECT_NAME} PRIVATE spdlog_wrapper)

if(WIN32)
    # target_link_libraries(${PROJECT_NAME} PUBLIC Ws2_32.lib Crypt32.lib)
endif()