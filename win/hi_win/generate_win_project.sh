#!/bin/bash
#
# 

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

readonly CMAKE_SRC_DIR="${BASH_DIR}/src"
readonly CMAKE_OUTPUT_DIR="${BASH_DIR}/build"

CMAKE_BUILD_DIR="${CMAKE_OUTPUT_DIR}/win_x64"
cmake -S "${CMAKE_SRC_DIR}" -B "${CMAKE_BUILD_DIR}" -G "Visual Studio 17 2022" -A x64 -T v143 -DCMAKE_CONFIGURATION_TYPES="Debug;Release" -DUSE_STATIC_LIBS:BOOL=OFF
