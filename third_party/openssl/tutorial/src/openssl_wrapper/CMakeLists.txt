cmake_minimum_required(VERSION 3.27)

project(openssl_wrapper)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(WRAPPER_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR})
file(GLOB_RECURSE WRAPPER_SOURCES
    ${WRAPPER_SRC_DIR}/*.h
    ${WRAPPER_SRC_DIR}/*.cc
    )
source_group(TREE ${WRAPPER_SRC_DIR} FILES ${WRAPPER_SOURCES})

add_library(${PROJECT_NAME} STATIC ${WRAPPER_SOURCES})

if(WIN32)
    # set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

target_include_directories(${PROJECT_NAME} PRIVATE ${OPENSSL_INCLUDE_DIR})
target_include_directories(${PROJECT_NAME} PRIVATE ${OPENSSL_WRAPPER_INCLUDES})
target_link_libraries(${PROJECT_NAME} PUBLIC ${OPENSSL_CRYPTO_LIB} ${OPENSSL_SSL_LIB})

if(WIN32)
    target_link_libraries(${PROJECT_NAME} PUBLIC Ws2_32.lib Crypt32.lib)
endif()
