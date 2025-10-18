#!/bin/bash
#
# generate cross-platform lib

readonly GENERATE_BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

readonly NODE_MODULES_DIR="${GENERATE_BASH_DIR}/node_modules"

cd ${GENERATE_BASH_DIR}

if [[ ! -d ${NODE_MODULES_DIR} ]]; then 
  # Start installing node deps as a job
  npm install &
  deps_pid=$!
  # Wait until Node deps is done
  wait ${deps_pid}
fi

readonly TEMPLATE_DIR="${GENERATE_BASH_DIR}/../x_plat_lib_name"
readonly BASE_TEMPLATE_DIR="${GENERATE_BASH_DIR}/../x_plat_lib_name_base/x_plat_lib_name_base"
readonly DEFAULT_DEST_DIR="${GENERATE_BASH_DIR}/../../"

node main.js "${TEMPLATE_DIR}" "${DEFAULT_DEST_DIR}" "${BASE_TEMPLATE_DIR}"

bash "${GENERATE_BASH_DIR}/format_x_plat_lib_name_dest.sh" "${DEFAULT_DEST_DIR}"
