#!/bin/bash
#

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

readonly BASE_GROUP_DIR=$(realpath "${BASH_DIR}/../../base")
readonly BASE_SCRIPT_DIR=$(realpath "${BASE_GROUP_DIR}/script")
readonly ROOT_PROJECT_DIR=${BASE_GROUP_DIR}

readonly LOG_TAG="[base_product]"

source "${BASE_SCRIPT_DIR}/common.sh"

echo_info "begin"

readonly INIT_BASH_SCRIPT="${BASH_DIR}/res/init_app_resource.sh"
execute_bash_script "${INIT_BASH_SCRIPT}"

readonly CMAKE_SRC_DIR="${BASH_DIR}"
readonly CMAKE_BUILD_DIR="${BASH_DIR}/build"

# qt 6.8.0
readonly QT_6_8_0_DIR="${HOME}/QtOnline/6.8.0/macos"
if [[ -d "${QT_6_8_0_DIR}" ]]; then
  QT_XCODE_PATH="${QT_6_8_0_DIR}"
  CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/mac_qt6.8.0_x64"
  # generate
  echo_green "generate mac project ..."
  cmake -S "${CMAKE_SRC_DIR}"  -B "${CMAKE_BUILD_OUT_DIR}" -G "Xcode" -DCMAKE_OSX_ARCHITECTURES=x86_64 -DCMAKE_PREFIX_PATH=${QT_XCODE_PATH} -DQT_DEP_DIR=${QT_XCODE_PATH}
fi

readonly REPO_QT_STATIC_DIR="${BASH_DIR}/../../../../../third_party/qt/qt6.8.0/static_mac_x64"
if [[ -f "${REPO_QT_STATIC_DIR}/bin/qmake" ]]; then
  # openssl
  readonly OPENSSL_DIR="${BASH_DIR}/../../../../../third_party/openssl/prebuilt"
  # readonly OPENSSL_USE_STATIC_LIBS=ON
  export OPENSSL_ROOT_DIR="${OPENSSL_DIR}"
  export OPENSSL_CRYPTO_LIBRARY="crypto"
  export OPENSSL_INCLUDE_DIR="${OPENSSL_DIR}/include"

  readonly TEST_CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/mac_static_x64"
  cmake -S "${CMAKE_SRC_DIR}" -B "${TEST_CMAKE_BUILD_OUT_DIR}" -G "Xcode" -DCMAKE_OSX_ARCHITECTURES=x86_64 -DCMAKE_PREFIX_PATH=${REPO_QT_STATIC_DIR} -DUSE_STATIC_LIBS:BOOL=ON -DCMAKE_CONFIGURATION_TYPES="Debug;Release"
else
  echo "${REPO_QT_STATIC_DIR} not exist"
fi

echo_info "end"
