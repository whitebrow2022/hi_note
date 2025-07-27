cmake_minimum_required(VERSION 3.27)

project(zip7_product)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(USE_PRE_COMPILE "Enable pre compile support" OFF)
if(USE_PRE_COMPILE)
    message(STATUS "[${PROJECT_NAME}] Use PreCompile")
    list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_LIST_DIR}/cmake)
    include(PreCompileUtility)
endif()

# Check if CMAKE_CONFIGURATION_TYPES is defined
if(DEFINED CMAKE_CONFIGURATION_TYPES)
    message(STATUS "[${PROJECT_NAME}] CMAKE_CONFIGURATION_TYPES is defined: ${CMAKE_CONFIGURATION_TYPES}")
else()
    message(STATUS "[${PROJECT_NAME}] CMAKE_CONFIGURATION_TYPES is not defined.")
endif()

set(CMAKE_CONFIGURATION_TYPES Debug Release)

# Separate multiple Projects and put them into folders which are on top-level.
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# How do I make CMake output into a 'bin' dir?
#   The correct variable to set is CMAKE_RUNTIME_OUTPUT_DIRECTORY.
#   We use the following in our root CMakeLists.txt:
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

if(USE_MT_LIBS)
    # use static link
    if(WIN32)
        set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    endif()
else()
    # use static link
    if(WIN32)
        set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
    endif()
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

set(SEVEN_ZIP_GROUP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../third_party/7zip")
set(ZIP_GROUP_DIR "${SEVEN_ZIP_GROUP_DIR}/7zip")
if(EXISTS "${ZIP_GROUP_DIR}/CPP/Build.mak")
    message(STATUS "[${PROJECT_NAME}] ${ZIP_GROUP_DIR} valid")
else()
    message(FATAL_ERROR "[${PROJECT_NAME}] ${ZIP_GROUP_DIR} not valid")
endif()

if(WIN32)
    # add compiler options
    add_compile_options(/W4 /WX)
endif()


add_subdirectory("${SEVEN_ZIP_GROUP_DIR}/helper/CPP/7zip/Bundles/Format7zF" "Format7zF")
add_subdirectory("zip7_wrapper" "zip7_wrapper")
add_subdirectory("zip7_console" "zip7_console")

add_dependencies(zip7_wrapper Format7zF)
