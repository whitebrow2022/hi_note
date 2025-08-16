cmake_minimum_required(VERSION 3.27)

project(zpp_tutorial)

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

# 7zip
file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../7zip" SEVEN_ZIP_DIR)
set(SEVEN_ZIP_INCLUDE_DIR "${SEVEN_ZIP_DIR}/7zip")
message(STATUS "[${PROJECT_NAME}] SEVEN_ZIP_INCLUDE_DIR Dir: ${SEVEN_ZIP_INCLUDE_DIR}")
# 7zip helper
set(SEVEN_ZIP_HELPER_DIR "${SEVEN_ZIP_DIR}/helper")
message(STATUS "[${PROJECT_NAME}] SEVEN_ZIP_HELPER_DIR Dir: ${SEVEN_ZIP_HELPER_DIR}")
add_subdirectory(${SEVEN_ZIP_HELPER_DIR} 7zip-helper)
set_target_properties(7z_console PROPERTIES FOLDER "third_party/7z")
set_target_properties(Format7zF PROPERTIES FOLDER "third_party/7z")

# zpp
file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../7zip-cpp" ZPP_DIR)
message(STATUS "[${PROJECT_NAME}] ZPP_DIR Dir: ${ZPP_DIR}")
set(ZPP_INCLUDE_DIR "${ZPP_DIR}/Include")
message(STATUS "[${PROJECT_NAME}] ZPP_INCLUDE_DIR Dir: ${ZPP_INCLUDE_DIR}")

add_subdirectory("${SPDLOG_WRAPPER_DIR}" spdlog_wrapper)

add_subdirectory(${ZPP_DIR} 7zip-cpp)
target_include_directories(7zpp PRIVATE "${SEVEN_ZIP_INCLUDE_DIR}/CPP")
target_include_directories(7zpp PRIVATE "${SEVEN_ZIP_INCLUDE_DIR}/C")
set_target_properties(7zpp PROPERTIES FOLDER "third_party/7z")
if(MSVC)
    target_compile_options(7zpp PRIVATE /wd4100 /wd4245 /wd4267)
endif()
add_dependencies(7zpp Format7zF)

add_subdirectory(zpp_wrapper "zpp_wrapper")
add_subdirectory(hello_zpp "hello_zpp")

