cmake_minimum_required(VERSION 3.27)

project(x_plat_lib_name_proto)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Ensure that CMAKE_BUILD_TYPE has a value specified for single configuration generators.
if(NOT DEFINED CMAKE_BUILD_TYPE AND NOT DEFINED CMAKE_CONFIGURATION_TYPES)
    message(STATUS "${PROJECT_NAME} not defined CMAKE_BUILD_TYPE or CMAKE_CONFIGURATION_TYPES")
    set(CMAKE_CONFIGURATION_TYPES Debug Release)
    set(CMAKE_BUILD_TYPE Release CACHE STRING
        "Choose the type of build, options are: None Debug Release RelWithDebInfo MinSizeRel Coverage.")
endif()

set(CMAKE_AUTOUIC OFF)
set(CMAKE_AUTOMOC OFF)
set(CMAKE_AUTORCC OFF)

#
set(ABSL_INCLUDE_DIR "${PROTOBUF_WRAPPER_DIR}/third_party/abseil-cpp")
# proto files
set(X_PLAT_LIB_NAME_PROTO_PROTO_DIR ${CMAKE_CURRENT_SOURCE_DIR}/proto)
file(GLOB_RECURSE X_PLAT_LIB_NAME_PROTO_PROTOS
    ${X_PLAT_LIB_NAME_PROTO_PROTO_DIR}/*.proto
    )
source_group(TREE ${X_PLAT_LIB_NAME_PROTO_PROTO_DIR} PREFIX "proto" FILES ${X_PLAT_LIB_NAME_PROTO_PROTOS})
# 
set(PROTO_GEN_DIR ${CMAKE_CURRENT_BINARY_DIR}/protobuf_generated)
set(PROTOC_PATH protoc)
foreach(PROTO_FILE ${X_PLAT_LIB_NAME_PROTO_PROTOS})
    get_filename_component(PROTO_NAME ${PROTO_FILE} NAME_WE)
    set(GENERATED_SRC ${PROTO_GEN_DIR}/${PROTO_NAME}.pb.cc)
    set(GENERATED_HEADER ${PROTO_GEN_DIR}/${PROTO_NAME}.pb.h)

    add_custom_command(
        OUTPUT ${GENERATED_SRC} ${GENERATED_HEADER}
        COMMAND ${PROTOC_PATH}
        ARGS --cpp_out=${PROTO_GEN_DIR} --proto_path=${X_PLAT_LIB_NAME_PROTO_PROTO_DIR} ${PROTO_FILE}
        DEPENDS ${PROTO_FILE}
        COMMENT "Generating ${PROTO_NAME}.pb.cc and ${PROTO_NAME}.pb.h"
    )

    list(APPEND PROTO_GENERATED_SRCS ${GENERATED_SRC})
    list(APPEND PROTO_GENERATED_HDRS ${GENERATED_HEADER})
endforeach()

include_directories(${PROTO_GEN_DIR})
# add_custom_target(proto_cpp DEPENDS ${PROTO_SRC})
# proto
include_directories(${PROTOBUF_WRAPPER_DIR}/src)

if(WIN32)
  add_compile_options(/wd4100 /wd4127 /wd4267 /wd4458)
endif()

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

set(X_PLAT_LIB_NAME_PROTO_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
file(GLOB_RECURSE PUBLIC_HEADERS
    ${X_PLAT_LIB_NAME_PROTO_INCLUDE_DIR}/*.h
    )
source_group(TREE ${X_PLAT_LIB_NAME_PROTO_INCLUDE_DIR} PREFIX "Public API" FILES ${PUBLIC_HEADERS})

set(X_PLAT_LIB_NAME_PROTO_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
file(GLOB_RECURSE X_PLAT_LIB_NAME_PROTO_SOURCES
    ${X_PLAT_LIB_NAME_PROTO_SRC_DIR}/*.h
    ${X_PLAT_LIB_NAME_PROTO_SRC_DIR}/*.cc
    )
source_group(TREE ${X_PLAT_LIB_NAME_PROTO_SRC_DIR} PREFIX "src" FILES ${X_PLAT_LIB_NAME_PROTO_SOURCES})

message(STATUS "[${PROJECT_NAME}] PROTO_SRC: ${PROTO_SRC}")
add_library(${PROJECT_NAME} STATIC ${X_PLAT_LIB_NAME_PROTO_SOURCES} ${PUBLIC_HEADERS} ${X_PLAT_LIB_NAME_PROTO_PROTOS} ${PROTO_GENERATED_SRCS} ${PROTO_GENERATED_HDRS})
target_include_directories(${PROJECT_NAME} PUBLIC "${X_PLAT_LIB_NAME_PROTO_INCLUDE_DIR}")
target_include_directories(${PROJECT_NAME} PUBLIC ${ABSL_INCLUDE_DIR})

add_dependencies(${PROJECT_NAME} x_plat_lib_name_base)
add_dependencies(${PROJECT_NAME} protoc)

target_link_libraries(${PROJECT_NAME} PRIVATE x_plat_lib_name_base)
target_link_libraries(${PROJECT_NAME} PRIVATE libprotobuf)

set_target_properties(${PROJECT_NAME} PROPERTIES FOLDER "base/proto")
