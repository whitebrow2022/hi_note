cmake_minimum_required(VERSION 3.27)

project(qt_app)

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

if(USE_X_PLAT_LIB_NAME_BASE_STATIC)
    add_definitions(-DUSE_X_PLAT_LIB_NAME_BASE_STATIC=1)
endif()
if(USE_X_PLAT_LIB_NAME_QT_COMMON_STATIC)
    add_definitions(-DUSE_X_PLAT_LIB_NAME_QT_COMMON_STATIC=1)
endif()

# 
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../x_plat_lib_name_base/include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../x_plat_lib_name_qt_common/include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../x_plat_lib_name_proto/include)
if(WIN32)
    include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../x_plat_lib_name_win_uikit/include)
endif()
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# openssl
if(OPENSSL_AVAILABLE)
    include_directories(${OPENSSL_INCLUDE_DIR})
    link_directories(${OPENSSL_LIB_DIR})
    add_definitions(-DOPENSSL_AVAILABLE=1)
else()
    add_definitions(-DOPENSSL_AVAILABLE=0)
endif()

set(X_PLAT_LIB_NAME_BASE_APP_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR})
file(GLOB_RECURSE X_PLAT_LIB_NAME_BASE_APP_SOURCES
    ${X_PLAT_LIB_NAME_BASE_APP_SRC_DIR}/*.h
    ${X_PLAT_LIB_NAME_BASE_APP_SRC_DIR}/*.cc
    )
if(NOT WIN32)
    # Removes items from the list that match the mode's pattern.
    # Removes the content of 'src/platform' folder.
    list(FILTER X_PLAT_LIB_NAME_BASE_APP_SOURCES EXCLUDE REGEX ".*_win.h")
    list(FILTER X_PLAT_LIB_NAME_BASE_APP_SOURCES EXCLUDE REGEX ".*_win.cc")
endif()
source_group(TREE ${X_PLAT_LIB_NAME_BASE_APP_SRC_DIR} PREFIX "app" FILES ${X_PLAT_LIB_NAME_BASE_APP_SOURCES})

file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../res" X_PLAT_LIB_NAME_BASE_APP_RES_DIR)
set(PLAT_DEPS_SOURCES)
if(WIN32)
    set(APP_ICON_VERSION_RC_PATH "${X_PLAT_LIB_NAME_BASE_APP_RES_DIR}/win/exe.rc")
    if(EXISTS "${APP_ICON_VERSION_RC_PATH}")
        list(APPEND PLAT_DEPS_SOURCES ${APP_ICON_VERSION_RC_PATH})
    else()
        set(APP_ICON_RC_PATH "${X_PLAT_LIB_NAME_BASE_APP_RES_DIR}/win/x_plat_lib_name_base_app_icon.rc")
        if(EXISTS "${APP_ICON_RC_PATH}")
            list(APPEND PLAT_DEPS_SOURCES ${APP_ICON_RC_PATH})
        endif()
        set(APP_VERSION_RC_PATH "${X_PLAT_LIB_NAME_BASE_APP_RES_DIR}/win/x_plat_lib_name_base_app_version.rc")
        if(EXISTS "${APP_VERSION_RC_PATH}")
            list(APPEND PLAT_DEPS_SOURCES ${APP_VERSION_RC_PATH})
        endif()
    endif()
    set(APP_ICON_QRC_PATH "${X_PLAT_LIB_NAME_BASE_APP_RES_DIR}/win/x_plat_lib_name_base_app_logo.qrc")
    if(EXISTS "${APP_ICON_QRC_PATH}")
        add_definitions(-DHAVE_WINDOWS_ICO)
        list(APPEND PLAT_DEPS_SOURCES ${APP_ICON_QRC_PATH})
    endif()
endif()
if(APPLE)
    set(APP_ICNS_PATH "${X_PLAT_LIB_NAME_BASE_APP_RES_DIR}/mac/x_plat_lib_name_base_app_logo.icns")
    if(EXISTS "${APP_ICNS_PATH}")
        list(APPEND PLAT_DEPS_SOURCES ${APP_ICNS_PATH})
        set_source_files_properties("${APP_ICNS_PATH}" PROPERTIES MACOSX_PACKAGE_LOCATION "Resources")
    endif()
endif()
set(UI_QRC_PATH "${X_PLAT_LIB_NAME_BASE_APP_RES_DIR}/x_plat_lib_name_base_app.qrc")
if(EXISTS "${UI_QRC_PATH}")
    message(STATUS "[${PROJECT_NAME}] ${UI_QRC_PATH} exist")
    list(APPEND PLAT_DEPS_SOURCES ${UI_QRC_PATH})
endif()
set(UI_QM_QRC_PATH "${X_PLAT_LIB_NAME_BASE_APP_RES_DIR}/x_plat_lib_name_base_app_qm.qrc")
if(EXISTS "${UI_QM_QRC_PATH}")
    message(STATUS "[${PROJECT_NAME}] ${UI_QM_QRC_PATH} exist")
    list(APPEND PLAT_DEPS_SOURCES ${UI_QM_QRC_PATH})
endif()

message(STATUS "[${PROJECT_NAME}] rc res: ${PLAT_DEPS_SOURCES}")
# add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../.." "base")
add_executable(${PROJECT_NAME} ${X_PLAT_LIB_NAME_BASE_APP_SOURCES} ${PLAT_DEPS_SOURCES})
set_target_properties(${PROJECT_NAME} PROPERTIES 
   AUTOUIC ON
   AUTOMOC ON
   AUTORCC ON
)
target_link_libraries(${PROJECT_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Core)
target_link_libraries(${PROJECT_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_link_libraries(${PROJECT_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Network)
if(WIN32)
    if(QT_VERSION_MAJOR EQUAL 5)
        target_link_libraries(${PROJECT_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::WinExtras)
    endif()
    if(QT_VERSION_MAJOR EQUAL 6)
        target_link_libraries(${PROJECT_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Core5Compat)
        if(USE_STATIC_LIBS)
            target_link_libraries(${PROJECT_NAME} PRIVATE Synchronization)
        endif()
    endif()
endif()

add_dependencies(${PROJECT_NAME} x_plat_lib_name_base)

target_link_libraries(${PROJECT_NAME} PRIVATE x_plat_lib_name_base)
target_link_libraries(${PROJECT_NAME} PRIVATE x_plat_lib_name_qt_common)
target_link_libraries(${PROJECT_NAME} PRIVATE x_plat_lib_name_proto)
if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE x_plat_lib_name_win_uikit)
endif()

if(WIN32)
    if(OPENSSL_AVAILABLE)
        target_link_libraries(${PROJECT_NAME} PRIVATE "libcrypto$<$<CONFIG:Debug>:d>" "libssl$<$<CONFIG:Debug>:d>")
        target_link_libraries(${PROJECT_NAME} PRIVATE Ws2_32 Crypt32)
    endif()
    set_target_properties(${PROJECT_NAME} PROPERTIES 
       WIN32_EXECUTABLE TRUE
       )
    # set_target_properties(${PROJECT_NAME} PROPERTIES 
    #    VS_DEBUGGER_ENVIRONMENT "PATH=%PATH%;${QT_MSVC_DIR}/bin;${QT_MSVC_DIR}/plugins;${QT_MSVC_DIR}/translations;${QT_MSVC_DIR}/resources;${QT_OPENSSL_DIR}/bin"
    #    )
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
    set(APP_BIN_DIR "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIG>")
    set(DEP_OPENSSL_BIN_LIBS
        libssl-1_1-x64
        libcrypto-1_1-x64
        )
    # if(QT_VERSION_MAJOR EQUAL 5)
    #     list(APPEND DEP_BIN_LIBS "Qt5WinExtras")
    # endif()
    if(NOT USE_STATIC_LIBS)
        foreach(lib_name ${DEP_OPENSSL_BIN_LIBS})
            add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD 
                COMMAND ${CMAKE_COMMAND} -E copy ${OPENSSL_BIN_DIR}/$<CONFIG>/${lib_name}.dll "${APP_BIN_DIR}/${lib_name}.dll"
                COMMAND ${CMAKE_COMMAND} -E copy ${OPENSSL_BIN_DIR}/$<CONFIG>/${lib_name}.pdb "${APP_BIN_DIR}/${lib_name}.pdb"
                )
        endforeach()
    endif()

    ## installer
    set(CPACK_NSIS_MUI_FINISHPAGE_RUN "${PROJECT_NAME}")
    string(TIMESTAMP CURRENT_YEAR "%Y")
    set(CPACK_PACKAGE_NAME "${PROJECT_NAME}")
    set(CPACK_PACKAGE_DESCRIPTION "${CPACK_PACKAGE_NAME} Installer.")
    set(CPACK_PACKAGE_VENDOR "XPlatLibName")
    set(CPACK_PACKAGE_COPYRIGHT "Copyright © ${CURRENT_YEAR} XPlatLibName. All rights reserved.")
    set(CPACK_NSIS_DEFINES 
        "${CPACK_NSIS_DEFINES}
        VIProductVersion ${CUSTOM_PRODUCT_VERSION}
        VIFileVersion ${CUSTOM_PRODUCT_VERSION}
        VIAddVersionKey /LANG=0 \\\"ProductName\\\" \\\"${CPACK_PACKAGE_NAME} Installer\\\"
        VIAddVersionKey /LANG=0 \\\"ProductVersion\\\" \\\"${CUSTOM_PRODUCT_VERSION}\\\"
        VIAddVersionKey /LANG=0 \\\"Comments\\\" \\\"${CPACK_PACKAGE_DESCRIPTION}\\\"
        VIAddVersionKey /LANG=0 \\\"CompanyName\\\" \\\"${CPACK_PACKAGE_VENDOR}\\\"
        VIAddVersionKey /LANG=0 \\\"LegalCopyright\\\" \\\"${CPACK_PACKAGE_COPYRIGHT}\\\"
        VIAddVersionKey /LANG=0 \\\"FileDescription\\\" \\\"${CPACK_PACKAGE_NAME} Installer\\\"
        VIAddVersionKey /LANG=0 \\\"FileVersion\\\" \\\"${CUSTOM_PRODUCT_VERSION}\\\"
        ")
    set(CMAKE_INSTALL_SYSTEM_RUNTIME_DESTINATION ".")
    set(CPACK_PACKAGE_VERSION "${CUSTOM_PRODUCT_VERSION}")
    include(InstallRequiredSystemLibraries)
    set(CPACK_CREATE_DESKTOP_LINKS "${PROJECT_NAME}")
    set(CPACK_PACKAGE_INSTALL_DIRECTORY "${PROJECT_NAME}")
    set(CPACK_NSIS_MODIFY_PATH ON)
    set(CPACK_NSIS_IGNORE_LICENSE_PAGE ON)
    set(CPACK_NSIS_INSTALLED_ICON_NAME "${PROJECT_NAME}.exe")
    set(CPACK_NSIS_DISPLAY_NAME "${PROJECT_NAME}")
    set(CPACK_NSIS_PACKAGE_NAME "${CPACK_PACKAGE_NAME} ${CPACK_PACKAGE_VERSION}")
    set(CPACK_NSIS_MUI_ICON "${X_PLAT_LIB_NAME_BASE_APP_RES_DIR}/win/x_plat_lib_name_base_app_logo.ico")
    set(CPACK_NSIS_MUI_UNIICON "${X_PLAT_LIB_NAME_BASE_APP_RES_DIR}/win/uninst.ico")
    set(CPACK_NSIS_EXECUTABLES_DIRECTORY .)
    set(CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL TRUE)
    set(CPACK_NSIS_EXTRA_INSTALL_COMMANDS "
        CreateShortCut \\\"$DESKTOP\\\\${PROJECT_NAME}.lnk\\\" \\\"$INSTDIR\\\\${PROJECT_NAME}.exe\\\"
        ")
    set(CPACK_NSIS_EXTRA_UNINSTALL_COMMANDS "
        Delete \\\"$DESKTOP\\\\${PROJECT_NAME}.lnk\\\"
        ")
    # Start menu
    set(CPACK_NSIS_CREATE_ICONS_EXTRA "
        CreateShortCut \\\"$SMPROGRAMS\\\\${CPACK_PACKAGE_NAME}\\\\${CPACK_PACKAGE_NAME}.lnk\\\" \\\"$INSTDIR\\\\${PROJECT_NAME}.exe\\\"
        CreateShortCut \\\"$SMPROGRAMS\\\\${CPACK_PACKAGE_NAME}\\\\Uninstall ${CPACK_PACKAGE_NAME}.lnk\\\" \\\"$INSTDIR\\\\Uninstall.exe\\\"
        ")
    set(CPACK_NSIS_DELETE_ICONS_EXTRA "
        Delete \\\"$SMPROGRAMS\\\\${CPACK_PACKAGE_NAME}\\\\${CPACK_PACKAGE_NAME}.lnk\\\"
        Delete \\\"$SMPROGRAMS\\\\${CPACK_PACKAGE_NAME}\\\\Uninstall ${CPACK_PACKAGE_NAME}.lnk\\\"
        ")
    set(CPACK_NSIS_MANIFEST_DPI_AWARE ON)
    set(CPACK_NSIS_BRANDING_TEXT "${PROJECT_NAME} branding")
    set(CPACK_NSIS_BRANDING_TEXT_TRIM_POSITION "RIGHT")
    set(CPACK_NSIS_EXTRA_PREINSTALL_COMMANDS "
  FindProcDLL::FindProc \\\"${PROJECT_NAME}.exe\\\"
  Pop $R0
  IntCmp $R0 1 isrunning isnotrunning isnotrunning
  isrunning:
    MessageBox MB_YESNO|MB_ICONSTOP \\\"${PROJECT_NAME} is running, kill it! \\\" IDYES goon IDNO isnotrunning
  goon:
    KillProcDLL::KillProc \\\"${PROJECT_NAME}.exe\\\"
    Pop $R0
    IntCmp $R0 0 isnotrunning isrunning isrunning    
  isnotrunning:
        ")
    set(CPACK_NSIS_EXTRA_UNINSTALL_COMMANDS "
  FindProcDLL::FindProc \\\"${PROJECT_NAME}.exe\\\"
  Pop $R0
  IntCmp $R0 1 isrunning isnotrunning isnotrunning
  isrunning:
    MessageBox MB_YESNO|MB_ICONSTOP \\\"${PROJECT_NAME} is running, kill it! \\\" IDYES goon IDNO isnotrunning
  goon:
    KillProcDLL::KillProc \\\"${PROJECT_NAME}.exe\\\"
    Pop $R0
    IntCmp $R0 0 isnotrunning isrunning isrunning    
  isnotrunning:
        ")

    ## Destination paths below are relative to ${CMAKE_INSTALL_PREFIX}
    install(TARGETS ${PROJECT_NAME} 
        RUNTIME DESTINATION . 
        )
    install(
        DIRECTORY "${APP_BIN_DIR}/"
        DESTINATION .
        FILES_MATCHING PATTERN "*.dll"
        )
    
    set(CPACK_GENERATOR "NSIS")
    include(CPack)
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
    set(ZIP7_WRAPPER_FRAMEWORK_NAME "Format7zF.framework")
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND rm -rf "${APP_BUNDLE_FRAMEWORKS_DIR}/${ZIP7_WRAPPER_FRAMEWORK_NAME}"
        COMMAND cp -R -f "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/$<CONFIG>/${ZIP7_WRAPPER_FRAMEWORK_NAME}" "${APP_BUNDLE_FRAMEWORKS_DIR}"
        )
    set(ZIP7_WRAPPER_CONSOLE_NAME "7z_console.app")
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND rm -rf "${APP_BUNDLE_FRAMEWORKS_DIR}/${ZIP7_WRAPPER_CONSOLE_NAME}"
        COMMAND cp -R -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIG>/${ZIP7_WRAPPER_CONSOLE_NAME}" "${APP_BUNDLE_FRAMEWORKS_DIR}"
        )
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

if(WIN32)
  # Set this property in the same directory as a project() command call (e.g. in the top-level CMakeLists.txt file) to specify the default startup project for the corresponding solution file.
  set_property(DIRECTORY ${CMAKE_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES FOLDER "app")
