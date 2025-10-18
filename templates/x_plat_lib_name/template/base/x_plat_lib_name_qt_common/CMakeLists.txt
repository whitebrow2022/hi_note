cmake_minimum_required(VERSION 3.27)

project(x_plat_lib_name_qt_common)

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

# qt
find_package(QT NAMES Qt6 Qt5 COMPONENTS Core Network REQUIRED)
find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Core Network REQUIRED)
if(QT_VERSION_MAJOR EQUAL 6)
	find_package(Qt6 COMPONENTS Core Core5Compat REQUIRED)
endif()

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

set(X_PLAT_LIB_NAME_QT_COMMON_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
file(GLOB_RECURSE PUBLIC_HEADERS
    ${X_PLAT_LIB_NAME_QT_COMMON_INCLUDE_DIR}/*.h
    )
source_group(TREE ${X_PLAT_LIB_NAME_QT_COMMON_INCLUDE_DIR} PREFIX "Public API" FILES ${PUBLIC_HEADERS})

set(X_PLAT_LIB_NAME_QT_COMMON_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
file(GLOB_RECURSE X_PLAT_LIB_NAME_QT_COMMON_SOURCES
    ${X_PLAT_LIB_NAME_QT_COMMON_SRC_DIR}/*.h
    ${X_PLAT_LIB_NAME_QT_COMMON_SRC_DIR}/*.cc
    )
if(WIN32)
    # Removes items from the list that match the mode's pattern.
    # Removes the content of 'src/platform' folder.
    list(FILTER X_PLAT_LIB_NAME_QT_COMMON_SOURCES EXCLUDE REGEX ".*_unix.h")
    list(FILTER X_PLAT_LIB_NAME_QT_COMMON_SOURCES EXCLUDE REGEX ".*_unix.cc")
else()
    list(FILTER X_PLAT_LIB_NAME_QT_COMMON_SOURCES EXCLUDE REGEX ".*_win.h")
    list(FILTER X_PLAT_LIB_NAME_QT_COMMON_SOURCES EXCLUDE REGEX ".*_win.cc")
endif()
if(APPLE)
    file(GLOB_RECURSE app_mac_src ${CMAKE_CURRENT_SOURCE_DIR}/*.mm)
    list(APPEND X_PLAT_LIB_NAME_QT_COMMON_SOURCES ${app_mac_src})
endif()
if(USE_7ZPP)
    add_definitions(-DUSE_7ZPP)
else()
    list(FILTER X_PLAT_LIB_NAME_QT_COMMON_SOURCES EXCLUDE REGEX ".*_7zpp_impl.h")
    list(FILTER X_PLAT_LIB_NAME_QT_COMMON_SOURCES EXCLUDE REGEX ".*_7zpp_impl.cc")
endif()
source_group(TREE ${X_PLAT_LIB_NAME_QT_COMMON_SRC_DIR} PREFIX "src" FILES ${X_PLAT_LIB_NAME_QT_COMMON_SOURCES})

set(X_PLAT_LIB_NAME_QT_COMMON_RES_DIR "${CMAKE_CURRENT_SOURCE_DIR}/res")
if(USE_X_PLAT_LIB_NAME_QT_COMMON_STATIC)
    add_library(${PROJECT_NAME} STATIC ${X_PLAT_LIB_NAME_QT_COMMON_SOURCES} ${PUBLIC_HEADERS})
else()
    set(PLAT_DEPS_SOURCES)
    if(WIN32)
        set(PLAT_DEPS_SOURCES)    
        set(VERSION_RC_PATH "${X_PLAT_LIB_NAME_QT_COMMON_RES_DIR}/win/x_plat_lib_name_qt_common_version.rc")
        if(EXISTS "${VERSION_RC_PATH}")
            list(APPEND PLAT_DEPS_SOURCES ${VERSION_RC_PATH})
        endif()
    endif()
    add_library(${PROJECT_NAME} SHARED ${X_PLAT_LIB_NAME_QT_COMMON_SOURCES} ${PUBLIC_HEADERS} ${PLAT_DEPS_SOURCES})
    target_compile_definitions(${PROJECT_NAME} PRIVATE X_PLAT_LIB_NAME_QT_COMMON_IMPLEMENTATION)
    target_compile_definitions(${PROJECT_NAME} PUBLIC X_PLAT_LIB_NAME_QT_COMMON_COMPONENT_BUILD)
endif()

target_include_directories(${PROJECT_NAME} PUBLIC "${X_PLAT_LIB_NAME_QT_COMMON_INCLUDE_DIR}")

if(QT_VERSION_MAJOR EQUAL 6)
    target_include_directories(${PROJECT_NAME} PRIVATE 
        ${Qt6Core_PRIVATE_INCLUDE_DIRS} 
    )
else() 
    target_include_directories(${PROJECT_NAME} PRIVATE 
        ${Qt5Core_PRIVATE_INCLUDE_DIRS} 
    )
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES 
    AUTOUIC ON
    AUTOMOC ON
    AUTORCC ON
)

target_link_libraries(${PROJECT_NAME} PRIVATE x_plat_lib_name_base)

target_link_libraries(${PROJECT_NAME} PRIVATE QuaZip)
#target_link_directories(${PROJECT_NAME} PRIVATE ${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/$<CONFIG>)
#target_link_libraries(${PROJECT_NAME} PRIVATE zlibstatic)
#target_link_libraries(${PROJECT_NAME} PRIVATE bzip2)

if(TARGET 7zpp)
    target_link_libraries(${PROJECT_NAME} PRIVATE "7zpp")
endif()

add_dependencies(${PROJECT_NAME} zip7_wrapper)
add_dependencies(${PROJECT_NAME} 7z_console)
target_include_directories(${PROJECT_NAME} PRIVATE "${ZIP7_WRAPPER_DIR}/include")
if(USE_X_PLAT_LIB_NAME_QT_COMMON_STATIC)
    target_link_libraries(${PROJECT_NAME} PUBLIC "zip7_wrapper")
else()
    target_link_libraries(${PROJECT_NAME} PRIVATE "zip7_wrapper")
endif()

if(USE_X_PLAT_LIB_NAME_QT_COMMON_STATIC)
    target_link_libraries(${PROJECT_NAME} PUBLIC Qt${QT_VERSION_MAJOR}::Core Qt${QT_VERSION_MAJOR}::Network)
    if(QT_VERSION_MAJOR EQUAL 6)
        target_link_libraries(${PROJECT_NAME} PUBLIC Qt${QT_VERSION_MAJOR}::Core5Compat)
    endif()
else()
    target_link_libraries(${PROJECT_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Core Qt${QT_VERSION_MAJOR}::Network)
    if(QT_VERSION_MAJOR EQUAL 6)
        target_link_libraries(${PROJECT_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Core5Compat)
    endif()
endif()

if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES 
        WIN32_EXECUTABLE TRUE
        )
    if(NOT USE_X_PLAT_LIB_NAME_QT_COMMON_STATIC)
        add_custom_command(TARGET ${PROJECT_NAME}
            POST_BUILD
        
            # Deploy the Qt Application
            COMMAND ${DEPLOYQT_EXECUTABLE} ${DEPLOYQT_ARGUMENTS} $<TARGET_FILE:${PROJECT_NAME}>
            )
    endif()
endif()
if(APPLE AND NOT USE_X_PLAT_LIB_NAME_QT_COMMON_STATIC)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        FRAMEWORK TRUE
        FRAMEWORK_VERSION C
        XCODE_ATTRIBUTE_INSTALL_PATH @executable_path/../Frameworks
        )
    set(X_PLAT_LIB_NAME_QT_COMMON_INFO_PLIST_PATH "${X_PLAT_LIB_NAME_QT_COMMON_RES_DIR}/mac/x_plat_lib_name_qt_common_info.plist")
    if(EXISTS "${X_PLAT_LIB_NAME_QT_COMMON_INFO_PLIST_PATH}") 
        set_target_properties(${PROJECT_NAME} PROPERTIES
            MACOSX_FRAMEWORK_INFO_PLIST "${X_PLAT_LIB_NAME_QT_COMMON_INFO_PLIST_PATH}"
            )
    endif()
endif()
if(APPLE)
    target_include_directories(${PROJECT_NAME} PRIVATE ${FORKFD_WRAPPER_DIR})
    target_link_libraries(${PROJECT_NAME} PRIVATE forkfd)
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES FOLDER "base")
