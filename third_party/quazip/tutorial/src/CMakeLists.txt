cmake_minimum_required(VERSION 3.27)

project(quazip_tutorial)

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

# find qt deploy tool
message(STATUS "${PROJECT_NAME} CMAKE_PREFIX_PATH is ${CMAKE_PREFIX_PATH}")
find_package(QT NAMES Qt6 Qt5 COMPONENTS Core REQUIRED)
find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Core REQUIRED)
get_target_property(_qmake_executable Qt${QT_VERSION_MAJOR}::qmake IMPORTED_LOCATION)
get_filename_component(_qt_bin_dir "${_qmake_executable}" DIRECTORY)
find_program(DEPLOYQT_EXECUTABLE windeployqt HINTS "${_qt_bin_dir}")
set(DEPLOYQT_ARGUMENTS
  --pdb
  --no-svg
  --no-angle
  --no-opengl-sw
  --no-translations
  --no-compiler-runtime
)
if(QT_VERSION_MAJOR EQUAL 6)
    set(DEPLOYQT_ARGUMENTS
      --pdb
      --no-svg
      --no-opengl-sw
      --no-translations
      --no-compiler-runtime
    )
endif()


# spdlog
file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../spdlog/spdlog" SPDLOG_DIR)
message(STATUS "[${PROJECT_NAME}] SPDLOG_DIR Dir: ${SPDLOG_DIR}")
set(SPDLOG_INCLUDE_DIR "${SPDLOG_DIR}/include")
message(STATUS "[${PROJECT_NAME}] SPDLOG_INCLUDE_DIR Dir: ${SPDLOG_INCLUDE_DIR}")
# spdlog wrapper
file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../spdlog/tutorial/src/spdlog_wrapper" SPDLOG_WRAPPER_DIR)
message(STATUS "[${PROJECT_NAME}] SPDLOG_WRAPPER_DIR Dir: ${SPDLOG_WRAPPER_DIR}")

# bzip2
file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../bzip2/bzip2" BZIP2_DIR)
message(STATUS "[${PROJECT_NAME}] BZIP2_DIR Dir: ${BZIP2_DIR}")
set(BZIP2_INCLUDE_DIR "${BZIP2_DIR}")
message(STATUS "[${PROJECT_NAME}] BZIP2_INCLUDE_DIR Dir: ${BZIP2_INCLUDE_DIR}")
set(BZIP2_SOURCE_DIR "${BZIP2_DIR}")
# BZip2 repository does not support cmake so we have to create the bzip2 library ourselves
set(BZIP2_SRC
    ${BZIP2_SOURCE_DIR}/blocksort.c
    ${BZIP2_SOURCE_DIR}/bzlib.c
    ${BZIP2_SOURCE_DIR}/compress.c
    ${BZIP2_SOURCE_DIR}/crctable.c
    ${BZIP2_SOURCE_DIR}/decompress.c
    ${BZIP2_SOURCE_DIR}/huffman.c
    ${BZIP2_SOURCE_DIR}/randtable.c)
set(BZIP2_HDR
    ${BZIP2_SOURCE_DIR}/bzlib.h
    ${BZIP2_SOURCE_DIR}/bzlib_private.h)
add_library(bzip2 STATIC ${BZIP2_SRC} ${BZIP2_HDR})
if(MSVC)
    target_compile_options(bzip2 PRIVATE /wd4244 /wd4127 /wd4100 /wd4996 /wd4267)
endif()

# zlib
file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../zlib/zlib" ZLIB_DIR)
message(STATUS "[${PROJECT_NAME}] ZLIB_DIR Dir: ${ZLIB_DIR}")
set(ZLIB_BUILD_EXAMPLES OFF)
add_subdirectory(${ZLIB_DIR} zlib)
set(ZLIB_LIBRARY "")
set(ZLIB_SRC_DIR "${ZLIB_DIR}")
set(ZLIB_INCLUDE "${ZLIB_SRC_DIR}")
set(ZCONF_INCLUDE "${CMAKE_CURRENT_BINARY_DIR}/zlib")
if(MSVC)
    target_compile_options(zlib PRIVATE /wd4244 /wd4127)
endif()
if(MSVC)
    target_compile_options(zlibstatic PRIVATE /wd4244 /wd4127)
endif()

# quazip
file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../quazip" QUAZIP_DIR)
message(STATUS "[${PROJECT_NAME}] QUAZIP_DIR Dir: ${QUAZIP_DIR}")
set(QUAZIP_INCLUDE_DIR "${QUAZIP_DIR}/quazip")
message(STATUS "[${PROJECT_NAME}] QUAZIP_INCLUDE_DIR Dir: ${QUAZIP_INCLUDE_DIR}")
set(EMSCRIPTEN ON)
set(QUAZIP_FETCH_LIBS OFF)
set(QUAZIP_BZIP2_STDIO ON)
add_definitions(-DQUAZIP_STATIC)
add_subdirectory(${QUAZIP_DIR} quazip)
target_compile_definitions(QuaZip PUBLIC -DQUAZIP_STATIC)
target_compile_definitions(QuaZip PRIVATE -DHAVE_BZIP2)
target_include_directories(QuaZip PRIVATE ${BZIP2_SOURCE_DIR})
target_include_directories(QuaZip PUBLIC ${ZLIB_INCLUDE})
target_include_directories(QuaZip PUBLIC ${ZCONF_INCLUDE})
add_dependencies(QuaZip bzip2)
target_link_libraries(QuaZip bzip2)
link_directories("${CMAKE_ARCHIVE_OUTPUT_DIRECTORY}/$<CONFIG>")
if(MSVC)
    target_compile_options(QuaZip PRIVATE /wd4458 /wd4456 /wd4100 /wd4244 /wd4131)
endif()
if(MSVC)
    target_compile_options(QuaZip PRIVATE /wd4996)
endif()
if(USE_STATIC_LIBS)
    target_link_libraries(QuaZip zlibstatic)
else()
    target_link_libraries(QuaZip zlib)
endif()

add_subdirectory("${SPDLOG_WRAPPER_DIR}" spdlog_wrapper)


add_subdirectory(quazip_wrapper "quazip_wrapper")
target_include_directories(quazip_wrapper PRIVATE "${QUAZIP_INCLUDE_DIR}")

add_subdirectory(hello_quazip "hello_quazip")

