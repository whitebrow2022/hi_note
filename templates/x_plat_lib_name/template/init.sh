#!/bin/bash
#

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

readonly BASE_GROUP_DIR=$(realpath "${BASH_DIR}/base")
readonly BASE_SCRIPT_DIR=$(realpath "${BASE_GROUP_DIR}/script")
readonly ROOT_PROJECT_DIR=${BASH_DIR}

readonly LOG_TAG="[x_plat_lib_name_product]"

source "${BASE_SCRIPT_DIR}/common.sh"

echo_info "begin"

readonly INIT_RES_BASH_SCRIPT="${BASH_DIR}/init_x_plat_lib_name_resource.sh"
execute_bash_script "${INIT_RES_BASH_SCRIPT}"

echo_info "end"
