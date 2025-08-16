#!/bin/bash
#

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

# Ref：https://stackoverflow.com/questions/5947742/how-to-change-the-output-color-of-echo-in-linux
readonly ECHOC_RED='\033[0;31m'
readonly ECHOC_GREEN='\033[0;32m'
# No Color
readonly ECHOC_NORMAL='\033[0m'

function echo_red() {
  echo -e "${ECHOC_RED}$@${ECHOC_NORMAL}"
}

function echo_green() {
  echo -e "${ECHOC_GREEN}$@${ECHOC_NORMAL}"
}

readonly CMAKE_SRC_DIR="${BASH_DIR}/src"
readonly CMAKE_BUILD_DIR="${BASH_DIR}/build"
readonly QT_STATIC_ENV_DIR="${BASH_DIR}/../../qt/qt5.15.17/static/static_msvc2022_64"
readonly QT_ENV_DIR="${BASH_DIR}/../../qt/qt5.15.17/shared/shared_msvc2022_64"

# 1
BUILD_SUB_DIR="win_static_x64"
CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/${BUILD_SUB_DIR}"
LOG_MSG="generate ${BUILD_SUB_DIR} project" 
echo_green "${LOG_MSG} ..."
cmake -S "${CMAKE_SRC_DIR}" -B "${CMAKE_BUILD_OUT_DIR}" -G "Visual Studio 17 2022" -A x64 -T v143 -DCMAKE_CONFIGURATION_TYPES="Debug;Release" -DUSE_STATIC_LIBS:BOOL=ON -DCMAKE_PREFIX_PATH="${QT_STATIC_ENV_DIR}"
if [ $? -ne 0 ]; then
  echo "${LOG_MSG} failed"
  exit 1
fi
echo_green "${LOG_MSG} success"

# 2
BUILD_SUB_DIR="win_x64"
CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/${BUILD_SUB_DIR}"
LOG_MSG="generate ${BUILD_SUB_DIR} project" 
echo_green "${LOG_MSG} ..."
cmake -S "${CMAKE_SRC_DIR}" -B "${CMAKE_BUILD_OUT_DIR}" -G "Visual Studio 17 2022" -A x64 -T v143 -DCMAKE_CONFIGURATION_TYPES="Debug;Release" -USE_STATIC_LIBS:BOOL=OFF -DCMAKE_PREFIX_PATH="${QT_ENV_DIR}"
if [ $? -ne 0 ]; then
  echo "${LOG_MSG} failed"
  exit 1
fi
echo_green "${LOG_MSG} success"
