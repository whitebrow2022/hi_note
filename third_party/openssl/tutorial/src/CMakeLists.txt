cmake_minimum_required(VERSION 3.27)

project(openssl_tutorial)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 20)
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

option(USE_MT_LIBS "Use mt or mtd runtime." OFF)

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
    if(USE_MT_LIBS)
        message(STATUS "[${PROJECT_NAME}] use mt or mtd lib")
        set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    else()
        message(STATUS "[${PROJECT_NAME}] use md or mdd")
    endif()
endif()

file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../.." OPENSSL_DIR)
message(STATUS "[${PROJECT_NAME}] OPENSSL_DIR Dir: ${OPENSSL_DIR}")

# openssl prebuit
if(USE_MT_LIBS)
    set(OPENSSL_PREBUILT_DIR "${OPENSSL_DIR}/prebuilt/mt")
else()
    set(OPENSSL_PREBUILT_DIR "${OPENSSL_DIR}/prebuilt/md")
endif()
if (NOT EXISTS "${OPENSSL_PREBUILT_DIR}/include/openssl/ssl.h")
    message(FATAL_ERROR "[${PROJECT_NAME}] OPENSSL_PREBUILT_DIR Dir: ${OPENSSL_PREBUILT_DIR}")
endif()

set(OPENSSL_INCLUDE_DIR "${OPENSSL_PREBUILT_DIR}/include")
include_directories("${OPENSSL_INCLUDE_DIR}")
set(OPENSSL_LIB_DIR "${OPENSSL_PREBUILT_DIR}/lib")
link_directories("${OPENSSL_LIB_DIR}")

set(OPENSSL_BIN_DIR "${OPENSSL_PREBUILT_DIR}/bin")
if(USE_MT_LIBS)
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

file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/openssl_wrapper" OPENSSL_WRAPPER_DIR)
set(OPENSSL_WRAPPER_INCLUDES "${OPENSSL_WRAPPER_DIR}/include")
include_directories(${OPENSSL_WRAPPER_INCLUDES})

add_subdirectory(openssl_wrapper)
add_subdirectory(hello_openssl)
