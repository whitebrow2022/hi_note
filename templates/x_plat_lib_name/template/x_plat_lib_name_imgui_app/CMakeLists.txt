cmake_minimum_required(VERSION 3.27)

project(x_plat_lib_name_imgui_app)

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

if(NOT DEFINED IMGUI_DIR OR NOT EXISTS "${IMGUI_DIR}/CMakeLists.txt")
    message(FATAL_ERROR "[${PROJECT_NAME}] Need to set valid IMGUI_DIR")
endif()
include_directories(${IMGUI_DIR}/backends)
include_directories(${IMGUI_DIR})
include_directories(${CMAKE_CURRENT_SOURCE_DIR})
if(WIN32)
    set(IMGUI_APP_BACKENDS_SRC
      ${IMGUI_DIR}/backends/imgui_impl_dx9.cpp
      ${IMGUI_DIR}/backends/imgui_impl_dx9.h
      ${IMGUI_DIR}/backends/imgui_impl_win32.cpp
      ${IMGUI_DIR}/backends/imgui_impl_win32.h
      )
else()
    set(IMGUI_APP_BACKENDS_SRC
      ${IMGUI_DIR}/backends/imgui_impl_metal.mm
      ${IMGUI_DIR}/backends/imgui_impl_metal.h
      ${IMGUI_DIR}/backends/imgui_impl_osx.mm
      ${IMGUI_DIR}/backends/imgui_impl_osx.h
      )
endif()
source_group(TREE ${IMGUI_DIR} PREFIX "imgui" FILES ${IMGUI_APP_BACKENDS_SRC})

if(USE_X_PLAT_LIB_NAME_UI_STATIC)
    add_definitions(-DUSE_X_PLAT_LIB_NAME_UI_STATIC=1)
endif()

