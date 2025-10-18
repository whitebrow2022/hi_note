cmake_minimum_required(VERSION 3.27)

project(x_plat_lib_name_mfc_app)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Ensure that CMAKE_BUILD_TYPE has a value specified for single configuration generators.
if(NOT DEFINED CMAKE_BUILD_TYPE AND NOT DEFINED CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_CONFIGURATION_TYPES Debug Release)
    set(CMAKE_BUILD_TYPE Release CACHE STRING
        "Choose the type of build, options are: None Debug Release RelWithDebInfo MinSizeRel Coverage.")
endif()

set(CMAKE_AUTOUIC OFF)
set(CMAKE_AUTOMOC OFF)
set(CMAKE_AUTORCC OFF)

if(USE_X_PLAT_LIB_NAME_UI_STATIC)
    add_definitions(-DUSE_X_PLAT_LIB_NAME_UI_STATIC=1)
else()
    add_definitions(-D_AFXDLL)
endif()

set(X_PLAT_LIB_NAME_APP_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR})
file(GLOB_RECURSE X_PLAT_LIB_NAME_APP_SOURCES
    ${X_PLAT_LIB_NAME_APP_SRC_DIR}/*.h
    ${X_PLAT_LIB_NAME_APP_SRC_DIR}/*.cc
    )
source_group(TREE ${X_PLAT_LIB_NAME_APP_SRC_DIR} PREFIX "app" FILES ${X_PLAT_LIB_NAME_APP_SOURCES})

file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../res/win" X_PLAT_LIB_NAME_APP_RES_DIR)
include_directories(${X_PLAT_LIB_NAME_APP_RES_DIR})

set(PLAT_DEPS_SOURCES)
if(WIN32)
    set(APP_ICON_RC_PATH "${X_PLAT_LIB_NAME_APP_RES_DIR}/x_plat_lib_name_app_icon.rc")
    list(APPEND PLAT_DEPS_SOURCES ${APP_ICON_RC_PATH})
    set(APP_VERSION_RC_PATH "${X_PLAT_LIB_NAME_APP_RES_DIR}/x_plat_lib_name_app_version.rc")
    if(EXISTS "${APP_VERSION_RC_PATH}")
        list(APPEND PLAT_DEPS_SOURCES ${APP_VERSION_RC_PATH})
    endif()
    set(APP_RC_PATH "${X_PLAT_LIB_NAME_APP_RES_DIR}/x_plat_lib_name_app.rc")
    if(EXISTS "${APP_RC_PATH}")
        list(APPEND PLAT_DEPS_SOURCES ${APP_RC_PATH})
    endif()
endif()

message(STATUS "[${PROJECT_NAME}] rc res: ${PLAT_DEPS_SOURCES}")

add_executable(${PROJECT_NAME} ${X_PLAT_LIB_NAME_APP_SOURCES} ${PLAT_DEPS_SOURCES} ${PLAT_APP_ICON})
target_link_libraries(${PROJECT_NAME} PRIVATE x_plat_lib_name_base)

if(TARGET x_plat_lib_name)
    target_link_libraries(${PROJECT_NAME} PRIVATE x_plat_lib_name)
endif()
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES 
        WIN32_EXECUTABLE TRUE
        )
    set_target_properties(${PROJECT_NAME} PROPERTIES 
        VS_DEBUGGER_ENVIRONMENT "PATH=%PATH%"
        )
    set_target_properties(${PROJECT_NAME} PROPERTIES 
        LINK_FLAGS "/SUBSYSTEM:WINDOWS"
        COMPILE_FLAGS "/Yustdafx.h /FIstdafx.h"
        )
    set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/stdafx.cc" PROPERTIES COMPILE_FLAGS "/Ycstdafx.h")
    target_link_options(${PROJECT_NAME} PRIVATE "/entry:wWinMainCRTStartup")
    if(REQUIRE_ADMINISTRATOR)
        target_link_options(${PROJECT_NAME}
            PRIVATE
            "/MANIFESTUAC:level='requireAdministrator'"
            "/MANIFESTUAC:uiAccess='false'"
        )
    endif()
    set(APP_BIN_DIR "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIG>")
endif()

if(WIN32)
    # Set this property in the same directory as a project() command call (e.g. in the top-level CMakeLists.txt file) to specify the default startup project for the corresponding solution file.
    set_property(DIRECTORY ${CMAKE_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
endif()
set_target_properties(${PROJECT_NAME} PROPERTIES FOLDER "apps")
