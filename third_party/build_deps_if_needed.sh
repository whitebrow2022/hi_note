#!/bin/bash
#
# build third party if needed

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

echo "build third party begin"

${BASH_DIR}/botan/build_botan_win_x64.sh
if [ $? -ne 0 ]; then
  echo "botan build_botan_win_x64.sh failed!"
  exit 1
fi
${BASH_DIR}/openssl/build_openssl_win64.sh
if [ $? -ne 0 ]; then
  echo "openssl build_openssl_win64.sh failed!"
  exit 1
fi
${BASH_DIR}/qt/qt5.15.17/build_qt_win_static.sh
if [ $? -ne 0 ]; then
  echo "qt5.15.17 build_qt_win_static.sh failed!"
  exit 1
fi
${BASH_DIR}/qt/qt5.15.17/build_qt_win_shared.sh
if [ $? -ne 0 ]; then
  echo "qt5.15.17 build_qt_win_shared.sh failed!"
  exit 1
fi
${BASH_DIR}/qt/qt6.8.3/build_qt_win_static.sh
if [ $? -ne 0 ]; then
  echo "qt6.8.3 build_qt_win_static.sh failed!"
  exit 1
fi
${BASH_DIR}/qt/qt6.8.3/build_qt_win_shared.sh
if [ $? -ne 0 ]; then
  echo "qt6.8.3 build_qt_win_shared.sh failed!"
  exit 1
fi

echo "build third party end"
