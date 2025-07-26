cmake_minimum_required(VERSION 3.27)

project(7z_console)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_definitions(-DZ7_EXTERNAL_CODECS)

set(ZIP_WRAPPER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../7z_wrapper")
include_directories(${ZIP_WRAPPER_DIR})

set(ZIP_CONSOLE_SRC 
   MainAr.cpp
   )
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} PREFIX "7z_console" FILES ${ZIP_CONSOLE_SRC})

add_executable(${PROJECT_NAME} ${ZIP_CONSOLE_SRC})
target_link_libraries(${PROJECT_NAME} PRIVATE 7z_wrapper)
add_dependencies(${PROJECT_NAME} 7z_wrapper)
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES 
        WIN32_EXECUTABLE FALSE
        )
    set_target_properties(${PROJECT_NAME} PROPERTIES 
        VS_DEBUGGER_ENVIRONMENT "PATH=%PATH%"
        )
    #set(ZIP_OUTPUT_NAME "7z")
    #set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "${ZIP_OUTPUT_NAME}")
    #set(ZIP_PDB_OUTPUT_NAME "${PROJECT_NAME}")
    #set_target_properties(${PROJECT_NAME} PROPERTIES COMPILE_PDB_NAME "${ZIP_PDB_OUTPUT_NAME}")

    set(ZIP_RELATIVE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../qt/qt5.15.17/static/qt-everywhere-opensource-src-5.15.17.zip")
    file(REAL_PATH "${ZIP_RELATIVE_PATH}" ZIP_REAL_PATH)
    message(STATUS "[${PROJECT_NAME}] Zip Real Path: ${ZIP_REAL_PATH}")
    set_target_properties(${PROJECT_NAME} PROPERTIES
        VS_DEBUGGER_COMMAND_ARGUMENTS "x \"${ZIP_REAL_PATH}\" -otmp -aoa -bsp1"
    )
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
