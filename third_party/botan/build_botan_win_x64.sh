#!/bin/bash
#

readonly BASH_DIR="$( cd -- "$(dirname "$0")" >/dev/null 2>&1 ; pwd -P )"

readonly ROOT_PREBUILT_DIR="${BASH_DIR}/prebuilt"
readonly BOTAN_DIR="${BASH_DIR}/botan"

readonly PREBUILT_MT_DIR="${ROOT_PREBUILT_DIR}/win_static_x64_mt"
readonly PREBUILT_MTD_DIR="${ROOT_PREBUILT_DIR}/win_static_x64_mtd"
readonly PREBUILT_MD_DIR="${ROOT_PREBUILT_DIR}/win_static_x64_md"
readonly PREBUILT_MDD_DIR="${ROOT_PREBUILT_DIR}/win_static_x64_mdd"

if [[ -f "${PREBUILT_MT_DIR}/lib/botan-3.lib" ]] && [[ -f "${PREBUILT_MTD_DIR}/lib/botan-3.lib" ]] && [[ -f "${PREBUILT_MD_DIR}/lib/botan-3.lib" ]] && [[ -f "${PREBUILT_MDD_DIR}/lib/botan-3.lib" ]]; then
  echo "botan prebuilt exist"
  exit 0
fi

PYTHON3_TOOL="/c/Python312/python.exe"
if [[ ! -f "${PYTHON3_TOOL}" ]]; then
  PYTHON3_TOOL="/c/Python313/python.exe"
fi
if [[ ! -f "${PYTHON3_TOOL}" ]]; then
  echo "${PYTHON3_TOOL} not exist"
  exit 1
fi

# https://ninja-build.org
readonly NINJA_TOOL_DIR=$(realpath "${BASH_DIR}/../../tools/ninja")
readonly NINJA_TOOL="${NINJA_TOOL_DIR}/ninja.exe"
if [[ ! -f "${NINJA_TOOL}" ]]; then
  echo "${NINJA_TOOL} not exist"
  exit 1
fi

export PATH="${NINJA_TOOL_DIR}:${PATH}"

# msvc 
${BASH_DIR}/prepare_vs_env.bat x64
if [ $? -ne 0 ]; then
  echo "setup vs2022 env failed"
  exit 1
fi

source ${BASH_DIR}/vs_env.sh

# cmake use case
# set_target_properties(${PROJECT_NAME}
#     PROPERTIES
#     CXX_STANDARD 20
#     )

# --cc-abi-flags="-std=c++20" 

readonly COMMON_BUILD_PARAMS="--cc=msvc --os=windows --build-tool=ninja --cpu=x86_64 --with-debug-info --enable-static-library --disable-shared-library --disable-deprecated-features --without-documentation --without-doxygen"

cd "${BOTAN_DIR}"

# check modules
rm -rf "${BOTAN_DIR}/build"
${PYTHON_TOOL} "${BOTAN_DIR}/configure.py" ${COMMON_BUILD_PARAMS} --list-modules
# exit 0

DEFAULT_BUILD_DIR="${BOTAN_DIR}/build"
readonly BUILD_LOG_PATH="${ROOT_PREBUILT_DIR}/build.log"
if [[ ! -d "${ROOT_PREBUILT_DIR}" ]]; then
  mkdir -p "${ROOT_PREBUILT_DIR}"
fi

echo "build botan begin" > "${BUILD_LOG_PATH}"
readonly ALL_START_TIME=$(date +%s)

function build_botan() {
  local prebuilt_install_dir=$1
  local more_build_param=$2
  local runtime_name=$3

  local prebuilt_build_dir="${BOTAN_DIR}"

  if [[ -d "${DEFAULT_BUILD_DIR}" ]]; then
    rm -rf "${DEFAULT_BUILD_DIR}"
  fi

  local start_time=$(date +%s)

  # warning: windows build botan
  #  if set --with-build-dir, will introduce the lib command error which command string too long
  ${PYTHON_TOOL} "${BOTAN_DIR}/configure.py" ${COMMON_BUILD_PARAMS} ${more_build_param} --prefix="${prebuilt_install_dir}"
  cd "${prebuilt_build_dir}"
  # ninja static
  # ninja check
  ninja install
  if [ $? -ne 0 ]; then
    echo "build ${more_build_param} botan failed"
    rm -rf "${prebuilt_install_dir}"
    exit 1
  fi

  local end_time=$(date +%s)
  local elapsed_time=$((end_time - start_time))

  echo "build ${more_build_param} botan execute time: ${elapsed_time} seconds" >> "${BUILD_LOG_PATH}"
}

if [[ ! -f "${PREBUILT_MT_DIR}/lib/botan-3.lib" ]]; then
  extra_build_param="--msvc-runtime=MT"
  build_botan "${PREBUILT_MT_DIR}" "${extra_build_param}" MT
fi

if [[ ! -f "${PREBUILT_MTD_DIR}/lib/botan-3.lib" ]]; then
  extra_build_param="--msvc-runtime=MTd --debug-mode"
  build_botan "${PREBUILT_MTD_DIR}" "${extra_build_param}" MTd
fi

if [[ ! -f "${PREBUILT_MD_DIR}/lib/botan-3.lib" ]]; then
  extra_build_param="--msvc-runtime=MD"
  build_botan "${PREBUILT_MD_DIR}" "${extra_build_param}" MD
fi

if [[ ! -f "${PREBUILT_MDD_DIR}/lib/botan-3.lib" ]]; then
  extra_build_param="--msvc-runtime=MDd --debug-mode"
  build_botan "${PREBUILT_MDD_DIR}" "${extra_build_param}" MDd
fi

readonly ALL_END_TIME=$(date +%s)
readonly ALL_ELAPSED_TIME=$((ALL_END_TIME - ALL_START_TIME))
echo "build all botan execution time: ${ALL_ELAPSED_TIME} seconds" >> "${BUILD_LOG_PATH}"
