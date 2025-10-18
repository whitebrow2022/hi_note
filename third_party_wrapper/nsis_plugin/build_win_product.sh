#!/bin/bash
#
# generate nsis plugin products

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

readonly ROOT_PROJECT_DIR=$(realpath "${BASH_DIR}")

echo "begin"

readonly CMAKE_BUILD_DIR="${ROOT_PROJECT_DIR}/build"

# build win32
CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/win32"
cmake --build "${CMAKE_BUILD_OUT_DIR}" -v --config Release
if [ $? -ne 0 ]; then
  echo " Error: CMake build failed!"
  exit 1
fi

echo "end"
