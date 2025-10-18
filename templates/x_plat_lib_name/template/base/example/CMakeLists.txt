cmake_minimum_required(VERSION 3.27)

project(base_app)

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

# Separate multiple Projects and put them into folders which are on top-level.
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# How do I make CMake output into a 'bin' dir?
#   The correct variable to set is CMAKE_RUNTIME_OUTPUT_DIRECTORY.
#   We use the following in our root CMakeLists.txt:
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

option(USE_X_PLAT_LIB_NAME_BASE_STATIC "Use x_plat_lib_name_base by static library." OFF)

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
    # https://learn.microsoft.com/zh-cn/windows/win32/fileio/maximum-file-path-limitation?tabs=registry
    # HKEY_LOCAL_MACHINE\SYSTEM\CurrentControlSet\Control\FileSystem
    # longPathAware
  
    # add linker options
    add_link_options(/DEBUG)
endif()
if(APPLE)
    # set(CMAKE_XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY "")
endif()
if(APPLE)
    set(CMAKE_XCODE_GENERATE_SCHEME TRUE)
endif()

if(WIN32)
    # add compiler options
    add_compile_options(/W4 /WX)
endif()

if(WIN32)
    set(SRC_ZIP_DIR "${CMAKE_SOURCE_DIR}/../../../../../tools/7z")
    set(SRC_ZIP_EXE "${SRC_ZIP_DIR}/7z.exe")
    set(SRC_ZIP_DLL "${SRC_ZIP_DIR}/7z.dll")
    set(DEST_DIR "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/debug")
    
    file(MAKE_DIRECTORY ${DEST_DIR})
    file(COPY ${SRC_ZIP_EXE} DESTINATION ${DEST_DIR})
    file(COPY ${SRC_ZIP_DLL} DESTINATION ${DEST_DIR})

    set(SRC_ZIP_CODE_DIR "${CMAKE_SOURCE_DIR}/../../../../../third_party/7zip/7zip")
    set(SRC_ZIP_DLL "${SRC_ZIP_CODE_DIR}/CPP/7zip/Bundles/Format7zF/x64/7z.dll")
    if(EXISTS "${SRC_ZIP_DLL}")
        file(COPY ${SRC_ZIP_DLL} DESTINATION ${DEST_DIR})
    endif()
endif()

if(USE_X_PLAT_LIB_NAME_BASE_STATIC)
    set(USE_X_PLAT_LIB_NAME_QT_COMMON_STATIC ON)
    set(USE_X_PLAT_LIB_NAME_WIN_UIKIT_STATIC ON)
endif()

#
message(STATUS "${PROJECT_NAME} CMAKE_PREFIX_PATH is ${CMAKE_PREFIX_PATH}")
find_package(QT NAMES Qt6 Qt5 COMPONENTS Widgets Network LinguistTools REQUIRED)
find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Widgets Network LinguistTools REQUIRED)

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

# fix: qInfo qInstallMessageHandler release build no callback
add_definitions(-DQT_MESSAGELOGCONTEXT)

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/.." "base")

# 
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../x_plat_lib_name_base/include)

# 
file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../../../third_party" THIRD_PARTY_DIR)

#
add_subdirectory(console_app)
add_subdirectory(qt_app)
if(USE_THRID_APP)
    add_dependencies(qt_app minigzip)
endif()

set(IMGUI_DIR "${THIRD_PARTY_DIR}/imgui/imgui")
if(EXISTS "${IMGUI_DIR}/CMakeLists.txt")
    add_subdirectory(${IMGUI_DIR} "imgui")
    if(TARGET imgui_lib)
        set_target_properties(imgui_lib PROPERTIES FOLDER "third_party/imgui")
    endif()
endif()
add_subdirectory(imgui_app)
