cmake_minimum_required(VERSION 3.27)

project(x_plat_lib_name_base)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Ensure that CMAKE_BUILD_TYPE has a value specified for single configuration generators.
if(NOT DEFINED CMAKE_BUILD_TYPE AND NOT DEFINED CMAKE_CONFIGURATION_TYPES)
    message(STATUS "${PROJECT_NAME} not defined CMAKE_BUILD_TYPE or CMAKE_CONFIGURATION_TYPES")
    set(CMAKE_CONFIGURATION_TYPES Debug Release)
    set(CMAKE_BUILD_TYPE Release CACHE STRING
        "Choose the type of build, options are: None Debug Release RelWithDebInfo MinSizeRel Coverage.")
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

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/crypto/crypto.cc")
    set(NEED_BOTAN_LIB ON)
else()
    set(NEED_BOTAN_LIB OFF)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/x_mmkv/x_mmkv.cc")
    set(NEED_MMKV_LIB ON)
else()
    set(NEED_MMKV_LIB OFF)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/compression/zlib_compression.cc")
    set(NEED_ZLIB_LIB ON)
else()
    set(NEED_ZLIB_LIB OFF)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/compression/zstd_compression.cc")
    set(NEED_ZSTD_LIB ON)
else()
    set(NEED_ZSTD_LIB OFF)
endif()

if(NEED_BOTAN_LIB)
    if (NOT EXISTS "${BOTAN_DIR}/prebuilt")
        # set(BOTAN_DIR "$ENV{BOTAN_DIR}")
        # message(STATUS "[${PROJECT_NAME}] Use System Botan Dir: ${BOTAN_DIR}")
        message(FATAL_ERROR "[${PROJECT_NAME}] ${BOTAN_DIR}/prebuilt not exist")
    endif()
    if(USE_STATIC_LIBS)
        set(BOTAN_CMAKE_DIR "${BOTAN_DIR}/prebuilt/win_static_x64_mt/lib/cmake/Botan-3.4.0")
    else()
        set(BOTAN_CMAKE_DIR "${BOTAN_DIR}/prebuilt/win_static_x64_md/lib/cmake/Botan-3.4.0")
    endif()
    if(APPLE)
        set(BOTAN_CMAKE_DIR "${BOTAN_DIR}/prebuilt/mac_static_x64_release/lib/cmake/Botan-3.4.0")
    endif()
    
    if(NOT EXISTS "${BOTAN_CMAKE_DIR}/botan-config.cmake")
        message(FATAL_ERROR "[${PROJECT_NAME}] ${BOTAN_CMAKE_DIR}/botan-config.cmake not exist")
    endif()
endif()