set(X_PLAT_LIB_NAME_APP_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR})
file(GLOB_RECURSE X_PLAT_LIB_NAME_APP_SOURCES
    ${X_PLAT_LIB_NAME_APP_SRC_DIR}/*.h
    ${X_PLAT_LIB_NAME_APP_SRC_DIR}/*.cc
    )
if(WIN32)
    list(FILTER X_PLAT_LIB_NAME_APP_SOURCES EXCLUDE REGEX ".*_mac.h")
    list(FILTER X_PLAT_LIB_NAME_APP_SOURCES EXCLUDE REGEX ".*_mac.cc")
endif()
if(APPLE)
    # Removes items from the list that match the mode's pattern.
    # Removes the content of 'src/platform' folder.
    list(FILTER X_PLAT_LIB_NAME_APP_SOURCES EXCLUDE REGEX ".*_win.h")
    list(FILTER X_PLAT_LIB_NAME_APP_SOURCES EXCLUDE REGEX ".*_win.cc")
    list(REMOVE_ITEM X_PLAT_LIB_NAME_APP_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/win/dui_application.cc)
    list(REMOVE_ITEM X_PLAT_LIB_NAME_APP_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/win/dui_application.h)
    list(REMOVE_ITEM X_PLAT_LIB_NAME_APP_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/win/dui_window.cc)
    list(REMOVE_ITEM X_PLAT_LIB_NAME_APP_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/win/dui_window.h)
    list(REMOVE_ITEM X_PLAT_LIB_NAME_APP_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/win/x_plat_lib_name_app.cc)
    list(REMOVE_ITEM X_PLAT_LIB_NAME_APP_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/win/x_plat_lib_name_frame.cc)
    list(REMOVE_ITEM X_PLAT_LIB_NAME_APP_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/win/x_plat_lib_name_frame.h)
    file(GLOB_RECURSE APP_MAC_SRC ${CMAKE_CURRENT_SOURCE_DIR}/*.mm)
    list(APPEND X_PLAT_LIB_NAME_APP_SOURCES ${APP_MAC_SRC})
endif()
source_group(TREE ${X_PLAT_LIB_NAME_APP_SRC_DIR} PREFIX "app" FILES ${X_PLAT_LIB_NAME_APP_SOURCES})

file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../res" X_PLAT_LIB_NAME_APP_RES_DIR)
set(PLAT_DEPS_SOURCES)
if(WIN32)
    set(APP_ICON_RC_PATH "${X_PLAT_LIB_NAME_APP_RES_DIR}/win/x_plat_lib_name_app_icon.rc")
    list(APPEND PLAT_DEPS_SOURCES ${APP_ICON_RC_PATH})
    set(APP_VERSION_RC_PATH "${X_PLAT_LIB_NAME_APP_RES_DIR}/win/x_plat_lib_name_app_version.rc")
    if(EXISTS "${APP_VERSION_RC_PATH}")
        list(APPEND PLAT_DEPS_SOURCES ${APP_VERSION_RC_PATH})
    endif()
endif()
if(APPLE)
    set(APP_ICNS_PATH "${X_PLAT_LIB_NAME_APP_RES_DIR}/mac/x_plat_lib_name_app_logo.icns")
    if(EXISTS "${APP_ICNS_PATH}")
        set_source_files_properties("${APP_ICNS_PATH}" PROPERTIES MACOSX_PACKAGE_LOCATION "Resources")
    endif()
    list(APPEND PLAT_DEPS_SOURCES ${APP_ICNS_PATH})
    set(MAIN_MENU_STORYBOARD "${X_PLAT_LIB_NAME_APP_RES_DIR}/mac/MainMenu.storyboard")
    set_source_files_properties(${MAIN_MENU_STORYBOARD} PROPERTIES MACOSX_PACKAGE_LOCATION "Resources")
    list(APPEND PLAT_DEPS_SOURCES ${MAIN_MENU_STORYBOARD})
endif()

message(STATUS "[${PROJECT_NAME}] rc res: ${PLAT_DEPS_SOURCES}")

add_executable(${PROJECT_NAME} ${X_PLAT_LIB_NAME_APP_SOURCES} ${PLAT_DEPS_SOURCES} ${IMGUI_APP_BACKENDS_SRC} )

target_link_libraries(${PROJECT_NAME} PRIVATE x_plat_lib_name_base)

if(TARGET imgui_lib)
    target_link_libraries(${PROJECT_NAME} PRIVATE imgui_lib)
endif()
if(TARGET x_plat_lib_name)
    target_link_libraries(${PROJECT_NAME} PRIVATE x_plat_lib_name)
endif()

if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE d3d9)
    set_target_properties(${PROJECT_NAME} PROPERTIES 
        WIN32_EXECUTABLE TRUE
        )
    set_target_properties(${PROJECT_NAME} PROPERTIES 
        VS_DEBUGGER_ENVIRONMENT "PATH=%PATH%"
        )
    if(REQUIRE_ADMINISTRATOR)
        target_link_options(${PROJECT_NAME}
            PRIVATE
            "/MANIFESTUAC:level='requireAdministrator'"
            "/MANIFESTUAC:uiAccess='false'"
        )
    endif()
endif()

if(APPLE)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        MACOSX_BUNDLE TRUE
        XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "com.example.XPlatLibNameProduct"
        )
    set(X_PLAT_LIB_NAME_APP_INFO_PLIST_PATH "${X_PLAT_LIB_NAME_APP_RES_DIR}/mac/x_plat_lib_name_app_info_with_main_menu.plist")
    if(EXISTS "${X_PLAT_LIB_NAME_APP_INFO_PLIST_PATH}")
        message(STATUS "[${PROJECT_NAME}] ${X_PLAT_LIB_NAME_APP_INFO_PLIST_PATH} exist")
        set_target_properties(${PROJECT_NAME} PROPERTIES
            MACOSX_BUNDLE_INFO_PLIST "${X_PLAT_LIB_NAME_APP_INFO_PLIST_PATH}"
            )
    else()
        message(STATUS "[${PROJECT_NAME}] ${X_PLAT_LIB_NAME_APP_INFO_PLIST_PATH} not exist")
    endif()
    set_target_properties(${PROJECT_NAME} PROPERTIES
        INSTALL_RPATH @executable_path/../Frameworks  # Assumes macOS bundle layout
        # CMake 3.20 or later required for the following
        )
    find_library(METAL_LIB Metal)
    find_library(METAL_KIT_LIB MetalKit)
    find_library(GAME_CONTROLLER_LIB GameController)
    # Find AppKit framework
    find_library(APP_KIT_LIB AppKit)
    target_link_libraries(${PROJECT_NAME} PRIVATE ${METAL_LIB})
    target_link_libraries(${PROJECT_NAME} PRIVATE ${METAL_KIT_LIB})
    target_link_libraries(${PROJECT_NAME} PRIVATE ${GAME_CONTROLLER_LIB})
    target_link_libraries(${PROJECT_NAME} PRIVATE ${APP_KIT_LIB})
    #
    find_library(QUARTZ_CORE_LIB QuartzCore)
    target_link_libraries(${PROJECT_NAME} PRIVATE ${QUARTZ_CORE_LIB})

    # package
    set(APP_BUNDLE_CONTENTS_DIR "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIG>/${PROJECT_NAME}.app/Contents")
    set(APP_BUNDLE_FRAMEWORKS_DIR "${APP_BUNDLE_CONTENTS_DIR}/Frameworks")
    set(APP_BUNDLE_RESOURCES_DIR "${APP_BUNDLE_CONTENTS_DIR}/Resources")
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD COMMAND ${CMAKE_COMMAND} -E make_directory ${APP_BUNDLE_RESOURCES_DIR})
    if(EXISTS "${APP_ICNS_PATH}")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy "${APP_ICNS_PATH}" "${APP_BUNDLE_RESOURCES_DIR}/"
            )
    endif()
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD COMMAND ${CMAKE_COMMAND} -E make_directory ${APP_BUNDLE_FRAMEWORKS_DIR})
    if(NOT USE_X_PLAT_LIB_NAME_STATIC)
        set(CORE_FRAMEWORK_NAME "x_plat_lib_name.framework")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND rm -rf "${APP_BUNDLE_FRAMEWORKS_DIR}/${CORE_FRAMEWORK_NAME}"
            COMMAND cp -R -f "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/$<CONFIG>/${CORE_FRAMEWORK_NAME}" "${APP_BUNDLE_FRAMEWORKS_DIR}"
            )
    endif()
    if(NOT USE_X_PLAT_LIB_NAME_BASE_STATIC)
        set(BASE_FRAMEWORK_NAME "x_plat_lib_name_base.framework")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND rm -rf "${APP_BUNDLE_FRAMEWORKS_DIR}/${BASE_FRAMEWORK_NAME}"
            COMMAND cp -R -f "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/$<CONFIG>/${BASE_FRAMEWORK_NAME}" "${APP_BUNDLE_FRAMEWORKS_DIR}"
            )
    endif()
endif()

if(WIN32)
    # Set this property in the same directory as a project() command call (e.g. in the top-level CMakeLists.txt file) to specify the default startup project for the corresponding solution file.
    set_property(DIRECTORY ${CMAKE_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
endif()
set_target_properties(${PROJECT_NAME} PROPERTIES FOLDER "apps")
