cmake_minimum_required(VERSION 3.27)

project(protobuf_tutorial)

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

# protobuf
file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../protobuf" PROTOBUF_DIR)
message(STATUS "[${PROJECT_NAME}] PROTOBUF_DIR Dir: ${PROTOBUF_DIR}")
set(PROTOBUF_INCLUDE_DIR "${PROTOBUF_DIR}/src")
message(STATUS "[${PROJECT_NAME}] PROTOBUF_INCLUDE_DIR Dir: ${PROTOBUF_INCLUDE_DIR}")

add_subdirectory("${SPDLOG_WRAPPER_DIR}" spdlog_wrapper)

# protobuf
set(protobuf_INSTALL OFF)
set(protobuf_BUILD_TESTS OFF)
set(protobuf_WITH_ZLIB OFF)
set(ABSL_PROPAGATE_CXX_STD ON)
set(ABSL_ENABLE_INSTALL OFF)
if(USE_STATIC_LIBS)
    set(protobuf_BUILD_SHARED_LIBS OFF)
    set(protobuf_MSVC_STATIC_RUNTIME ON)
else()
    set(protobuf_MSVC_STATIC_RUNTIME OFF)
endif()
if(WIN32)
    add_compile_options(/wd4200 /wd4127 /wd4210 /wd4201 /wd4141 /wd4310 /wd4245 /wd4132 /wd4057 /wd4047 /wd4456)
    add_compile_options(/wd4100 /wd5287 /wd4324 /wd4125 /wd4459 /wd4701 /wd4702 /wd4457 /wd4189 /wd4389 /wd4334)
    add_compile_options(/wd4018 /wd4458 /wd4416 /wd4116 /wd4267 /wd4244 /wd4344 /wd4646 /wd4715 /wd4068 /wd4805)
endif()
add_subdirectory(${PROTOBUF_DIR} protobuf)
set_target_properties(libprotobuf PROPERTIES FOLDER "third_party/protobuf")
set_target_properties(libprotobuf-lite PROPERTIES FOLDER "third_party/protobuf")
set_target_properties(libprotoc PROPERTIES FOLDER "third_party/protobuf")
set_target_properties(protoc PROPERTIES FOLDER "third_party/protobuf")
set_target_properties(utf8_range PROPERTIES FOLDER "third_party/protobuf")
set_target_properties(utf8_validity PROPERTIES FOLDER "third_party/protobuf")

if(WIN32)
    # add compiler options
    add_compile_options(/W4 /WX)
endif()

add_subdirectory(protobuf_wrapper "protobuf_wrapper")
add_subdirectory(hello_protobuf "hello_protobuf")

