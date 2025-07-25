#!/bin/bash
#

# 参考文档:
# https://github.com/openssl/openssl/blob/master/NOTES-WINDOWS.md
# https://iocafe-doc.readthedocs.io/en/latest/dev-tools/windows/200111-building-with-opensll-on-windows.html
# win64 编译openssl
# 前置条件
# 1. Perl https://strawberryperl.com/
# 2. MSVC
# 3. NASM https://www.nasm.us/

readonly BASH_DIR="$( cd -- "$(dirname "$0")" >/dev/null 2>&1 ; pwd -P )"

# openssl lib
readonly SSL_PREBUILT_ROOT_DIR="${BASH_DIR}/prebuilt"
readonly SSL_STATIC_PREBUILT_DIR="${SSL_PREBUILT_ROOT_DIR}/mt"
readonly SSL_SHARED_PREBUILT_DIR="${SSL_PREBUILT_ROOT_DIR}/md"

if [ -f "${SSL_STATIC_PREBUILT_DIR}/include/openssl/ssl.h" ] && [ -f "${SSL_SHARED_PREBUILT_DIR}/include/openssl/ssl.h" ] ; then
  echo "openssl lib exist"
  exit 0
fi

readonly REPO_DIR=$(realpath "${BASH_DIR}/../..")
readonly TOOLS_DIR="${REPO_DIR}/tools"

# Perl bin path
readonly PERL_EXE_NAME="perl.exe"
readonly PERL_EXE="${PERL_EXE_NAME}"

SRC_PERL_DIR="/d/Strawberry/perl/bin"
if [[ -f "${SRC_PERL_DIR}/${PERL_EXE_NAME}" ]]; then
  PERL_DIR="${SRC_PERL_DIR}"
fi
SRC_PERL_DIR="/c/Strawberry/perl/bin"
if [[ -f "${SRC_PERL_DIR}/${PERL_EXE_NAME}" ]]; then
  PERL_DIR="${SRC_PERL_DIR}"
fi

if [[ ! -f "${PERL_DIR}/${PERL_EXE_NAME}" ]]; then
  echo "perl not found"
  exit 1
fi

readonly NASM_DIR="${TOOLS_DIR}/nasm/nasm-2.16.03-win64"

readonly OPENSSL_SOURCE_DIR="${BASH_DIR}/openssl"

# msvc
readonly PREPARE_VS_ENV_BAT="${BASH_DIR}/prepare_vs_env.bat"
readonly VS_ENV_CONFIG="${BASH_DIR}/vs_env.sh"
readonly WIN_ARCH="x64"
"${PREPARE_VS_ENV_BAT}" "${WIN_ARCH}"
readonly VS_ENV_RET=$?
if [ ${VS_ENV_RET} -ne 0 ]; then
  # failed
  echo "setup vs2022 env failed!"
  exit 1
fi

# setup vs env
source "${VS_ENV_CONFIG}"

# setup tools
export PATH=${PERL_DIR}:${NASM_DIR}:${PATH}

# build
# fix: Locale 'Chinese (Simplified)_China.936' is unsupported, and may crash the interpreter.
export LANG=C
export LC_ALL=C

cd "${OPENSSL_SOURCE_DIR}"

if [[ ! -d "${SSL_STATIC_PREBUILT_DIR}" ]]; then
  mkdir -p "${SSL_STATIC_PREBUILT_DIR}"
fi
if [[ ! -d "${SSL_SHARED_PREBUILT_DIR}" ]]; then
  mkdir -p "${SSL_SHARED_PREBUILT_DIR}"
fi

readonly OPENSSL_COMMON_BUILT_PARAMS="threads no-deprecated VC-WIN64A no-tests no-ui-console"

readonly BUILD_LOG_PATH="${SSL_PREBUILT_ROOT_DIR}/build.log"
echo "build openssl begin" > "${BUILD_LOG_PATH}"
readonly ALL_START_TIME=$(date +%s)

function build_openssl() {
  git clean -xdf "${OPENSSL_SOURCE_DIR}"

  local ssl_prebuilt_dir=$1
  local ssl_prebuilt_build_dir="${ssl_prebuilt_dir}/build"
  local ssl_built_params=$2

  if [[ -d "${ssl_prebuilt_dir}" ]]; then
    rm -rvf "${ssl_prebuilt_dir}"
  fi
  if [[ ! -d "${ssl_prebuilt_build_dir}" ]]; then
    mkdir -p "${ssl_prebuilt_build_dir}"
  fi
  
  cd "${ssl_prebuilt_build_dir}"
  
  local start_time=$(date +%s)
  
  "${PERL_EXE}" "${OPENSSL_SOURCE_DIR}/Configure" ${OPENSSL_COMMON_BUILT_PARAMS} ${ssl_built_params} --prefix="${ssl_prebuilt_dir}" --openssldir="${ssl_prebuilt_dir}/SSL"
  if [[ ! -f "${ssl_prebuilt_build_dir}/makefile" ]]; then
    echo "makefile not exist"
    "${PERL_EXE}" "${OPENSSL_SOURCE_DIR}/Configure" ${OPENSSL_COMMON_BUILT_PARAMS} ${ssl_built_params} --prefix="${ssl_prebuilt_dir}" --openssldir="${ssl_prebuilt_dir}/SSL"
  fi
  
  nmake
  if [ $? -ne 0 ]; then
    echo "build ${ssl_built_params} openssl failed"
    rm -rf "${SSL_STATIC_PREBUILT_DIR}"
    rm -rf "${SSL_SHARED_PREBUILT_DIR}"
    exit 1
  fi
  echo "nmake ${ssl_built_params} lib finished, will install"
  nmake install_sw
  
  local end_time=$(date +%s)
  elapsed_time=$((end_time - start_time))
  echo "build ${ssl_built_params} openssl execution time: ${elapsed_time} seconds" >> "${BUILD_LOG_PATH}"
}