set(X_PLAT_LIB_NAME_BASE_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
file(GLOB_RECURSE PUBLIC_HEADERS
    ${X_PLAT_LIB_NAME_BASE_INCLUDE_DIR}/*.h
    )
source_group(TREE ${X_PLAT_LIB_NAME_BASE_INCLUDE_DIR} PREFIX "Public API" FILES ${PUBLIC_HEADERS})

set(X_PLAT_LIB_NAME_BASE_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
file(GLOB_RECURSE X_PLAT_LIB_NAME_BASE_SOURCES
    ${X_PLAT_LIB_NAME_BASE_SRC_DIR}/*.h
    ${X_PLAT_LIB_NAME_BASE_SRC_DIR}/*.cc
    )

if(WIN32)
    list(FILTER X_PLAT_LIB_NAME_BASE_SOURCES EXCLUDE REGEX ".*_mac.h")
    list(FILTER X_PLAT_LIB_NAME_BASE_SOURCES EXCLUDE REGEX ".*_mac.cc")
endif()
if(APPLE)
    # Removes items from the list that match the mode's pattern.
    # Removes the content of 'src/platform' folder.
    list(FILTER X_PLAT_LIB_NAME_BASE_SOURCES EXCLUDE REGEX ".*_win.h")
    list(FILTER X_PLAT_LIB_NAME_BASE_SOURCES EXCLUDE REGEX ".*_win.cc")
    file(GLOB_RECURSE app_mac_src ${CMAKE_CURRENT_SOURCE_DIR}/*.mm)
    list(APPEND X_PLAT_LIB_NAME_BASE_SOURCES ${app_mac_src})
endif()

source_group(TREE ${X_PLAT_LIB_NAME_BASE_SRC_DIR} PREFIX "src" FILES ${X_PLAT_LIB_NAME_BASE_SOURCES})

set(X_PLAT_LIB_NAME_BASE_RES_DIR "${CMAKE_CURRENT_SOURCE_DIR}/res")
if(USE_X_PLAT_LIB_NAME_BASE_STATIC)
    add_library(${PROJECT_NAME} STATIC ${X_PLAT_LIB_NAME_BASE_SOURCES} ${PUBLIC_HEADERS})
else()
    set(PLAT_DEPS_SOURCES)
    if(WIN32)
        set(PLAT_DEPS_SOURCES)    
        set(VERSION_RC_PATH "${X_PLAT_LIB_NAME_BASE_RES_DIR}/win/x_plat_lib_name_base_version.rc")
        if(EXISTS "${VERSION_RC_PATH}")
            list(APPEND PLAT_DEPS_SOURCES ${VERSION_RC_PATH})
        endif()
    endif()
    add_library(${PROJECT_NAME} SHARED ${X_PLAT_LIB_NAME_BASE_SOURCES} ${PUBLIC_HEADERS} ${PLAT_DEPS_SOURCES})
    target_compile_definitions(${PROJECT_NAME} PRIVATE X_PLAT_LIB_NAME_BASE_IMPLEMENTATION)
    target_compile_definitions(${PROJECT_NAME} PUBLIC X_PLAT_LIB_NAME_BASE_COMPONENT_BUILD)
endif()

target_include_directories(${PROJECT_NAME} PUBLIC "${X_PLAT_LIB_NAME_BASE_INCLUDE_DIR}")

# spdlog
target_include_directories(${PROJECT_NAME} PRIVATE "${SPDLOG_DIR}/include")
# zstd
target_include_directories(${PROJECT_NAME} PRIVATE "${ZSTD_WRAPPER_DIR}/lib")
# zlib
target_include_directories(${PROJECT_NAME} PRIVATE "${ZLIB_INCLUDE}")
target_include_directories(${PROJECT_NAME} PRIVATE "${ZCONF_INCLUDE}")
#
target_include_directories(${PROJECT_NAME} PUBLIC "${NLOHMANN_JSON_DIR}/include")

if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES 
        WIN32_EXECUTABLE TRUE
        )
endif()
if(APPLE AND NOT USE_X_PLAT_LIB_NAME_BASE_STATIC)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        FRAMEWORK TRUE
        FRAMEWORK_VERSION C
        XCODE_ATTRIBUTE_INSTALL_PATH @executable_path/../Frameworks
        )
    set(X_PLAT_LIB_NAME_BASE_INFO_PLIST_PATH "${X_PLAT_LIB_NAME_BASE_RES_DIR}/mac/x_plat_lib_name_base_info.plist")
    if(EXISTS "${X_PLAT_LIB_NAME_BASE_INFO_PLIST_PATH}") 
        set_target_properties(${PROJECT_NAME} PROPERTIES
            MACOSX_FRAMEWORK_INFO_PLIST "${X_PLAT_LIB_NAME_BASE_INFO_PLIST_PATH}"
            )
    endif()
endif()

if(NEED_MMKV_LIB)
    target_include_directories(${PROJECT_NAME}
        PRIVATE
        "${X_THIRD_PARTY_DIR}/MMKV/Core"
        )

    target_link_libraries(${PROJECT_NAME}
        PRIVATE
        mmkvcore
        )
    
    add_dependencies(${PROJECT_NAME}
        mmkvcore
        )
endif()

if(NEED_BOTAN_LIB)
    find_package(botan
        HINTS ${BOTAN_CMAKE_DIR}
        REQUIRED)

    get_target_property(LIB_BOTAN_RELEASE Botan::Botan-static LOCATION)
    get_target_property(LIB_BOTAN_RELEASE_INCLUDES Botan::Botan-static INTERFACE_INCLUDE_DIRECTORIES)
    if(USE_STATIC_LIBS)
        string(REPLACE win_static_x64_mt win_static_x64_mtd LIB_BOTAN_DEBUG ${LIB_BOTAN_RELEASE})
        string(REPLACE win_static_x64_mt win_static_x64_mtd LIB_BOTAN_DEBUG_INCLUDES ${LIB_BOTAN_RELEASE_INCLUDES})
    else()
        string(REPLACE win_static_x64_md win_static_x64_mdd LIB_BOTAN_DEBUG ${LIB_BOTAN_RELEASE})
        string(REPLACE win_static_x64_md win_static_x64_mdd LIB_BOTAN_DEBUG_INCLUDES ${LIB_BOTAN_RELEASE_INCLUDES})
    endif()
    message(STATUS "[${PROJECT_NAME}] LIB_BOTAN_RELEASE_INCLUDES: ${LIB_BOTAN_RELEASE_INCLUDES}")
    message(STATUS "[${PROJECT_NAME}] LIB_BOTAN_DEBUG_INCLUDES: ${LIB_BOTAN_DEBUG_INCLUDES}")
    message(STATUS "[${PROJECT_NAME}] LIB_BOTAN_RELEASE: ${LIB_BOTAN_RELEASE}")
    message(STATUS "[${PROJECT_NAME}] LIB_BOTAN_DEBUG: ${LIB_BOTAN_DEBUG}")

    set(LIB_BOTAN_LIBRARIES
        "$<$<NOT:$<CONFIG:DEBUG>>:${LIB_BOTAN_RELEASE}>"
        "$<$<CONFIG:DEBUG>:${LIB_BOTAN_DEBUG}>")

    set(LIB_BOTAN_INCLUDES
        "$<$<NOT:$<CONFIG:DEBUG>>:${LIB_BOTAN_RELEASE_INCLUDES}>"
        "$<$<CONFIG:DEBUG>:${LIB_BOTAN_DEBUG_INCLUDES}>")

    # 
    target_include_directories(${PROJECT_NAME}
        PRIVATE
        ${LIB_BOTAN_INCLUDES}
        )
    
    # set link libraries
    target_link_libraries(${PROJECT_NAME}
        PRIVATE
        ${LIB_BOTAN_LIBRARIES}
        )
endif()

# 
if(NEED_ZSTD_LIB)
    target_link_libraries(${PROJECT_NAME} PRIVATE libzstd_static)
endif()
if(NEED_ZLIB_LIB)
    target_link_libraries(${PROJECT_NAME} PRIVATE zlibstatic)
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES FOLDER "base")
