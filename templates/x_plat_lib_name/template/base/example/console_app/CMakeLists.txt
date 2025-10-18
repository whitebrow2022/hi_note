cmake_minimum_required(VERSION 3.27)

project(console_app)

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

# Separate multiple Projects and put them into folders which are on top-level.
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# How do I make CMake output into a 'bin' dir?
#   The correct variable to set is CMAKE_RUNTIME_OUTPUT_DIRECTORY.
#   We use the following in our root CMakeLists.txt:
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

option(USE_X_PLAT_LIB_NAME_BASE_STATIC "Use x_plat_lib_name_base by static library." OFF)

if(USE_STATIC_LIBS)
    set(USE_X_PLAT_LIB_NAME_BASE_STATIC ON)

    # use static link
    if(WIN32)
        set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    endif()
endif()

set(CMAKE_AUTOUIC OFF)
set(CMAKE_AUTOMOC OFF)
set(CMAKE_AUTORCC OFF)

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
    add_compile_options(/FA)
  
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

if(USE_X_PLAT_LIB_NAME_BASE_STATIC)
    add_definitions(-DUSE_X_PLAT_LIB_NAME_BASE_STATIC=1)
endif()

# 
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../x_plat_lib_name_base/include)

set(X_PLAT_LIB_NAME_BASE_APP_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR})
file(GLOB_RECURSE X_PLAT_LIB_NAME_BASE_APP_SOURCES
    ${X_PLAT_LIB_NAME_BASE_APP_SRC_DIR}/*.h
    ${X_PLAT_LIB_NAME_BASE_APP_SRC_DIR}/*.cc
    )
source_group(TREE ${X_PLAT_LIB_NAME_BASE_APP_SRC_DIR} PREFIX "app" FILES ${X_PLAT_LIB_NAME_BASE_APP_SOURCES})

file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../res" X_PLAT_LIB_NAME_BASE_APP_RES_DIR)
set(PLAT_DEPS_SOURCES)
if(WIN32)
    set(APP_ICON_RC_PATH "${X_PLAT_LIB_NAME_BASE_APP_RES_DIR}/win/x_plat_lib_name_base_app_icon.rc")
    if(EXISTS "${APP_ICON_RC_PATH}")
        list(APPEND PLAT_DEPS_SOURCES ${APP_ICON_RC_PATH})
    endif()
    set(APP_VERSION_RC_PATH "${X_PLAT_LIB_NAME_BASE_APP_RES_DIR}/win/x_plat_lib_name_base_app_version.rc")
    set(APP_RC_PATH "${X_PLAT_LIB_NAME_BASE_APP_RES_DIR}/win/x_plat_lib_name_base_app.rc")
    if(EXISTS "${APP_VERSION_RC_PATH}")
        list(APPEND PLAT_DEPS_SOURCES ${APP_VERSION_RC_PATH})
    endif()
    if(EXISTS "${APP_RC_PATH}")
        list(APPEND PLAT_DEPS_SOURCES ${APP_RC_PATH})
    endif()
endif()
if(APPLE)
    set(APP_ICNS_PATH "${X_PLAT_LIB_NAME_BASE_APP_RES_DIR}/mac/x_plat_lib_name_base_app_logo.icns")
    if(EXISTS "${APP_ICNS_PATH}")
        list(APPEND PLAT_DEPS_SOURCES ${APP_ICNS_PATH})
        set_source_files_properties("${APP_ICNS_PATH}" PROPERTIES MACOSX_PACKAGE_LOCATION "Resources")
    endif()
endif()

message(STATUS "[${PROJECT_NAME}] rc res: ${PLAT_DEPS_SOURCES}")

add_executable(${PROJECT_NAME} ${X_PLAT_LIB_NAME_BASE_APP_SOURCES} ${PLAT_DEPS_SOURCES})

add_dependencies(${PROJECT_NAME} x_plat_lib_name_base)

target_link_libraries(${PROJECT_NAME} PRIVATE x_plat_lib_name_base)

if(WIN32)
    # set_target_properties(${PROJECT_NAME} PROPERTIES 
    #    WIN32_EXECUTABLE TRUE
    #    )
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
        XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "com.example.XPlatLibNameBaseProduct"
        )
    set(X_PLAT_LIB_NAME_BASE_APP_INFO_PLIST_PATH "${X_PLAT_LIB_NAME_BASE_APP_RES_DIR}/mac/x_plat_lib_name_base_app_info.plist")
    if(EXISTS "${X_PLAT_LIB_NAME_BASE_APP_INFO_PLIST_PATH}")
        message(STATUS "[${PROJECT_NAME}] ${X_PLAT_LIB_NAME_BASE_APP_INFO_PLIST_PATH} exist")
        set_target_properties(${PROJECT_NAME} PROPERTIES
            MACOSX_BUNDLE_INFO_PLIST "${X_PLAT_LIB_NAME_BASE_APP_INFO_PLIST_PATH}"
            )
    else()
        message(STATUS "[${PROJECT_NAME}] ${X_PLAT_LIB_NAME_BASE_APP_INFO_PLIST_PATH} not exist")
    endif()
    set_target_properties(${PROJECT_NAME} PROPERTIES
        INSTALL_RPATH @executable_path/../Frameworks  # Assumes macOS bundle layout
        # CMake 3.20 or later required for the following
        )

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
    if(NOT USE_X_PLAT_LIB_NAME_BASE_STATIC)
        set(CORE_FRAMEWORK_NAME "x_plat_lib_name_base.framework")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND rm -rf "${APP_BUNDLE_FRAMEWORKS_DIR}/${CORE_FRAMEWORK_NAME}"
            COMMAND cp -R -f "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/$<CONFIG>/${CORE_FRAMEWORK_NAME}" "${APP_BUNDLE_FRAMEWORKS_DIR}"
            )
    endif()
endif()

if(WIN32)
  # Set this property in the same directory as a project() command call (e.g. in the top-level CMakeLists.txt file) to specify the default startup project for the corresponding solution file.
  set_property(DIRECTORY ${CMAKE_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES FOLDER "app")
