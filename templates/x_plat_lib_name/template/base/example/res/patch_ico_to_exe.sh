#!/bin/bash
#

# README
#   icon viewer: https://jumpshare.com/viewer/ico
#   icon covert: ImageMagick
#   Resource Hacker: https://www.angusj.com/resourcehacker/

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

readonly RESOURCEHACKER_TOOL_PATH="${BASH_DIR}/../../../../../../tools/ResourceHacker.exe"

readonly TEST_DIR="${BASH_DIR}/../build/win_static_x64/bin/Debug"
readonly SRC_EXE_PATH="${TEST_DIR}/qt_app.exe"
readonly DEST_EXE_PATH="${TEST_DIR}/qt_app_new.exe"
readonly ICON_PATH="${TEST_DIR}/app_icon_ex.ico"
"${RESOURCEHACKER_TOOL_PATH}" -open "${SRC_EXE_PATH}" -save "${DEST_EXE_PATH}" -action addoverwrite -res "${ICON_PATH}" -mask ICONGROUP,101
