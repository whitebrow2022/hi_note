#!/bin/bash
#
# compile qt on win

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

readonly PREBUILT_STATIC_DIR="${BASH_DIR}/static/static_msvc2022_64"
if [ -f "${PREBUILT_STATIC_DIR}/lib/Qt5Core.lib" ] && [ -f "${PREBUILT_STATIC_DIR}/lib/Qt5Cored.lib" ] ; then
  echo "qt5.15.17 static lib exist"
  exit 0
fi

${BASH_DIR}/static/build_qt_win_x64_static.bat
