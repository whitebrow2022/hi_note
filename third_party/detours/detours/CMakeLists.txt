cmake_minimum_required(VERSION 3.27)

project(detours_product)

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

add_compile_definitions(DETOURS_VERSION=0x4c0c1)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/src)

# use mt runtime
if(WIN32)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

if(WIN32)
  # Target Windows 7
  add_definitions(-D_WIN32_WINNT=0x601)
  
  # unicode
  add_definitions(-DUNICODE -D_UNICODE)
  
  # add compiler options
  add_compile_options(/Zi /utf-8)
  add_compile_options(/wd4005)
  
  # add linker options
  add_link_options(/DEBUG)
endif()

add_subdirectory(src)
add_subdirectory(samples/traceapi)
