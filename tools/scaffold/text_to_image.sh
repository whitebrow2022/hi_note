#!/bin/bash
#
# text to image 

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

readonly TEST_TEXT="X"
readonly TEST_MAC_IMAGE_PATH="${BASH_DIR}/x_plat_mac.png"
readonly TEST_WIN_IMAGE_PATH="${BASH_DIR}/x_plat_win.png"

node text_to_image.js main "${TEST_TEXT}" "${TEST_MAC_IMAGE_PATH}" mac
node text_to_image.js main "${TEST_TEXT}" "${TEST_WIN_IMAGE_PATH}" win
