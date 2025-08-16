cmake_minimum_required(VERSION 3.27)

project(hello_protobuf)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(HELLO_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
file(GLOB_RECURSE HELLO_SOURCES
    ${HELLO_SRC_DIR}/*.h
    ${HELLO_SRC_DIR}/*.cc
    )
if(WIN32)
    list(FILTER HELLO_SOURCES EXCLUDE REGEX ".*_mac.h")
    list(FILTER HELLO_SOURCES EXCLUDE REGEX ".*_mac.cc")
endif()
if(APPLE)
    # Removes items from the list that match the mode's pattern.
    # Removes the content of 'src/platform' folder.
    list(FILTER HELLO_SOURCES EXCLUDE REGEX ".*_win.h")
    list(FILTER HELLO_SOURCES EXCLUDE REGEX ".*_win.cc")
    file(GLOB_RECURSE HELLO_APP_MAC_SRCS ${HELLO_SRC_DIR}/*.mm)
    list(APPEND HELLO_SOURCES ${HELLO_APP_MAC_SRCS})
endif()
source_group(TREE ${HELLO_SRC_DIR} PREFIX "src" FILES ${HELLO_SOURCES})

add_executable(${PROJECT_NAME} ${HELLO_SOURCES})

if(WIN32)
    # set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

target_link_libraries(${PROJECT_NAME} PRIVATE protobuf_wrapper)
target_link_libraries(${PROJECT_NAME} PRIVATE spdlog_wrapper)

if(NOT USE_STATIC_LIBS)
endif()

if(WIN32)
    # Set this property in the same directory as a project() command call (e.g. in the top-level CMakeLists.txt file) to specify the default startup project for the corresponding solution file.
    set_property(DIRECTORY ${CMAKE_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
endif()
