cmake_minimum_required(VERSION 3.27)

project(zip7_console)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_definitions(-DZ7_EXTERNAL_CODECS)

set(ZIP_WRAPPER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../zip7_wrapper")
include_directories(${ZIP_WRAPPER_DIR}/include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../../third_party/spdlog/spdlog/include)

set(ZIP_CONSOLE_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR})
file(GLOB_RECURSE ZIP_CONSOLE_SOURCES
    ${ZIP_CONSOLE_SRC_DIR}/*.h
    ${ZIP_CONSOLE_SRC_DIR}/*.cc
    )
source_group(TREE ${ZIP_CONSOLE_SRC_DIR} PREFIX "zip7_console" FILES ${ZIP_CONSOLE_SOURCES})

add_executable(${PROJECT_NAME} ${ZIP_CONSOLE_SOURCES})
target_link_libraries(${PROJECT_NAME} PRIVATE zip7_wrapper)
add_dependencies(${PROJECT_NAME} zip7_wrapper)
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES 
        WIN32_EXECUTABLE FALSE
        )
    set_target_properties(${PROJECT_NAME} PROPERTIES 
        VS_DEBUGGER_ENVIRONMENT "PATH=%PATH%"
        )

    set(ZIP_RELATIVE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../third_party/qt/qt5.15.17/static/qt-everywhere-opensource-src-5.15.17.zip")
    file(REAL_PATH "${ZIP_RELATIVE_PATH}" ZIP_REAL_PATH)
    target_compile_definitions(${PROJECT_NAME} PRIVATE -DZIP_FULL_PATH="${ZIP_REAL_PATH}")
    if(REQUIRE_ADMINISTRATOR)
        target_link_options(${PROJECT_NAME}
            PRIVATE
            "/MANIFESTUAC:level='requireAdministrator'"
            "/MANIFESTUAC:uiAccess='false'"
        )
    endif()
endif()
if(WIN32)
    # Set this property in the same directory as a project() command call (e.g. in the top-level CMakeLists.txt file) to specify the default startup project for the corresponding solution file.
    set_property(DIRECTORY ${CMAKE_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
endif()
