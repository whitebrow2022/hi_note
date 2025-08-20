cmake_minimum_required(VERSION 3.27)

project(win_uikit)

set(UIKIT_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
file(GLOB_RECURSE PUBLIC_HEADERS
    ${UIKIT_INCLUDE_DIR}/*.h
    )
source_group(TREE ${UIKIT_INCLUDE_DIR} PREFIX "Public API" FILES ${PUBLIC_HEADERS})

set(UIKIT_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
file(GLOB_RECURSE UIKIT_SOURCES
    ${UIKIT_SRC_DIR}/*.h
    ${UIKIT_SRC_DIR}/*.cc
    )
source_group(TREE ${UIKIT_SRC_DIR} PREFIX "src" FILES ${UIKIT_SOURCES})

if(USE_STATIC_LIBS)
    add_library(${PROJECT_NAME} STATIC ${UIKIT_SOURCES} ${PUBLIC_HEADERS})
else()
    add_library(${PROJECT_NAME} SHARED ${UIKIT_SOURCES} ${PUBLIC_HEADERS})
    target_compile_definitions(${PROJECT_NAME} PUBLIC WIN_UIKIT_COMPONENT_BUILD)
    target_compile_definitions(${PROJECT_NAME} PRIVATE WIN_UIKIT_IMPLEMENTATION)
endif()

if(WIN32)
    # set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

target_include_directories(${PROJECT_NAME} PUBLIC ${UIKIT_INCLUDE_DIR})
