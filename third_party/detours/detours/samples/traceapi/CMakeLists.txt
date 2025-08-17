cmake_minimum_required(VERSION 3.27)

project(traceapi)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_SUPPRESS_REGENERATION ON)

set(CMAKE_CONFIGURATION_TYPES Debug Release)

# Separate multiple Projects and put them into folders which are on top-level.
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# How do I make CMake output into a 'bin' dir?
#   The correct variable to set is CMAKE_RUNTIME_OUTPUT_DIRECTORY.
#   We use the following in our root CMakeLists.txt:
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

#add_definitions(-DIMGUI_ENABLE_OSX_DEFAULT_CLIPBOARD_FUNCTIONS)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../src)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../syelog)

file(GLOB TRACEAPI_SRC
  ${CMAKE_CURRENT_SOURCE_DIR}/testapi.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/traceapi.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/../syelog/syelog.h
  )

if(WIN32)
  add_executable(${PROJECT_NAME} ${TRACEAPI_SRC})
  target_link_libraries(${PROJECT_NAME} detours)
  target_link_libraries(${PROJECT_NAME} kernel32 gdi32 user32 shell32 advapi32 ole32 ws2_32)
endif()

