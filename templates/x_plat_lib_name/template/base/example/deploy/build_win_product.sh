#!/bin/bash
#
# build x_plat_lib_name base example

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

readonly BASE_GROUP_DIR=$(realpath "${BASH_DIR}/../../../base")
readonly BASE_SCRIPT_DIR=$(realpath "${BASE_GROUP_DIR}/script")
readonly REPO_DIR=$(realpath "${BASH_DIR}/../../../../../..")
readonly THIRD_PARTY_DIR=$(realpath "${REPO_DIR}/third_party")

readonly LOG_TAG="[build product]"

source "${BASE_SCRIPT_DIR}/common.sh"

echo_info "begin"

readonly CMAKE_BUILD_DIR="${REPO_DIR}/package/base_example"

QT_NAME=qt5.15.17
# qt 5.15.17 static 
CUSTOM_QT_ENV_DIR="${THIRD_PARTY_DIR}/qt/${QT_NAME}/static/static_msvc2022_64"
echo_green "CUSTOM_QT_ENV_DIR: ${CUSTOM_QT_ENV_DIR}"
if [[ -f "${CUSTOM_QT_ENV_DIR}/bin/moc.exe" ]]; then
  echo_info ${QT_NAME} static project begin
  CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/static/${QT_NAME}"
  # build
  cmake --build "${CMAKE_BUILD_OUT_DIR}" -v --config Release
  if [ $? -ne 0 ]; then
    echo_red "${QT_NAME} static Error: CMake build failed!"
    exit 1
  fi
  echo_info ${QT_NAME} static project end
fi
# qt 5.15.17 shared
CUSTOM_QT_ENV_DIR="${THIRD_PARTY_DIR}/qt/${QT_NAME}/shared/shared_msvc2022_64"
echo_green "CUSTOM_QT_ENV_DIR: ${CUSTOM_QT_ENV_DIR}"
if [[ -f "${CUSTOM_QT_ENV_DIR}/bin/moc.exe" ]]; then
  echo_info ${QT_NAME} shared project begin
  CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/shared/${QT_NAME}"
  # build
  cmake --build "${CMAKE_BUILD_OUT_DIR}" -v --config Release
  if [ $? -ne 0 ]; then
    echo_red "${QT_NAME} shared Error: CMake build failed!"
    exit 1
  fi
  echo_info ${QT_NAME} shared project end
fi


QT_NAME=qt6.8.3
# qt 6.8.3 static 
CUSTOM_QT_ENV_DIR="${THIRD_PARTY_DIR}/qt/${QT_NAME}/static/static_msvc2022_64"
echo_green "CUSTOM_QT_ENV_DIR: ${CUSTOM_QT_ENV_DIR}"
if [[ -f "${CUSTOM_QT_ENV_DIR}/bin/moc.exe" ]]; then
  echo_info ${QT_NAME} static project begin
  CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/static/${QT_NAME}"
  # build
  cmake --build "${CMAKE_BUILD_OUT_DIR}" -v --config Release
  if [ $? -ne 0 ]; then
    echo_red "${QT_NAME} static Error: CMake build failed!"
    exit 1
  fi
  echo_info ${QT_NAME} static project end
fi
# qt 6.8.3 shared
CUSTOM_QT_ENV_DIR="${THIRD_PARTY_DIR}/qt/${QT_NAME}/shared/shared_msvc2022_64"
echo_green "CUSTOM_QT_ENV_DIR: ${CUSTOM_QT_ENV_DIR}"
if [[ -f "${CUSTOM_QT_ENV_DIR}/bin/moc.exe" ]]; then
  echo_info ${QT_NAME} shared project begin
  CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/shared/${QT_NAME}"
  # build
  cmake --build "${CMAKE_BUILD_OUT_DIR}" -v --config Release
  if [ $? -ne 0 ]; then
    echo_red "${QT_NAME} shared Error: CMake build failed!"
    exit 1
  fi
  echo_info ${QT_NAME} shared project end
fi


echo_info "end"
