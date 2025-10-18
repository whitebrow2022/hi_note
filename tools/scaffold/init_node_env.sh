#!/bin/bash
#
# init node env

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

readonly NODE_MODULES_DIR="${BASH_DIR}/node_modules"

cd ${BASH_DIR}

if [[ ! -d ${NODE_MODULES_DIR} ]]; then 
  # Start installing node deps as a job
  npm install &
  deps_pid=$!
  # Wait until Node deps is done
  wait ${deps_pid}
fi
