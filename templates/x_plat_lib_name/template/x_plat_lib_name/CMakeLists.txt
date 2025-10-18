cmake_minimum_required(VERSION 3.27)

project(x_plat_lib_name)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 17)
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

set(X_PLAT_LIB_NAME_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
file(GLOB_RECURSE PUBLIC_HEADERS
    ${X_PLAT_LIB_NAME_INCLUDE_DIR}/*.h
    )
source_group(TREE ${X_PLAT_LIB_NAME_INCLUDE_DIR} PREFIX "Public API" FILES ${PUBLIC_HEADERS})

set(X_PLAT_LIB_NAME_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
file(GLOB_RECURSE X_PLAT_LIB_NAME_SOURCES
    ${X_PLAT_LIB_NAME_SRC_DIR}/*.h
    ${X_PLAT_LIB_NAME_SRC_DIR}/*.cc
    )
source_group(TREE ${X_PLAT_LIB_NAME_SRC_DIR} PREFIX "src" FILES ${X_PLAT_LIB_NAME_SOURCES})

set(X_PLAT_LIB_NAME_RES_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../res")
if(USE_X_PLAT_LIB_NAME_STATIC)
    add_library(${PROJECT_NAME} STATIC ${X_PLAT_LIB_NAME_SOURCES} ${PUBLIC_HEADERS})
else()
    set(PLAT_DEPS_SOURCES)
    if(WIN32)
        set(PLAT_DEPS_SOURCES)    
        set(VERSION_RC_PATH "${X_PLAT_LIB_NAME_RES_DIR}/win/x_plat_lib_name_version.rc")
        if(EXISTS "${VERSION_RC_PATH}")
            list(APPEND PLAT_DEPS_SOURCES ${VERSION_RC_PATH})
        endif()
    endif()
    add_library(${PROJECT_NAME} SHARED ${X_PLAT_LIB_NAME_SOURCES} ${PUBLIC_HEADERS} ${PLAT_DEPS_SOURCES})
    target_compile_definitions(${PROJECT_NAME} PUBLIC X_PLAT_LIB_NAME_COMPONENT_BUILD)
    target_compile_definitions(${PROJECT_NAME} PRIVATE X_PLAT_LIB_NAME_IMPLEMENTATION)
endif()
target_include_directories(${PROJECT_NAME} PUBLIC "${X_PLAT_LIB_NAME_INCLUDE_DIR}")

if("${PROJECT_NAME}" STREQUAL x_plat_lib_name_base)
    MESSAGE(STATUS "This is x_plat_lib_name_base product.")
elseif(TARGET x_plat_lib_name_base)
    add_dependencies(${PROJECT_NAME} x_plat_lib_name_base)
    if(USE_X_PLAT_LIB_NAME_STATIC)
        target_link_libraries(${PROJECT_NAME} PUBLIC x_plat_lib_name_base)
    else()
        target_link_libraries(${PROJECT_NAME} PRIVATE x_plat_lib_name_base)
    endif()
else()
    message("${PROJECT_NAME}: target 'x_plat_lib_name_base' does not exist.")
endif()

if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES 
        WIN32_EXECUTABLE TRUE
        )
endif()
if(APPLE AND NOT USE_X_PLAT_LIB_NAME_STATIC)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        FRAMEWORK TRUE
        FRAMEWORK_VERSION C
        XCODE_ATTRIBUTE_INSTALL_PATH @executable_path/../Frameworks
        )
    set(X_PLAT_LIB_NAME_INFO_PLIST_PATH "${X_PLAT_LIB_NAME_RES_DIR}/mac/x_plat_lib_name_info.plist")
    if(EXISTS "${X_PLAT_LIB_NAME_INFO_PLIST_PATH}") 
        set_target_properties(${PROJECT_NAME} PROPERTIES
            MACOSX_FRAMEWORK_INFO_PLIST "${X_PLAT_LIB_NAME_INFO_PLIST_PATH}"
            )
    endif()
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES FOLDER "apps")
