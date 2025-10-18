#!/bin/bash
#
# text to image 

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

bash "${BASH_DIR}/text_to_image.sh"

readonly NODE_MODULES_DIR="${BASH_DIR}/node_modules"

cd ${BASH_DIR}

if [[ ! -d ${NODE_MODULES_DIR} ]]; then 
  # Start installing node deps as a job
  npm install &
  deps_pid=$!
  # Wait until Node deps is done
  wait ${deps_pid}
fi

readonly TEST_MAC_IMAGE_PATH="${BASH_DIR}/x_plat_mac.png"
readonly TEST_MAC_ICNS_PATH="${BASH_DIR}/x_plat_lib_name.icns"

readonly TEST_WIN_IMAGE_PATH="${BASH_DIR}/x_plat_win.png"
readonly TEST_WIN_ICON_PATH="${BASH_DIR}/x_plat_lib_name.ico"

node png_to_icns.js main "${TEST_MAC_IMAGE_PATH}" "${TEST_MAC_ICNS_PATH}" mac
node png_to_icns.js main "${TEST_WIN_IMAGE_PATH}" "${TEST_WIN_ICON_PATH}" win
