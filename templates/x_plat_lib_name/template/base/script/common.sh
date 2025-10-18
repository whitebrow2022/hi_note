#!/bin/bash
#
# common function

if [[ -z "${BASE_SCRIPT_DIR}" ]]; then
  readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
  readonly BASE_SCRIPT_DIR=$(realpath "${BASH_DIR}/../../base/script")
fi

source "${BASE_SCRIPT_DIR}/echo_util.sh"
source "${BASE_SCRIPT_DIR}/os_name.sh"
source "${BASE_SCRIPT_DIR}/qt_util.sh"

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
  local script_name=$(basename "$bash_script")
  local log_msg="execute ${script_name} $@"
  local simple_log_msg=""
  for path_param in $log_msg; do
    simple_log_msg+="${path_param##*/} "
  done
  if [[ -n "${ROOT_PROJECT_DIR}" ]]; then
    log_msg="${log_msg//$ROOT_PROJECT_DIR/.}"
  fi
  echo_green "${simple_log_msg} begin"
  bash "${bash_script}" "$@"
  local cmd_ret=$?
  if [ $cmd_ret -ne 0 ]; then
    echo_red "${log_msg} end failed"
    exit 1
  else
    echo_green "${simple_log_msg} end success"
  fi
}

function execute_batch_script() {
  local batch_script=$1
  shift
  echo_green "execute ${batch_script} begin"
  "${batch_script}" "$@"
  local cmd_ret=$?
  if [ $cmd_ret -ne 0 ]; then
    echo_red "execute ${batch_script} end failed"
    exit 1
  else
    echo_green "execute ${batch_script} end success"
  fi
}

function generate_version_in_file_if_needed() {
  local version_file_path=$1
  if [[ ! -f ${version_file_path} ]]; then
    echo "MAJOR=0" >> ${version_file_path}
    echo "MINOR=0" >> ${version_file_path}
    echo "BUILD=0" >> ${version_file_path}
    echo "PATCH=" >> ${version_file_path}
  fi
}

function generate_version_in_file() {
  local version_file_path=$1
  local version_full_number=$2
  IFS='.' read -ra version_parts <<< "$version_full_number"
  local version_len=${#version_parts[@]}
  local major_value=0
  local minor_value=0
  local build_value=0
  local patch_value=0
  if [[ "$version_len" -gt 0 ]]; then
    major_value=${version_parts[0]}
  fi
  if [[ "$version_len" -gt 1 ]]; then
    minor_value=${version_parts[1]}
  fi
  if [[ "$version_len" -gt 2 ]]; then
    build_value=${version_parts[2]}
  fi
  if [[ "$version_len" -gt 3 ]]; then
    patch_value=${version_parts[3]}
  fi
  if [[ ! -f ${version_file_path} ]]; then
    echo "MAJOR=${major_value}" >> ${version_file_path}
    echo "MINOR=${minor_value}" >> ${version_file_path}
    echo "BUILD=${build_value}" >> ${version_file_path}
    echo "PATCH=${patch_value}" >> ${version_file_path}
  fi
}
