cmake_minimum_required(VERSION 3.27)

project(qt_products)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Check if CMAKE_CONFIGURATION_TYPES is defined
if(DEFINED CMAKE_CONFIGURATION_TYPES)
    message(STATUS "[${PROJECT_NAME}] CMAKE_CONFIGURATION_TYPES is defined: ${CMAKE_CONFIGURATION_TYPES}")
else()
    message(STATUS "[${PROJECT_NAME}] CMAKE_CONFIGURATION_TYPES is not defined.")
endif()

# Separate multiple Projects and put them into folders which are on top-level.
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# How do I make CMake output into a 'bin' dir?
#   The correct variable to set is CMAKE_RUNTIME_OUTPUT_DIRECTORY.
#   We use the following in our root CMakeLists.txt:
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

if(USE_STATIC_LIBS)
    # use static link
    if(WIN32)
        set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    endif()
endif()

set(CMAKE_AUTOUIC OFF)
set(CMAKE_AUTOMOC OFF)
set(CMAKE_AUTORCC OFF)

file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../openssl" OPENSSL_DIR)
message(STATUS "[${OPENSSL_DIR}] OPENSSL_DIR Dir: ${OPENSSL_DIR}")

# openssl prebuit
if(USE_STATIC_LIBS)
    set(OPENSSL_PREBUILT_DIR "${OPENSSL_DIR}/prebuilt/mt")
else()
    set(OPENSSL_PREBUILT_DIR "${OPENSSL_DIR}/prebuilt/md")
endif()
if (NOT EXISTS "${OPENSSL_PREBUILT_DIR}/include/openssl/ssl.h")
    message(FATAL_ERROR "[${PROJECT_NAME}] OPENSSL_PREBUILT_DIR Dir: ${OPENSSL_PREBUILT_DIR}")
endif()

set(OPENSSL_INCLUDE_DIR "${OPENSSL_PREBUILT_DIR}/include")
set(OPENSSL_ROOT_DIR "${OPENSSL_PREBUILT_DIR}")
message(STATUS "[${PROJECT_NAME}] OPENSSL_ROOT_DIR: ${OPENSSL_ROOT_DIR}")
include_directories("${OPENSSL_INCLUDE_DIR}")
set(OPENSSL_LIB_DIR "${OPENSSL_PREBUILT_DIR}/lib")
link_directories("${OPENSSL_LIB_DIR}")

set(OPENSSL_BIN_DIR "${OPENSSL_PREBUILT_DIR}/bin")
if(USE_STATIC_LIBS)
    set(OPENSSL_CRYPTO_LIB "$<$<NOT:$<CONFIG:DEBUG>>:libcrypto.lib>" "$<$<CONFIG:DEBUG>:libcryptod.lib>")
    set(OPENSSL_SSL_LIB "$<$<NOT:$<CONFIG:DEBUG>>:libssl.lib>" "$<$<CONFIG:DEBUG>:libssld.lib>")
else()
    set(OPENSSL_CRYPTO_LIB "$<$<NOT:$<CONFIG:DEBUG>>:libcrypto.lib>" "$<$<CONFIG:DEBUG>:libcryptod.lib>")
    set(OPENSSL_SSL_LIB "$<$<NOT:$<CONFIG:DEBUG>>:libssl.lib>" "$<$<CONFIG:DEBUG>:libssld.lib>")

    set(OPENSSL_CRYPTO_DEBUG_LIB "${OPENSSL_BIN_DIR}/debug/libcrypto-1_1-x64.dll")
    set(OPENSSL_SSL_DEBUG_LIB "${OPENSSL_BIN_DIR}/debug/libssl-1_1-x64.dll")
    set(OPENSSL_CRYPTO_DEBUG_PDB "${OPENSSL_BIN_DIR}/debug/libcrypto-1_1-x64.pdb")
    set(OPENSSL_SSL_DEBUG_PDB "${OPENSSL_BIN_DIR}/debug/libssl-1_1-x64.pdb")

    set(OPENSSL_CRYPTO_RELEASE_LIB "${OPENSSL_BIN_DIR}/release/libcrypto-1_1-x64.dll")
    set(OPENSSL_SSL_RELEASE_LIB "${OPENSSL_BIN_DIR}/release/libssl-1_1-x64.dll")
    set(OPENSSL_CRYPTO_RELEASE_PDB "${OPENSSL_BIN_DIR}/release/libcrypto-1_1-x64.pdb")
    set(OPENSSL_SSL_RELEASE_PDB "${OPENSSL_BIN_DIR}/release/libssl-1_1-x64.pdb")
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
    # set(CMAKE_XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY "")
endif()
if(APPLE)
    set(CMAKE_XCODE_GENERATE_SCHEME TRUE)
endif()

if(WIN32)
    # add compiler options
    add_compile_options(/W4 /WX)
endif()

message(STATUS "${PROJECT_NAME} CMAKE_PREFIX_PATH is ${CMAKE_PREFIX_PATH}")
find_package(QT NAMES Qt6 Qt5 COMPONENTS Widgets Network LinguistTools REQUIRED)
find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Widgets Network LinguistTools REQUIRED)

# find qt deploy tool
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

add_subdirectory("${SPDLOG_WRAPPER_DIR}" spdlog_wrapper)

# fix: qInfo qInstallMessageHandler release build no callback
add_definitions(-DQT_MESSAGELOGCONTEXT)

add_subdirectory(qt_wrapper "qt_wrapper")
add_subdirectory(hello_qt)
