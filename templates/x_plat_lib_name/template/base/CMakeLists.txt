# base
project(base)

file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../../third_party" THIRD_PARTY_DIR)
file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../../third_party_wrapper" THIRD_PARTY_WRAPPER_DIR)

set(SPDLOG_DIR "${THIRD_PARTY_DIR}/spdlog/spdlog")
set(BOTAN_DIR "${THIRD_PARTY_DIR}/botan")
set(NLOHMANN_JSON_DIR "${THIRD_PARTY_DIR}/nlohmann/json")
set(MMKV_CORE_DIR "${THIRD_PARTY_DIR}/mmkv/MMKV/Core")
set(QUAZIP_DIR "${THIRD_PARTY_DIR}/quazip/quazip")
set(ZLIB_DIR "${THIRD_PARTY_DIR}/zlib/zlib")
set(BZIP2_DIR "${THIRD_PARTY_DIR}/bzip2/bzip2")
set(SEVEN_ZIP_DIR "${THIRD_PARTY_DIR}/7zip/7zip")
set(SEVEN_ZIP_HELPER_DIR "${THIRD_PARTY_DIR}/7zip/helper")
set(SEVEN_ZIP_CPP_DIR "${THIRD_PARTY_DIR}/7zip-cpp/7zip-cpp")
set(ZIP7_WRAPPER_DIR "${THIRD_PARTY_WRAPPER_DIR}/zip7/zip7_wrapper")
set(FORKFD_WRAPPER_DIR "${THIRD_PARTY_DIR}/forkfd/forkfd")
set(DETOURS_WRAPPER_DIR "${THIRD_PARTY_DIR}/detours/detours/src")
set(ZSTD_WRAPPER_DIR "${THIRD_PARTY_DIR}/zstd/zstd")
set(PROTOBUF_WRAPPER_DIR "${THIRD_PARTY_DIR}/protobuf/protobuf")

# fix: qInfo qInstallMessageHandler release build no callback
add_definitions(-DQT_MESSAGELOGCONTEXT)

find_package(
  QT NAMES Qt6 Qt5
  QUIET COMPONENTS Core
)
if(QT_VERSION_MAJOR EQUAL 6)
    find_package(Qt6 REQUIRED COMPONENTS Core Core5Compat OPTIONAL_COMPONENTS Network Test)
endif()
add_subdirectory(third_party)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/x_plat_lib_name_hook/CMakeLists.txt")
    add_subdirectory(x_plat_lib_name_hook x_plat_lib_name_hook)
endif()

add_subdirectory(x_plat_lib_name_base x_plat_lib_name_base)

if(EXISTS "${PROTOBUF_WRAPPER_DIR}/CMakeLists.txt")
    add_subdirectory(x_plat_lib_name_proto x_plat_lib_name_proto)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/x_plat_lib_name_qt_common/CMakeLists.txt")
    add_subdirectory(x_plat_lib_name_qt_common x_plat_lib_name_qt_common)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/x_plat_lib_name_win_uikit/CMakeLists.txt")
    add_subdirectory(x_plat_lib_name_win_uikit x_plat_lib_name_win_uikit)
endif()
