cmake_minimum_required(VERSION 3.27)

project(x_plat_lib_name_qt_app)

set(CMAKE_INCLUDE_CURRENT_DIR OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOUIC OFF)
set(CMAKE_AUTOMOC OFF)
set(CMAKE_AUTORCC OFF)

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

if(USE_X_PLAT_LIB_NAME_UI_STATIC)
    add_definitions(-DUSE_X_PLAT_LIB_NAME_UI_STATIC=1)
endif()

set(X_PLAT_LIB_NAME_APP_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR})
file(GLOB_RECURSE X_PLAT_LIB_NAME_APP_SOURCES
    ${X_PLAT_LIB_NAME_APP_SRC_DIR}/*.h
    ${X_PLAT_LIB_NAME_APP_SRC_DIR}/*.cc
    )
source_group(TREE ${X_PLAT_LIB_NAME_APP_SRC_DIR} PREFIX "app" FILES ${X_PLAT_LIB_NAME_APP_SOURCES})

file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../res" X_PLAT_LIB_NAME_APP_RES_DIR)
set(PLAT_DEPS_SOURCES)
if(WIN32)
    set(APP_VERSION_RC_PATH "${X_PLAT_LIB_NAME_APP_RES_DIR}/win/x_plat_lib_name_app_version.rc")
    if(EXISTS "${APP_VERSION_RC_PATH}")
        list(APPEND PLAT_DEPS_SOURCES ${APP_VERSION_RC_PATH})
    endif()
    set(APP_ICON_QRC_PATH "${X_PLAT_LIB_NAME_APP_RES_DIR}/win/x_plat_lib_name_app_logo.qrc")
    if(EXISTS "${APP_ICON_QRC_PATH}")
        add_definitions(-DHAVE_WINDOWS_ICO)
        set(PLAT_DEPS_ICON_QRC "${APP_ICON_QRC_PATH}")
    endif()
endif()
if(APPLE)
    set(APP_ICNS_PATH "${X_PLAT_LIB_NAME_APP_RES_DIR}/mac/x_plat_lib_name_app_logo.icns")
    if(EXISTS "${APP_ICNS_PATH}")
        set(PLAT_APP_ICON "${APP_ICNS_PATH}")
        set_source_files_properties("${PLAT_APP_ICON}" PROPERTIES MACOSX_PACKAGE_LOCATION "Resources")
    endif()
endif()

set(X_PLAT_LIB_NAME_UI_RES_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../res)
if(USE_X_PLAT_LIB_NAME_UI_STATIC)
    set(UI_QRC_PATH "${X_PLAT_LIB_NAME_UI_RES_DIR}/x_plat_lib_name_ui.qrc")
    if(EXISTS "${UI_QRC_PATH}")
        message(STATUS "[${PROJECT_NAME}] ${UI_QRC_PATH} exist")
        list(APPEND PLAT_DEPS_SOURCES ${UI_QRC_PATH})
    endif()
    set(UI_QM_QRC_PATH "${X_PLAT_LIB_NAME_UI_RES_DIR}/x_plat_lib_name_ui_qm.qrc")
    if(EXISTS "${UI_QM_QRC_PATH}")
        message(STATUS "[${PROJECT_NAME}] ${UI_QM_QRC_PATH} exist")
        list(APPEND PLAT_DEPS_SOURCES ${UI_QM_QRC_PATH})
    endif()
endif()

message(STATUS "[${PROJECT_NAME}] rc res: ${PLAT_DEPS_SOURCES}")
message(STATUS "[${PROJECT_NAME}] icon qrc res: ${PLAT_DEPS_ICON_QRC}")

set(APP_CN_NAME "x_plat_lib_name_qt_app")
# set(APP_OS_NAME "x_plat_lib_name_qt_os_app")
set(APP_NAME_LIST 
    "${APP_CN_NAME}"
    "${APP_OS_NAME}"
    )

set(APP_CN_ICON_RC_NAME "x_plat_lib_name_app_icon.rc")
set(APP_OS_ICON_RC_NAME "x_plat_lib_name_app_icon.rc")
set(APP_ICON_RC_NAME_LIST 
    "${APP_CN_ICON_RC_NAME}"
    "${APP_OS_ICON_RC_NAME}"
    )

set(index 0)
foreach(APP_NAME ${APP_NAME_LIST})
    list(GET APP_ICON_RC_NAME_LIST ${index} APP_ICON_RC)
    set(APP_ICON_RC_PATH "${X_PLAT_LIB_NAME_APP_RES_DIR}/win/${APP_ICON_RC}")
    list(APPEND PLAT_DEPS_SOURCES ${APP_ICON_RC_PATH})
    math(EXPR index "${index} + 1")
    add_executable(${APP_NAME} ${X_PLAT_LIB_NAME_APP_SOURCES} ${PLAT_DEPS_SOURCES} ${PLAT_APP_ICON} ${PLAT_DEPS_ICON_QRC})
    set_target_properties(${APP_NAME} PROPERTIES 
        AUTOUIC ON
        AUTOMOC ON
        AUTORCC ON
    )

    parse_key_value_version_file("${X_PLAT_LIB_NAME_APP_RES_DIR}/x_plat_lib_name_app.version.in" "${APP_NAME}")
    set(new_key_name "${APP_NAME}_MAJOR")
    set(MAJOR_VERSION "${${new_key_name}}")
    set(new_key_name "${APP_NAME}_MINOR")
    set(MINOR_VERSION "${${new_key_name}}")
    set(new_key_name "${APP_NAME}_BUILD")
    set(BUILD_VERSION "${${new_key_name}}")
    set(new_key_name "${APP_NAME}_PATCH")
    set(PATCH_VERSION "${${new_key_name}}")
    if(NOT DEFINED PATCH_VERSION OR PATCH_VERSION STREQUAL "")
        set(APP_VERSION "${MAJOR_VERSION}.${MINOR_VERSION}.${BUILD_VERSION}.999")
    else()
        set(APP_VERSION "${MAJOR_VERSION}.${MINOR_VERSION}.${BUILD_VERSION}.${PATCH_VERSION}")
    endif()
    if(DEFINED CUSTOM_PRODUCT_VERSION)
        set(APP_VERSION "${CUSTOM_PRODUCT_VERSION}")
    endif()
    message(STATUS "[${APP_NAME}] ${APP_NAME} version: ${APP_VERSION}")
    
    target_link_libraries(${APP_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Core)
    target_link_libraries(${APP_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Gui)
    # QApplication need Widgets lib
    target_link_libraries(${APP_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
    target_link_libraries(${APP_NAME} PRIVATE x_plat_lib_name_base)
    add_dependencies(${APP_NAME} x_plat_lib_name_qt_ui)
    if(USE_X_PLAT_LIB_NAME_UI_STATIC)
        target_link_libraries(${APP_NAME} PRIVATE x_plat_lib_name_qt_ui)
    endif()

    if(WIN32)
        if(QT_VERSION_MAJOR EQUAL 5)
            target_link_libraries(${APP_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::WinExtras)
        endif()
        if(QT_VERSION_MAJOR EQUAL 6)
            target_link_libraries(${APP_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Core5Compat)
            if(USE_STATIC_LIBS)
                target_link_libraries(${APP_NAME} PRIVATE Synchronization)
            endif()
        endif()
    endif()
    
    if(WIN32)
        set_target_properties(${APP_NAME} PROPERTIES 
            WIN32_EXECUTABLE TRUE
            )
        if(REQUIRE_ADMINISTRATOR)
            target_link_options(${APP_NAME}
                PRIVATE
                "/MANIFESTUAC:level='requireAdministrator'"
                "/MANIFESTUAC:uiAccess='false'"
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
                add_custom_command(TARGET ${APP_NAME} POST_BUILD 
                    COMMAND ${CMAKE_COMMAND} -E copy ${OPENSSL_BIN_DIR}/$<CONFIG>/${lib_name}.dll "${APP_BIN_DIR}/${lib_name}.dll"
                    COMMAND ${CMAKE_COMMAND} -E copy ${OPENSSL_BIN_DIR}/$<CONFIG>/${lib_name}.pdb "${APP_BIN_DIR}/${lib_name}.pdb"
                    )
            endforeach()
        endif()
        if(NOT USE_STATIC_LIBS)
            add_custom_command(TARGET ${APP_NAME}
                POST_BUILD
                # Deploy the Qt Application
                COMMAND ${DEPLOYQT_EXECUTABLE} ${DEPLOYQT_ARGUMENTS} $<TARGET_FILE:${APP_NAME}>
                )
        endif()
    
        ## installer
        set(CPACK_NSIS_MUI_FINISHPAGE_RUN "${APP_NAME}")
        string(TIMESTAMP CURRENT_YEAR "%Y")
        set(CPACK_PACKAGE_NAME "${APP_NAME}")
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
        set(CPACK_PACKAGE_VERSION "${APP_VERSION}")
        include(InstallRequiredSystemLibraries)
        set(CPACK_CREATE_DESKTOP_LINKS "${APP_NAME}")
        set(CPACK_PACKAGE_INSTALL_DIRECTORY "${APP_NAME}")
        set(CPACK_NSIS_MODIFY_PATH ON)
        set(CPACK_NSIS_IGNORE_LICENSE_PAGE ON)
        set(CPACK_NSIS_INSTALLED_ICON_NAME "${APP_NAME}.exe")
        set(CPACK_NSIS_DISPLAY_NAME ${APP_NAME})
        set(CPACK_NSIS_PACKAGE_NAME "${CPACK_PACKAGE_NAME} ${CPACK_PACKAGE_VERSION}")
        set(CPACK_NSIS_MUI_ICON "${X_PLAT_LIB_NAME_APP_RES_DIR}/win/x_plat_lib_name_app_logo.ico")
        set(CPACK_NSIS_MUI_UNIICON "${X_PLAT_LIB_NAME_APP_RES_DIR}/win/uninst.ico")
        set(CPACK_NSIS_EXECUTABLES_DIRECTORY .)
        set(CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL TRUE)
        set(CPACK_NSIS_EXTRA_INSTALL_COMMANDS "
            CreateShortCut \\\"$DESKTOP\\\\${APP_NAME}.lnk\\\" \\\"$INSTDIR\\\\${APP_NAME}.exe\\\"
            ")
        set(CPACK_NSIS_EXTRA_UNINSTALL_COMMANDS "
            Delete \\\"$DESKTOP\\\\${APP_NAME}.lnk\\\"
            ")
        # Start menu
        set(CPACK_NSIS_CREATE_ICONS_EXTRA "
            CreateShortCut \\\"$SMPROGRAMS\\\\${CPACK_PACKAGE_NAME}\\\\${CPACK_PACKAGE_NAME}.lnk\\\" \\\"$INSTDIR\\\\${APP_NAME}.exe\\\"
            CreateShortCut \\\"$SMPROGRAMS\\\\${CPACK_PACKAGE_NAME}\\\\Uninstall ${CPACK_PACKAGE_NAME}.lnk\\\" \\\"$INSTDIR\\\\Uninstall.exe\\\"
            ")
        set(CPACK_NSIS_DELETE_ICONS_EXTRA "
            Delete \\\"$SMPROGRAMS\\\\${CPACK_PACKAGE_NAME}\\\\${CPACK_PACKAGE_NAME}.lnk\\\"
            Delete \\\"$SMPROGRAMS\\\\${CPACK_PACKAGE_NAME}\\\\Uninstall ${CPACK_PACKAGE_NAME}.lnk\\\"
            ")
        set(CPACK_NSIS_MANIFEST_DPI_AWARE ON)
        set(CPACK_NSIS_BRANDING_TEXT "${APP_NAME} branding")
        set(CPACK_NSIS_BRANDING_TEXT_TRIM_POSITION "RIGHT")

        ## Destination paths below are relative to ${CMAKE_INSTALL_PREFIX}
        install(TARGETS ${APP_NAME} 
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
        set_target_properties(${APP_NAME} PROPERTIES
            MACOSX_BUNDLE TRUE
            XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "com.example.XPlatLibNameProduct"
            )
        set(X_PLAT_LIB_NAME_APP_INFO_PLIST_PATH "${X_PLAT_LIB_NAME_APP_RES_DIR}/mac/x_plat_lib_name_app_info.plist")
        if(EXISTS "${X_PLAT_LIB_NAME_APP_INFO_PLIST_PATH}")
            message(STATUS "[${APP_NAME}] ${X_PLAT_LIB_NAME_APP_INFO_PLIST_PATH} exist")
            set_target_properties(${APP_NAME} PROPERTIES
                MACOSX_BUNDLE_INFO_PLIST "${X_PLAT_LIB_NAME_APP_INFO_PLIST_PATH}"
                )
        else()
            message(STATUS "[${APP_NAME}] ${X_PLAT_LIB_NAME_APP_INFO_PLIST_PATH} not exist")
        endif()
        set_target_properties(${APP_NAME} PROPERTIES
            INSTALL_RPATH @executable_path/../Frameworks  # Assumes macOS bundle layout
            # CMake 3.20 or later required for the following
            )
    
        # package
        set(APP_BUNDLE_CONTENTS_DIR "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIG>/${APP_NAME}.app/Contents")
        set(APP_BUNDLE_FRAMEWORKS_DIR "${APP_BUNDLE_CONTENTS_DIR}/Frameworks")
        set(APP_BUNDLE_RESOURCES_DIR "${APP_BUNDLE_CONTENTS_DIR}/Resources")
        add_custom_command(TARGET ${APP_NAME} POST_BUILD COMMAND ${CMAKE_COMMAND} -E make_directory ${APP_BUNDLE_RESOURCES_DIR})
        if(EXISTS "${APP_ICNS_PATH}")
            add_custom_command(TARGET ${APP_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy "${APP_ICNS_PATH}" "${APP_BUNDLE_RESOURCES_DIR}/"
                )
        endif()
        add_custom_command(TARGET ${APP_NAME} POST_BUILD COMMAND ${CMAKE_COMMAND} -E make_directory ${APP_BUNDLE_FRAMEWORKS_DIR})
        if(NOT USE_X_PLAT_LIB_NAME_UI_STATIC)
            set(UI_FRAMEWORK_NAME "x_plat_lib_name_qt_ui.framework")
            add_custom_command(TARGET ${APP_NAME} POST_BUILD
                COMMAND rm -rf "${APP_BUNDLE_FRAMEWORKS_DIR}/${UI_FRAMEWORK_NAME}"
                COMMAND cp -R -f "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/$<CONFIG>/${UI_FRAMEWORK_NAME}" "${APP_BUNDLE_FRAMEWORKS_DIR}"
                )
        endif()
        if(NOT USE_X_PLAT_LIB_NAME_STATIC)
            set(CORE_FRAMEWORK_NAME "x_plat_lib_name.framework")
            add_custom_command(TARGET ${APP_NAME} POST_BUILD
                COMMAND rm -rf "${APP_BUNDLE_FRAMEWORKS_DIR}/${CORE_FRAMEWORK_NAME}"
                COMMAND cp -R -f "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/$<CONFIG>/${CORE_FRAMEWORK_NAME}" "${APP_BUNDLE_FRAMEWORKS_DIR}"
                )
        endif()
        if(NOT USE_X_PLAT_LIB_NAME_BASE_STATIC)
            set(BASE_FRAMEWORK_NAME "x_plat_lib_name_base.framework")
            add_custom_command(TARGET ${APP_NAME} POST_BUILD
                COMMAND rm -rf "${APP_BUNDLE_FRAMEWORKS_DIR}/${BASE_FRAMEWORK_NAME}"
                COMMAND cp -R -f "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/$<CONFIG>/${BASE_FRAMEWORK_NAME}" "${APP_BUNDLE_FRAMEWORKS_DIR}"
                )
        endif()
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
                add_custom_command(TARGET ${APP_NAME} POST_BUILD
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
                add_custom_command(TARGET ${APP_NAME} POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy "${QT_PLUGINS_PLATFORMS_DIR}/${QT_DYLIB}" "${APP_BUNDLE_CONTENTS_DIR}/plugins/platforms/${QT_DYLIB}"
                    )
            endforeach()
        
            set(QT_PLUGINS_STYLES_LIST
                 "libqmacstyle.dylib"
                 )
            set(QT_PLUGINS_STYLES_DIR "${QT_DEP_DIR}/plugins/styles")
            foreach(QT_DYLIB ${QT_PLUGINS_STYLES_LIST})
                add_custom_command(TARGET ${APP_NAME} POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy "${QT_PLUGINS_STYLES_DIR}/${QT_DYLIB}" "${APP_BUNDLE_CONTENTS_DIR}/plugins/styles/${QT_DYLIB}"
                    )
            endforeach()
        
            ## Destination paths below are relative to ${CMAKE_INSTALL_PREFIX}
            install(TARGETS ${APP_NAME} 
                BUNDLE DESTINATION . COMPONENT Runtime
                )
            ## Note Mac specific extension .app
            #set(APPS "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIG>/${APP_NAME}.app")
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
      set_property(DIRECTORY ${CMAKE_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${APP_NAME})
    endif()

    set_target_properties(${APP_NAME} PROPERTIES FOLDER "apps")
endforeach()

target_compile_definitions(${APP_CN_NAME} PRIVATE APP_CN_X_APP)
if(DEFINED APP_OS_NAME)
  target_compile_definitions(${APP_OS_NAME} PRIVATE APP_OS_X_APP)
endif()
