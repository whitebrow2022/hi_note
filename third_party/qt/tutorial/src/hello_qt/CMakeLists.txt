cmake_minimum_required(VERSION 3.27)

project(hello_qt)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Separate multiple Projects and put them into folders which are on top-level.
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# How do I make CMake output into a 'bin' dir?
#   The correct variable to set is CMAKE_RUNTIME_OUTPUT_DIRECTORY.
#   We use the following in our root CMakeLists.txt:
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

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

# qt
message(STATUS "[${PROJECT_NAME}] CMAKE_PREFIX_PATH is ${CMAKE_PREFIX_PATH}")
find_package(QT NAMES Qt6 Qt5 COMPONENTS Widgets LinguistTools REQUIRED)
find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Widgets LinguistTools REQUIRED)
if(WIN32)
    if(QT_VERSION_MAJOR EQUAL 5)
        find_package(QT NAMES Qt6 Qt5 COMPONENTS WinExtras REQUIRED)
        find_package(Qt${QT_VERSION_MAJOR} COMPONENTS WinExtras REQUIRED)
    endif()
    if(QT_VERSION_MAJOR EQUAL 6)
        find_package(Qt6 COMPONENTS Core5Compat REQUIRED)
    endif()
endif()

set(HELLO_APP_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR})
file(GLOB_RECURSE HELLO_APP_SOURCES
    ${HELLO_APP_SRC_DIR}/*.h
    ${HELLO_APP_SRC_DIR}/*.cc
    )
if(NOT WIN32)
    # Removes items from the list that match the mode's pattern.
    # Removes the content of 'src/platform' folder.
    list(FILTER HELLO_APP_SOURCES EXCLUDE REGEX ".*_win.h")
    list(FILTER HELLO_APP_SOURCES EXCLUDE REGEX ".*_win.cc")
endif()
source_group(TREE ${HELLO_APP_SRC_DIR} PREFIX "src" FILES ${HELLO_APP_SOURCES})

add_executable(${PROJECT_NAME} ${HELLO_APP_SOURCES})
set_target_properties(${PROJECT_NAME} PROPERTIES 
   AUTOUIC ON
   AUTOMOC ON
   AUTORCC ON
)
target_link_libraries(${PROJECT_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Core)
target_link_libraries(${PROJECT_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_link_libraries(${PROJECT_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Network)
target_link_libraries(${PROJECT_NAME} PRIVATE spdlog_wrapper)
target_link_libraries(${PROJECT_NAME} PRIVATE qt_wrapper)
if(WIN32)
    if(QT_VERSION_MAJOR EQUAL 5)
        target_link_libraries(${PROJECT_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::WinExtras)
    endif()
    if(QT_VERSION_MAJOR EQUAL 6)
        target_link_libraries(${PROJECT_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Core5Compat)
    endif()
endif()

if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES 
       WIN32_EXECUTABLE TRUE
       )
    set_target_properties(${PROJECT_NAME} PROPERTIES 
        VS_DEBUGGER_ENVIRONMENT "PATH=%PATH%;${QT_MSVC_DIR}/bin;${QT_MSVC_DIR}/plugins;${QT_MSVC_DIR}/translations;${QT_MSVC_DIR}/resources"
        )
    if(REQUIRE_ADMINISTRATOR)
        target_link_options(${PROJECT_NAME}
            PRIVATE
            "/MANIFESTUAC:level='requireAdministrator'"
            "/MANIFESTUAC:uiAccess='false'"
        )
    endif()
    if(NOT USE_STATIC_LIBS)
        add_custom_command(TARGET ${PROJECT_NAME}
            POST_BUILD
        
            # Deploy the Qt Application
            COMMAND ${DEPLOYQT_EXECUTABLE} ${DEPLOYQT_ARGUMENTS} $<TARGET_FILE:${PROJECT_NAME}>
            )
    endif()
endif()

if(APPLE)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        MACOSX_BUNDLE TRUE
        XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "com.example.HelloProduct"
        )
    set(HELLO_INFO_PLIST_PATH "${HELLO_RES_DIR}/mac/hello_info.plist")
    if(EXISTS "${HELLO_INFO_PLIST_PATH}")
        message(STATUS "[${PROJECT_NAME}] ${HELLO_INFO_PLIST_PATH} exist")
        set_target_properties(${PROJECT_NAME} PROPERTIES
            MACOSX_BUNDLE_INFO_PLIST "${HELLO_INFO_PLIST_PATH}"
            )
    else()
        message(STATUS "[${PROJECT_NAME}] ${HELLO_INFO_PLIST_PATH} not exist")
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
    if (EXISTS ${QT_DEP_DIR})
        set(QT_FRAMEWORK_LIST
            "QtCore.framework"
            "QtWidgets.framework"
            "QtNetwork.framework"
            "QtGui.framework"
            "QtDBus.framework"
            "QtPrintSupport.framework"
            )
        foreach(QT_FRAMEWORK ${QT_FRAMEWORK_LIST})
            add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND rm -rf "${APP_BUNDLE_FRAMEWORKS_DIR}/${QT_FRAMEWORK}"
                COMMAND cp -R -f "${QT_DEP_DIR}/lib/${QT_FRAMEWORK}" "${APP_BUNDLE_FRAMEWORKS_DIR}"
                )
        endforeach()
        
        set(QT_PLUGINS_PLATFORMS_LIST
            "libqcocoa.dylib"
            "libqminimal.dylib"
            "libqoffscreen.dylib"
            )
        set(QT_PLUGINS_PLATFORMS_DIR "${QT_DEP_DIR}/plugins/platforms")
        foreach(QT_DYLIB ${QT_PLUGINS_PLATFORMS_LIST})
            add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy "${QT_PLUGINS_PLATFORMS_DIR}/${QT_DYLIB}" "${APP_BUNDLE_CONTENTS_DIR}/plugins/platforms/${QT_DYLIB}"
                )
        endforeach()
    
        set(QT_PLUGINS_STYLES_LIST
             "libqmacstyle.dylib"
             )
        set(QT_PLUGINS_STYLES_DIR "${QT_DEP_DIR}/plugins/styles")
        foreach(QT_DYLIB ${QT_PLUGINS_STYLES_LIST})
            add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy "${QT_PLUGINS_STYLES_DIR}/${QT_DYLIB}" "${APP_BUNDLE_CONTENTS_DIR}/plugins/styles/${QT_DYLIB}"
                )
        endforeach()
    
        ## Destination paths below are relative to ${CMAKE_INSTALL_PREFIX}
        install(TARGETS ${PROJECT_NAME} 
            BUNDLE DESTINATION . COMPONENT Runtime
            )
        ## Note Mac specific extension .app
        #set(APPS "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIG>/${project_name}.app")
        #
        ## Directories to look for dependencies
        #set(DIRS ${CMAKE_PREFIX_PATH})
        #install(CODE "include(BundleUtilities) 
        #  fixup_bundle(\"${APPS}\" \"\" \"${DIRS}\")")
        
        set(CPACK_GENERATOR "DRAGNDROP")
        include(CPack)
    endif()
endif()

if(NOT USE_STATIC_LIBS)
    add_custom_command(TARGET ${PROJECT_NAME}
        POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<IF:$<CONFIG:Debug>,${OPENSSL_CRYPTO_DEBUG_LIB},${OPENSSL_CRYPTO_RELEASE_LIB}>" "$(OUTDIR)"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<IF:$<CONFIG:Debug>,${OPENSSL_SSL_DEBUG_LIB},${OPENSSL_SSL_RELEASE_LIB}>" "$(OUTDIR)"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<IF:$<CONFIG:Debug>,${OPENSSL_CRYPTO_DEBUG_PDB},${OPENSSL_CRYPTO_RELEASE_PDB}>" "$(OUTDIR)"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<IF:$<CONFIG:Debug>,${OPENSSL_SSL_DEBUG_PDB},${OPENSSL_SSL_RELEASE_PDB}>" "$(OUTDIR)"
        
        COMMENT "Copying openssl dll if needed."
        )
endif()

if(WIN32)
    # Set this property in the same directory as a project() command call (e.g. in the top-level CMakeLists.txt file) to specify the default startup project for the corresponding solution file.
    set_property(DIRECTORY ${CMAKE_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES FOLDER "app")
