#!/bin/bash
#

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

readonly BASE_GROUP_DIR=$(realpath "${BASH_DIR}/base")
readonly BASE_SCRIPT_DIR=$(realpath "${BASE_GROUP_DIR}/script")
readonly ROOT_PROJECT_DIR=${BASH_DIR}

readonly LOG_TAG="[product]"

source "${BASE_SCRIPT_DIR}/common.sh"

echo_info "begin"

readonly INIT_BASH_SCRIPT="${ROOT_PROJECT_DIR}/init.sh"
execute_bash_script "${INIT_BASH_SCRIPT}"

# find qt env
readonly QT_6_8_0_DIR="${HOME}/QtOnline/6.8.0/macos"
echo "QT_6_8_0_DIR: ${QT_6_8_0_DIR}"
if [[ -f "${QT_6_8_0_DIR}/bin/qmake" ]]; then
  QT_ENV_DIR="${QT_6_8_0_DIR}"
elif [[ -f "${QT_DIR}/bin/moc" ]]; then
  QT_ENV_DIR="${QT_DIR}"
elif [[ -f "${QTDIR}/bin/moc" ]]; then
  QT_ENV_DIR="${QT_DIR}"
else
  echo "qt env not found!"
  echo "need set qt env: QT_DIR or QTDIR"
  exit 1
fi

readonly QT_XCODE_PATH="${QT_ENV_DIR}"

readonly CMAKE_SRC_DIR="${ROOT_PROJECT_DIR}"
readonly CMAKE_BUILD_DIR="${ROOT_PROJECT_DIR}/build"

readonly CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/mac_x64"

# generate
echo_green "generate mac project ..."
cmake -S "${CMAKE_SRC_DIR}" -B "${CMAKE_BUILD_OUT_DIR}" -G "Xcode" -DCMAKE_OSX_ARCHITECTURES=x86_64 -DCMAKE_PREFIX_PATH=${QT_XCODE_PATH} -DQT_DEP_DIR=${QT_XCODE_PATH}

readonly app_xcodeproj_name="x_plat_lib_name_product.xcodeproj"
app_xcodeproj="${CMAKE_SRC_DIR}/${app_xcodeproj_name}"
if ! [ -h "${app_xcodeproj}" ]; then
  ln -s "${CMAKE_BUILD_OUT_DIR}/${app_xcodeproj_name}" "${app_xcodeproj}"
fi

echo_green "generate mac project success"

readonly REPO_QT_STATIC_DIR="${ROOT_PROJECT_DIR}/../../../third_party/qt/qt6.8.0/static_mac_x64"
if [[ -f "${REPO_QT_STATIC_DIR}/bin/qmake" ]]; then
  # openssl
  readonly OPENSSL_DIR="${ROOT_PROJECT_DIR}/../../../third_party/openssl/prebuilt"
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
