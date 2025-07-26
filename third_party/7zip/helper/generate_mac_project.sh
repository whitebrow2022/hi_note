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

#######################################
# Execute a script and check the return value.
# Globals:
#   None
# Arguments:
#   Any
#######################################
function execute_bash_script() {
  local bash_script=$1
  shift
  echo_green "execute ${bash_script} ..."
  bash "${bash_script}" "$@"
  local cmd_ret=$?
  if [ $cmd_ret -ne 0 ]; then
    echo_red "execute ${bash_script} failed"
    exit 1
  else
    echo_green "execute ${bash_script} success"
  fi
}

readonly CMAKE_SRC_DIR="${BASH_DIR}"
readonly CMAKE_BUILD_DIR="${BASH_DIR}/build"

readonly CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/mac_x64"

# generate
echo_green "generate mac project ..."

cmake -S "${CMAKE_SRC_DIR}" -B "${CMAKE_BUILD_OUT_DIR}" -G "Xcode" -DCMAKE_OSX_ARCHITECTURES=x86_64

echo_green "generate mac project success"
