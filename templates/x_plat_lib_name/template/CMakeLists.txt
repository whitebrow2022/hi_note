cmake_minimum_required(VERSION 3.27)

project(x_plat_lib_name_product)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Check if CMAKE_CONFIGURATION_TYPES is defined
if(DEFINED CMAKE_CONFIGURATION_TYPES)
    message(STATUS "[${PROJECT_NAME}] CMAKE_CONFIGURATION_TYPES is defined: ${CMAKE_CONFIGURATION_TYPES}")
else()
    message(STATUS "[${PROJECT_NAME}] CMAKE_CONFIGURATION_TYPES is not defined.")
endif()

set(CMAKE_CONFIGURATION_TYPES Debug Release)

# Separate multiple Projects and put them into folders which are on top-level.
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# How do I make CMake output into a 'bin' dir?
#   The correct variable to set is CMAKE_RUNTIME_OUTPUT_DIRECTORY.
#   We use the following in our root CMakeLists.txt:
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

option(USE_X_PLAT_LIB_NAME_BASE_STATIC "Use x_plat_lib_name_base by static library." OFF)
option(USE_X_PLAT_LIB_NAME_STATIC "Use x_plat_lib_name by static library." OFF)
option(USE_X_PLAT_LIB_NAME_UI_STATIC "Use x_plat_lib_name_ui by static library." OFF)

# fix cpack zlib error
set(SKIP_INSTALL_ALL ON)

# openssl dir
set(THIRD_PARTY_OPENSSL_DIR "${QT_OPENSSL_DIR}")
message(STATUS "[${PROJECT_NAME}] QT_OPENSSL_DIR is ${QT_OPENSSL_DIR}")
set(OPENSSL_ROOT_DIR "${THIRD_PARTY_OPENSSL_DIR}")

set(OPENSSL_INCLUDE_DIR "${THIRD_PARTY_OPENSSL_DIR}/include")
set(OPENSSL_LIB_DIR "${THIRD_PARTY_OPENSSL_DIR}/lib")
set(OPENSSL_BIN_DIR "${THIRD_PARTY_OPENSSL_DIR}/bin")

if(EXISTS "${OPENSSL_INCLUDE_DIR}/openssl/ssl.h")
    set(OPENSSL_AVAILABLE ON)
    message(STATUS "[${PROJECT_NAME}] THIRD_PARTY_OPENSSL_DIR is ${THIRD_PARTY_OPENSSL_DIR}")
else()
    set(OPENSSL_AVAILABLE OFF)
    message(STATUS "[${PROJECT_NAME}] THIRD_PARTY_OPENSSL_DIR not exist, openssl not available")
endif()
if(NOT USE_OPENSSL)
    message(STATUS "[${PROJECT_NAME}] do not use openssl")
    set(OPENSSL_AVAILABLE OFF)
endif()

#
message(STATUS "${PROJECT_NAME} CMAKE_PREFIX_PATH is ${CMAKE_PREFIX_PATH}")
find_package(QT NAMES Qt6 Qt5 COMPONENTS Widgets LinguistTools REQUIRED)
find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Widgets LinguistTools REQUIRED)
# find qt deploy tool
get_target_property(_qmake_executable Qt${QT_VERSION_MAJOR}::qmake IMPORTED_LOCATION)
get_filename_component(_qt_bin_dir "${_qmake_executable}" DIRECTORY)
find_program(DEPLOYQT_EXECUTABLE windeployqt HINTS "${_qt_bin_dir}")
set(DEPLOYQT_ARGUMENTS
  --pdb
  --no-svg
  --no-angle
  --no-opengl-sw
  --no-translations
  --no-compiler-runtime
)
if(QT_VERSION_MAJOR EQUAL 6)
    set(DEPLOYQT_ARGUMENTS
      --pdb
      --no-svg
      --no-opengl-sw
      --no-translations
      --no-compiler-runtime
    )
endif()

if(USE_STATIC_LIBS)
    set(USE_X_PLAT_LIB_NAME_BASE_STATIC ON)

    # use static link
    if(WIN32)
        set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    endif()
endif()

