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

BUILD_SUB_DIR="win_static_x64"
CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/${build_sub_dir}"
LOG_MSG="generate ${BUILD_SUB_DIR} project"
# generate
echo_green "${LOG_MSG} ..."
cmake -S "${CMAKE_SRC_DIR}" -B "${CMAKE_BUILD_OUT_DIR}" -G "Visual Studio 17 2022" -A x64 -T v143 -DCMAKE_CONFIGURATION_TYPES="Debug;Release" -DUSE_MT_LIBS:BOOL=ON
if [ $? -ne 0 ]; then
  echo "${LOG_MSG} failed"
  exit 1
fi

echo_green "${LOG_MSG} success"
