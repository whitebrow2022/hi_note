#!/bin/bash
#
# generate nsis plugin products

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

readonly ROOT_PROJECT_DIR=$(realpath "${BASH_DIR}")

echo "begin"

readonly CMAKE_SRC_DIR="${ROOT_PROJECT_DIR}/src"
readonly CMAKE_BUILD_DIR="${ROOT_PROJECT_DIR}/build"

# generate win32
CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/win32"
cmake -S "${CMAKE_SRC_DIR}" -B "${CMAKE_BUILD_OUT_DIR}" -G "Visual Studio 17 2022" -A Win32 -T v143 -DCMAKE_CONFIGURATION_TYPES="Debug;Release" -DUSE_STATIC_LIBS:BOOL=ON 
if [ $? -ne 0 ]; then
  echo " Error: CMake configuration failed!"
  exit 1
fi

echo "end"
