cmake_minimum_required(VERSION 3.27)

project(quazip_wrapper)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# qt
message(STATUS "[${PROJECT_NAME}] CMAKE_PREFIX_PATH is ${CMAKE_PREFIX_PATH}")
find_package(QT NAMES Qt6 Qt5 COMPONENTS Core REQUIRED)
find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Core REQUIRED)
if(WIN32)
    if(QT_VERSION_MAJOR EQUAL 5)
        find_package(QT NAMES Qt6 Qt5 COMPONENTS WinExtras REQUIRED)
        find_package(Qt${QT_VERSION_MAJOR} COMPONENTS WinExtras REQUIRED)
    endif()
    if(QT_VERSION_MAJOR EQUAL 6)
        find_package(Qt6 COMPONENTS Core5Compat REQUIRED)
    endif()
endif()

if(EXISTS "${QUAZIP_INCLUDE_DIR}/quazip.h")
    message(STATUS "[${PROJECT_NAME}] QUAZIP_INCLUDE_DIR Dir: ${QUAZIP_INCLUDE_DIR}")
else()
    message(FATAL_ERROR "[${PROJECT_NAME}] QUAZIP_INCLUDE_DIR Dir: ${QUAZIP_INCLUDE_DIR}")
endif()

set(WRAPPER_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories(${WRAPPER_INCLUDE_DIR})
file(GLOB_RECURSE PUBLIC_HEADERS
    ${WRAPPER_INCLUDE_DIR}/*.h
    )
source_group(TREE ${WRAPPER_INCLUDE_DIR} PREFIX "Public API" FILES ${PUBLIC_HEADERS})

set(WRAPPER_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
file(GLOB_RECURSE WRAPPER_SOURCES
    ${WRAPPER_SRC_DIR}/*.h
    ${WRAPPER_SRC_DIR}/*.cc
    ${WRAPPER_SRC_DIR}/*.c
    )
source_group(TREE ${WRAPPER_SRC_DIR} PREFIX "src" FILES ${WRAPPER_SOURCES})

if(USE_STATIC_LIBS)
    add_library(${PROJECT_NAME} STATIC ${WRAPPER_SOURCES} ${PUBLIC_HEADERS})

    target_link_libraries(${PROJECT_NAME} PUBLIC QuaZip)
else()
    add_library(${PROJECT_NAME} SHARED ${WRAPPER_SOURCES} ${PUBLIC_HEADERS})
    target_compile_definitions(${PROJECT_NAME} PUBLIC QUAZIP_WRAPPER_COMPONENT_BUILD)
    target_compile_definitions(${PROJECT_NAME} PRIVATE QUAZIP_WRAPPER_IMPLEMENTATION)
    
    target_link_libraries(${PROJECT_NAME} PRIVATE QuaZip)
endif()
if(WIN32)
    # To disable deprecation, use _CRT_SECURE_NO_WARNING
    target_compile_definitions(${PROJECT_NAME} PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

if(WIN32)
    if(NOT USE_STATIC_LIBS)
        add_custom_command(TARGET ${PROJECT_NAME}
            POST_BUILD
        
            # Deploy the Qt Library
            COMMAND ${DEPLOYQT_EXECUTABLE} ${DEPLOYQT_ARGUMENTS} $<TARGET_FILE:${PROJECT_NAME}>
            )
    endif()
endif()

target_include_directories(${PROJECT_NAME} PRIVATE ${QUAZIP_INCLUDE_DIR})
target_include_directories(${PROJECT_NAME} PUBLIC ${WRAPPER_INCLUDE_DIR})

if(WIN32)
    # target_link_libraries(${PROJECT_NAME} PUBLIC Ws2_32.lib Crypt32.lib)
endif()