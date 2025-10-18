cmake_minimum_required(VERSION 3.27)

project(x_plat_lib_name_qt_ui)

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

# qt
message(STATUS "[${PROJECT_NAME}] CMAKE_PREFIX_PATH is ${CMAKE_PREFIX_PATH}")
find_package(QT NAMES Qt6 Qt5 COMPONENTS Widgets Network LinguistTools REQUIRED)
find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Widgets Network LinguistTools REQUIRED)

set(X_PLAT_LIB_NAME_UI_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR})
file(GLOB_RECURSE X_PLAT_LIB_NAME_UI_SOURCES
    ${X_PLAT_LIB_NAME_UI_SRC_DIR}/*.h
    ${X_PLAT_LIB_NAME_UI_SRC_DIR}/*.cc
    )
source_group(TREE ${X_PLAT_LIB_NAME_UI_SRC_DIR} PREFIX "ui" FILES ${X_PLAT_LIB_NAME_UI_SOURCES})

set(X_PLAT_LIB_NAME_UI_RES_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../res")
if(USE_X_PLAT_LIB_NAME_UI_STATIC)
    add_library(${PROJECT_NAME} STATIC ${X_PLAT_LIB_NAME_UI_SOURCES})
else()
    add_definitions(-DX_PLAT_LIB_NAME_UI_IMPLEMENTATION)
    set(PLAT_DEPS_SOURCES)
    if(WIN32)
        set(PLAT_DEPS_SOURCES)    
        set(UI_VERSION_RC_PATH "${X_PLAT_LIB_NAME_UI_RES_DIR}/win/x_plat_lib_name_ui_version.rc")
        if(EXISTS "${UI_VERSION_RC_PATH}")
            list(APPEND PLAT_DEPS_SOURCES ${UI_VERSION_RC_PATH})
        endif()
    endif()
    set(UI_QRC_PATH "${X_PLAT_LIB_NAME_UI_RES_DIR}/x_plat_lib_name_ui.qrc")
    if(EXISTS "${UI_QRC_PATH}")
        message(STATUS "[${PROJECT_NAME}] ${UI_QRC_PATH} exist")
        list(APPEND PLAT_DEPS_SOURCES ${UI_QRC_PATH})
    endif()
    set(UI_QM_QRC_PATH "${X_PLAT_LIB_NAME_UI_RES_DIR}/x_plat_lib_name_ui_qm.qrc")
    list(APPEND PLAT_DEPS_SOURCES ${UI_QM_QRC_PATH})
    add_library(${PROJECT_NAME} SHARED ${X_PLAT_LIB_NAME_UI_SOURCES} ${PLAT_DEPS_SOURCES})
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES 
    AUTOUIC ON
    AUTOMOC ON
    AUTORCC ON
)

target_link_libraries(${PROJECT_NAME} PRIVATE x_plat_lib_name_base)

if(TARGET x_plat_lib_name_win_uikit)
    target_link_libraries(${PROJECT_NAME} PRIVATE x_plat_lib_name_win_uikit)
else()
    message("[${PROJECT_NAME}]: target 'x_plat_lib_name_qt_common' does not exist.")
endif()

if(TARGET x_plat_lib_name_qt_common)
    target_link_libraries(${PROJECT_NAME} PRIVATE x_plat_lib_name_qt_common)
else()
    message("[${PROJECT_NAME}]: target 'x_plat_lib_name_qt_common' does not exist.")
endif()

if(TARGET x_plat_lib_name_proto)
    target_link_libraries(${PROJECT_NAME} PRIVATE x_plat_lib_name_proto)
else()
    message("[${PROJECT_NAME}]: target 'x_plat_lib_name_proto' does not exist.")
endif()

target_link_libraries(${PROJECT_NAME} PRIVATE x_plat_lib_name)

target_link_libraries(${PROJECT_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Core Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network)

if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES 
        WIN32_EXECUTABLE TRUE
        )
endif()
if(APPLE AND NOT USE_X_PLAT_LIB_NAME_UI_STATIC)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        FRAMEWORK TRUE
        FRAMEWORK_VERSION C
        XCODE_ATTRIBUTE_INSTALL_PATH @executable_path/../Frameworks
        )
    set(X_PLAT_LIB_NAME_UI_INFO_PLIST_PATH "${X_PLAT_LIB_NAME_UI_RES_DIR}/mac/x_plat_lib_name_ui_info.plist")
    if(EXISTS "${X_PLAT_LIB_NAME_UI_INFO_PLIST_PATH}") 
        set_target_properties(${PROJECT_NAME} PROPERTIES
            MACOSX_FRAMEWORK_INFO_PLIST "${X_PLAT_LIB_NAME_UI_INFO_PLIST_PATH}"
            )
    endif()
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES FOLDER "apps")
