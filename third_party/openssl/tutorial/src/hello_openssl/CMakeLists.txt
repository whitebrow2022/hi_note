cmake_minimum_required(VERSION 3.27)

project(hello_openssl)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(HELLO_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
file(GLOB_RECURSE HELLO_SOURCES
    ${HELLO_SRC_DIR}/*.h
    ${HELLO_SRC_DIR}/*.cc
    )
source_group(TREE ${HELLO_SRC_DIR} PREFIX "src" FILES ${HELLO_SOURCES})

add_executable(${PROJECT_NAME} ${HELLO_SOURCES})

if(WIN32)
    # set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

target_link_libraries(${PROJECT_NAME} PUBLIC ${OPENSSL_CRYPTO_LIB} ${OPENSSL_SSL_LIB})

target_include_directories(${PROJECT_NAME} PRIVATE ${OPENSSL_WRAPPER_INCLUDES})
target_link_libraries(${PROJECT_NAME} PRIVATE openssl_wrapper)

if(NOT USE_MT_LIBS)
    add_custom_command(TARGET ${PROJECT_NAME}
        POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<IF:$<CONFIG:Debug>,${OPENSSL_CRYPTO_DEBUG_LIB},${OPENSSL_CRYPTO_RELEASE_LIB}>" "$(OUTDIR)"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<IF:$<CONFIG:Debug>,${OPENSSL_SSL_DEBUG_LIB},${OPENSSL_SSL_RELEASE_LIB}>" "$(OUTDIR)"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<IF:$<CONFIG:Debug>,${OPENSSL_CRYPTO_DEBUG_PDB},${OPENSSL_CRYPTO_RELEASE_PDB}>" "$(OUTDIR)"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<IF:$<CONFIG:Debug>,${OPENSSL_SSL_DEBUG_PDB},${OPENSSL_SSL_RELEASE_PDB}>" "$(OUTDIR)"
        
        COMMENT "Copying openssl dll if needed."
        )
endif()

if(WIN32)
    # Set this property in the same directory as a project() command call (e.g. in the top-level CMakeLists.txt file) to specify the default startup project for the corresponding solution file.
    set_property(DIRECTORY ${CMAKE_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
endif()
