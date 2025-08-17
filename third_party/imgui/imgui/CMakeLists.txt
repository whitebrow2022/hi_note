cmake_minimum_required(VERSION 3.27)

set(project_name imgui)

project(${project_name})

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

option(BUILD_IMGUI_DEMO "Build ${project_name} demo." OFF)

add_definitions(-DIMGUI_ENABLE_OSX_DEFAULT_CLIPBOARD_FUNCTIONS)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})

file(GLOB imgui_root_src
  ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/*.c
  ${CMAKE_CURRENT_SOURCE_DIR}/*.h
  )

file(GLOB imgui_misc_cpp_src
  ${CMAKE_CURRENT_SOURCE_DIR}/misc/cpp/*.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/misc/cpp/*.c
  ${CMAKE_CURRENT_SOURCE_DIR}/misc/cpp/*.h
  )

set(imgui_static_lib "${project_name}_lib")
add_library(${imgui_static_lib} STATIC ${imgui_root_src} ${imgui_misc_cpp_src})

if(BUILD_IMGUI_DEMO)
  include_directories(${CMAKE_CURRENT_SOURCE_DIR}/backends)
  set(imgui_app_name "${project_name}_app")
  if(WIN32)
    # d3d11 imgui app
    set(imgui_app_src
      ${CMAKE_CURRENT_SOURCE_DIR}/examples/example_win32_directx11/main.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/backends/imgui_impl_win32.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/backends/imgui_impl_win32.h
      ${CMAKE_CURRENT_SOURCE_DIR}/backends/imgui_impl_dx11.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/backends/imgui_impl_dx11.h
      )
    add_executable(${imgui_app_name} ${imgui_app_src})
    target_link_libraries(${imgui_app_name} ${imgui_static_lib})
    target_link_libraries(${imgui_app_name} d3d11)
    set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${imgui_app_name})

    # d3d9
    set(imgui_d3d9_app_name "${project_name}_d3d9_app")
    set(imgui_app_d3d9_src
      ${CMAKE_CURRENT_SOURCE_DIR}/examples/example_win32_directx9/main.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/backends/imgui_impl_win32.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/backends/imgui_impl_win32.h
      ${CMAKE_CURRENT_SOURCE_DIR}/backends/imgui_impl_dx9.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/backends/imgui_impl_dx9.h
      )
    add_executable(${imgui_d3d9_app_name} ${imgui_app_d3d9_src})
    target_link_libraries(${imgui_d3d9_app_name} ${imgui_static_lib})
    target_link_libraries(${imgui_d3d9_app_name} d3d9)
  endif()
endif()