if(USE_X_PLAT_LIB_NAME_BASE_STATIC)
    set(USE_X_PLAT_LIB_NAME_STATIC ON)
    set(USE_X_PLAT_LIB_NAME_WIN_UIKIT_STATIC ON)
    set(USE_X_PLAT_LIB_NAME_QT_COMMON_STATIC ON)
endif()
if(USE_X_PLAT_LIB_NAME_QT_COMMON_STATIC)
    set(USE_X_PLAT_LIB_NAME_UI_STATIC ON)
endif()
if(USE_X_PLAT_LIB_NAME_STATIC)
    set(USE_X_PLAT_LIB_NAME_UI_STATIC ON)
endif()

if(NOT USE_X_PLAT_LIB_NAME_BASE_STATIC)
    add_definitions(-DX_BASE_COMPONENT_BUILD)
endif()
if(NOT USE_X_PLAT_LIB_NAME_QT_COMMON_STATIC)
    add_definitions(-DX_QT_COMMON_COMPONENT_BUILD)  
endif()
if(NOT USE_X_PLAT_LIB_NAME_STATIC)
    add_definitions(-DX_PLAT_LIB_NAME_COMPONENT_BUILD)  
endif()
if(NOT USE_X_PLAT_LIB_NAME_UI_STATIC)
    add_definitions(-DX_PLAT_LIB_NAME_UI_COMPONENT_BUILD)  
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

set(BASE_GROUP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/base")
set(BASE_FUNCTION_MODULE_PATH "${BASE_GROUP_DIR}/cmake/base_function.cmake")
include(${BASE_FUNCTION_MODULE_PATH})
if(EXISTS "${BASE_GROUP_DIR}/CMakeLists.txt")
    add_subdirectory("${BASE_GROUP_DIR}" "base")
else()
    message(FATAL_ERROR "[${PROJECT_NAME}] ${BASE_GROUP_DIR}/CMakeLists.txt not exist")
endif()

if(WIN32)
    # add compiler options
    add_compile_options(/W4 /WX)
endif()

# base
set(X_PLAT_LIB_NAME_BASE_DIR "${BASE_GROUP_DIR}/x_plat_lib_name_base")
include_directories(${X_PLAT_LIB_NAME_BASE_DIR}/include)

#
if(WIN32)
    set(X_PLAT_LIB_NAME_WIN_UIKIT_DIR "${BASE_GROUP_DIR}/x_plat_lib_name_win_uikit")
    include_directories(${X_PLAT_LIB_NAME_WIN_UIKIT_DIR}/include)
endif()

# qt_common
set(X_PLAT_LIB_NAME_QT_COMMON_DIR "${BASE_GROUP_DIR}/x_plat_lib_name_qt_common")
include_directories(${X_PLAT_LIB_NAME_QT_COMMON_DIR}/include)

# proto
set(X_PLAT_LIB_NAME_PROTO_DIR "${BASE_GROUP_DIR}/x_plat_lib_name_proto")
include_directories(${X_PLAT_LIB_NAME_PROTO_DIR}/include)

add_subdirectory(x_plat_lib_name)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/x_plat_lib_name/include)

file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../third_party" THIRD_PARTY_DIR)
set(IMGUI_DIR "${THIRD_PARTY_DIR}/imgui/imgui")
if(EXISTS "${IMGUI_DIR}/CMakeLists.txt")
    add_subdirectory(${IMGUI_DIR} "imgui")
    if(TARGET imgui_lib)
        set_target_properties(imgui_lib PROPERTIES FOLDER "third_party/imgui")
    endif()
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/x_plat_lib_name_app/CMakeLists.txt")
    message(STATUS "${PROJECT_NAME} hit x_plat_lib_name_app")
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/x_plat_lib_name_ui/CMakeLists.txt")
        add_subdirectory(x_plat_lib_name_ui)
    endif()
    add_subdirectory(x_plat_lib_name_app)
else()
    message(STATUS "${PROJECT_NAME} hit x_plat_lib_name_qt_app")
    add_subdirectory(x_plat_lib_name_qt_ui)
    add_subdirectory(x_plat_lib_name_qt_app)
    if(WIN32)
        add_subdirectory(x_plat_lib_name_mfc_app)
    endif()
    add_subdirectory(x_plat_lib_name_imgui_app)
endif()
