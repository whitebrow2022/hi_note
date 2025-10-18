#!/bin/bash
#
# Generate win project to build %XPlatLibName%

# code style, refer to: https://google.github.io/styleguide/shellguide.html

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

readonly BASE_GROUP_DIR=$(realpath "${BASH_DIR}/base")
readonly BASE_SCRIPT_DIR=$(realpath "${BASE_GROUP_DIR}/script")
readonly ROOT_PROJECT_DIR=${BASH_DIR}

readonly LOG_TAG="[product]"

source "${BASE_SCRIPT_DIR}/common.sh"

echo_info "begin"

readonly INIT_BASH_SCRIPT="${ROOT_PROJECT_DIR}/init.sh"
execute_bash_script "${INIT_BASH_SCRIPT}"

readonly GENERATE_BATCH_SCRIPT="${ROOT_PROJECT_DIR}/generate_vs2022_project.bat"
execute_batch_script "${GENERATE_BATCH_SCRIPT}"

echo_info "end"
