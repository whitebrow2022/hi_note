cmake_minimum_required(VERSION 3.27)

project(win_msg_app)

set(APP_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
file(GLOB_RECURSE APP_SOURCES
    ${APP_SRC_DIR}/*.h
    ${APP_SRC_DIR}/*.cc
    )
source_group(TREE ${APP_SRC_DIR} PREFIX "src" FILES ${APP_SOURCES})

add_executable(${PROJECT_NAME} ${APP_SOURCES})

if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE TRUE)
endif()
target_link_libraries(${PROJECT_NAME} PRIVATE win_uikit)