# mt static lib
G_SSL_PREBUILT_DIR="${BASH_DIR}/prebuilt_mt"
G_SSL_BUILD_PARAMS="no-shared --release"
# build
build_openssl "${G_SSL_PREBUILT_DIR}" "${G_SSL_BUILD_PARAMS}"

mkdir -p "${SSL_STATIC_PREBUILT_DIR}/lib"
# copy openssl header
cp -rf "${G_SSL_PREBUILT_DIR}/include" "${SSL_STATIC_PREBUILT_DIR}/"
# copy openssl lib
cp -f "${G_SSL_PREBUILT_DIR}/lib/libcrypto.lib" "${SSL_STATIC_PREBUILT_DIR}/lib/libcrypto.lib"
cp -f "${G_SSL_PREBUILT_DIR}/lib/libssl.lib" "${SSL_STATIC_PREBUILT_DIR}/lib/libssl.lib"

# mtd static lib
G_SSL_PREBUILT_DIR="${BASH_DIR}/prebuilt_mtd"
G_SSL_BUILD_PARAMS="no-shared --debug"
# build
build_openssl "${G_SSL_PREBUILT_DIR}" "${G_SSL_BUILD_PARAMS}"
# copy openssl lib
cp -f "${G_SSL_PREBUILT_DIR}/lib/libcrypto.lib" "${SSL_STATIC_PREBUILT_DIR}/lib/libcryptod.lib"
cp -f "${G_SSL_PREBUILT_DIR}/lib/libssl.lib" "${SSL_STATIC_PREBUILT_DIR}/lib/libssld.lib"

G_SSL_BIN_LIST=(
  "libssl-1_1-x64.dll"
  "libcrypto-1_1-x64.dll"
  "libssl-1_1-x64.pdb"
  "libcrypto-1_1-x64.pdb"
)

# md shared lib
G_SSL_PREBUILT_DIR="${BASH_DIR}/prebuilt_md"
G_SSL_BUILD_PARAMS="--release"
# build
build_openssl "${G_SSL_PREBUILT_DIR}" "${G_SSL_BUILD_PARAMS}"
mkdir -p "${SSL_SHARED_PREBUILT_DIR}/lib"
# copy openssl header
cp -rf "${G_SSL_PREBUILT_DIR}/include" "${SSL_SHARED_PREBUILT_DIR}/"
# copy openssl lib
cp -f "${G_SSL_PREBUILT_DIR}/lib/libcrypto.lib" "${SSL_SHARED_PREBUILT_DIR}/lib/libcrypto.lib"
cp -f "${G_SSL_PREBUILT_DIR}/lib/libssl.lib" "${SSL_SHARED_PREBUILT_DIR}/lib/libssl.lib"
G_SSL_PREBUILT_BIN_DIR="${G_SSL_PREBUILT_DIR}/bin"
SSL_BIN_OUTPUT_DIR="${SSL_SHARED_PREBUILT_DIR}/bin/release"
mkdir -p "${SSL_BIN_OUTPUT_DIR}"
for bin_file_name in "${G_SSL_BIN_LIST[@]}"; do
  cp -f "${G_SSL_PREBUILT_BIN_DIR}/${bin_file_name}" "${SSL_BIN_OUTPUT_DIR}/${bin_file_name}"
done

# mdd shared lib
G_SSL_PREBUILT_DIR="${BASH_DIR}/prebuilt_mdd"
G_SSL_BUILD_PARAMS="--debug"
# build
build_openssl "${G_SSL_PREBUILT_DIR}" "${G_SSL_BUILD_PARAMS}"
# copy openssl lib
cp -f "${G_SSL_PREBUILT_DIR}/lib/libcrypto.lib" "${SSL_SHARED_PREBUILT_DIR}/lib/libcryptod.lib"
cp -f "${G_SSL_PREBUILT_DIR}/lib/libssl.lib" "${SSL_SHARED_PREBUILT_DIR}/lib/libssld.lib"
G_SSL_PREBUILT_BIN_DIR="${G_SSL_PREBUILT_DIR}/bin"
SSL_BIN_OUTPUT_DIR="${SSL_SHARED_PREBUILT_DIR}/bin/debug"
mkdir -p "${SSL_BIN_OUTPUT_DIR}"
for bin_file_name in "${G_SSL_BIN_LIST[@]}"; do
  cp -f "${G_SSL_PREBUILT_BIN_DIR}/${bin_file_name}" "${SSL_BIN_OUTPUT_DIR}/${bin_file_name}"
done

readonly ALL_END_TIME=$(date +%s)
readonly ALL_ELAPSED_TIME=$((ALL_END_TIME - ALL_START_TIME))
echo "build all openssl execution time: ${ALL_ELAPSED_TIME} seconds" >> "${BUILD_LOG_PATH}"

cd "${BASH_DIR}"
