#!/bin/bash
#

readonly BASH_DIR="$( cd -- "$(dirname "$0")" >/dev/null 2>&1 ; pwd -P )"

# setup msvc
readonly PREPARE_VS_ENV_BAT="${BASH_DIR}/prepare_vs_env.bat"
readonly VS_ENV_CONFIG="${BASH_DIR}/vs_env.sh"
readonly WIN_ARCH="x64"
"${PREPARE_VS_ENV_BAT}" "${WIN_ARCH}"
readonly VS_ENV_RET=$?
if [ ${VS_ENV_RET} -ne 0 ]; then
  echo "setup vs2022 env failed!"
  exit 1
fi

# 
source "${VS_ENV_CONFIG}"

# build
readonly SRC_DIR="${BASH_DIR}/7zip/CPP/7zip/Bundles/Format7zF"
cd "${SRC_DIR}"
nmake NEW_COMPILER=1 MY_STATIC_LINK=1 PLATFORM=x64
readonly APP_SRC_DIR="${BASH_DIR}/7zip/CPP/7zip/UI/Console"
cd "${APP_SRC_DIR}"
nmake NEW_COMPILER=1 MY_STATIC_LINK=1 PLATFORM=x64
