#!/bin/bash
#
# generate x_plat_lib_name base example

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

readonly BASE_GROUP_DIR=$(realpath "${BASH_DIR}/../base")
readonly BASE_SCRIPT_DIR=$(realpath "${BASE_GROUP_DIR}/script")
readonly ROOT_PROJECT_DIR=$(realpath "${BASH_DIR}/..")
readonly REPO_DIR=$(realpath "${BASH_DIR}/../../../..")
readonly THIRD_PARTY_DIR=$(realpath "${REPO_DIR}/third_party")

readonly LOG_TAG="[generate product]"

source "${BASE_SCRIPT_DIR}/common.sh"

echo_info "begin"

readonly INIT_BASH_SCRIPT="${ROOT_PROJECT_DIR}/init_x_plat_lib_name_resource.sh"
execute_bash_script "${INIT_BASH_SCRIPT}"

if [ -z "$1" ]; then
  readonly VERSION="0.1.0.1"
else
  readonly VERSION="$1"
fi

readonly QT_OPENSSL_MT_DIR="${THIRD_PARTY_DIR}/openssl/prebuilt/mt"
readonly QT_OPENSSL_MD_DIR="${THIRD_PARTY_DIR}/openssl/prebuilt/md"

readonly CMAKE_SRC_DIR="${ROOT_PROJECT_DIR}"
readonly CMAKE_BUILD_DIR="${REPO_DIR}/package/x_plat_lib_name"

# find qt env
if [[ -z "${QT_ENV_DIR}" ]]; then
  if [[ -f "${QT_DIR}/bin/moc" ]]; then
    readonly QT_ENV_DIR="${QT_DIR}"
  elif [[ -f "${QTDIR}/bin/moc" ]]; then
    readonly QT_ENV_DIR="${QT_DIR}"
  else
    echo_red "qt env not found!"
    echo_red "need set qt env: QT_DIR or QTDIR"
    exit 1
  fi
fi
echo_green "QT_ENV_DIR: ${QT_ENV_DIR}"
echo_info project begin
CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/win64"
# generate
cmake -S "${CMAKE_SRC_DIR}" -B "${CMAKE_BUILD_OUT_DIR}" -G "Visual Studio 17 2022" -A x64 -T v143 -DCMAKE_CONFIGURATION_TYPES="Debug;Release" -DABSL_BUILD_TESTING:BOOL=OFF -DUSE_STATIC_LIBS:BOOL=OFF -DCMAKE_PREFIX_PATH=${QT_ENV_DIR} -DQT_OPENSSL_DIR="${QT_OPENSSL_MD_DIR}" -DUSE_OPENSSL:BOOL=ON -DQT:BOOL=ON -DREQUIRE_ADMINISTRATOR:BOOL=ON -DCUSTOM_PRODUCT_VERSION=${VERSION}
if [ $? -ne 0 ]; then
  echo_red " Error: CMake configuration failed!"
  exit 1
fi
echo_info project end


QT_NAME=qt5.15.17
# qt 5.15.17 static 
CUSTOM_QT_ENV_DIR="${THIRD_PARTY_DIR}/qt/${QT_NAME}/static/static_msvc2022_64"
echo_green "CUSTOM_QT_ENV_DIR: ${CUSTOM_QT_ENV_DIR}"
if [[ -f "${CUSTOM_QT_ENV_DIR}/bin/moc.exe" ]]; then
  echo_info ${QT_NAME} static project begin
  CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/static/${QT_NAME}"
  # generate
  cmake -S "${CMAKE_SRC_DIR}" -B "${CMAKE_BUILD_OUT_DIR}" -G "Visual Studio 17 2022" -A x64 -T v143 -DCMAKE_CONFIGURATION_TYPES="Debug;Release" -DABSL_BUILD_TESTING:BOOL=OFF -DUSE_STATIC_LIBS:BOOL=ON -DCMAKE_PREFIX_PATH=${CUSTOM_QT_ENV_DIR} -DQT_OPENSSL_DIR="${QT_OPENSSL_MT_DIR}" -DUSE_OPENSSL:BOOL=ON -DQT:BOOL=ON -DREQUIRE_ADMINISTRATOR:BOOL=ON -DCUSTOM_PRODUCT_VERSION=${VERSION}
  if [ $? -ne 0 ]; then
    echo_red "${QT_NAME} static Error: CMake configuration failed!"
    exit 1
  fi
  echo_info ${QT_NAME} static project end
fi
# qt 5.15.17 shared
CUSTOM_QT_ENV_DIR="${THIRD_PARTY_DIR}/qt/${QT_NAME}/shared/shared_msvc2022_64"
echo_green "CUSTOM_QT_ENV_DIR: ${CUSTOM_QT_ENV_DIR}"
if [[ -f "${CUSTOM_QT_ENV_DIR}/bin/moc.exe" ]]; then
  echo_info ${QT_NAME} shared project begin
  CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/shared/${QT_NAME}"
  # generate
  cmake -S "${CMAKE_SRC_DIR}" -B "${CMAKE_BUILD_OUT_DIR}" -G "Visual Studio 17 2022" -A x64 -T v143 -DCMAKE_CONFIGURATION_TYPES="Debug;Release" -DABSL_BUILD_TESTING:BOOL=OFF -DUSE_STATIC_LIBS:BOOL=OFF -DCMAKE_PREFIX_PATH=${CUSTOM_QT_ENV_DIR} -DQT_OPENSSL_DIR="${QT_OPENSSL_MD_DIR}" -DUSE_OPENSSL:BOOL=ON -DQT:BOOL=ON -DREQUIRE_ADMINISTRATOR:BOOL=ON -DCUSTOM_PRODUCT_VERSION=${VERSION}
  if [ $? -ne 0 ]; then
    echo_red "${QT_NAME} shared Error: CMake configuration failed!"
    exit 1
  fi
  echo_info ${QT_NAME} shared project end
fi


QT_NAME=qt6.8.3
# qt 6.8.3 static 
CUSTOM_QT_ENV_DIR="${THIRD_PARTY_DIR}/qt/${QT_NAME}/static/static_msvc2022_64"
echo_green "CUSTOM_QT_ENV_DIR: ${CUSTOM_QT_ENV_DIR}"
if [[ -f "${CUSTOM_QT_ENV_DIR}/bin/moc.exe" ]]; then
  echo_info ${QT_NAME} static project begin
  CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/static/${QT_NAME}"
  # generate
  cmake -S "${CMAKE_SRC_DIR}" -B "${CMAKE_BUILD_OUT_DIR}" -G "Visual Studio 17 2022" -A x64 -T v143 -DCMAKE_CONFIGURATION_TYPES="Debug;Release" -DABSL_BUILD_TESTING:BOOL=OFF -DUSE_STATIC_LIBS:BOOL=ON -DCMAKE_PREFIX_PATH=${CUSTOM_QT_ENV_DIR} -DQT_OPENSSL_DIR="${QT_OPENSSL_MT_DIR}" -DUSE_OPENSSL:BOOL=ON -DQT:BOOL=ON -DREQUIRE_ADMINISTRATOR:BOOL=ON -DCUSTOM_PRODUCT_VERSION=${VERSION}
  if [ $? -ne 0 ]; then
    echo_red "${QT_NAME} static Error: CMake configuration failed!"
    exit 1
  fi
  echo_info ${QT_NAME} static project end
fi
# qt 6.8.3 shared
CUSTOM_QT_ENV_DIR="${THIRD_PARTY_DIR}/qt/${QT_NAME}/shared/shared_msvc2022_64"
echo_green "CUSTOM_QT_ENV_DIR: ${CUSTOM_QT_ENV_DIR}"
if [[ -f "${CUSTOM_QT_ENV_DIR}/bin/moc.exe" ]]; then
  echo_info ${QT_NAME} shared project begin
  CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/shared/${QT_NAME}"
  # generate
  cmake -S "${CMAKE_SRC_DIR}" -B "${CMAKE_BUILD_OUT_DIR}" -G "Visual Studio 17 2022" -A x64 -T v143 -DCMAKE_CONFIGURATION_TYPES="Debug;Release" -DABSL_BUILD_TESTING:BOOL=OFF -DUSE_STATIC_LIBS:BOOL=OFF -DCMAKE_PREFIX_PATH=${CUSTOM_QT_ENV_DIR} -DQT_OPENSSL_DIR="${QT_OPENSSL_MD_DIR}" -DUSE_OPENSSL:BOOL=ON -DQT:BOOL=ON -DREQUIRE_ADMINISTRATOR:BOOL=ON -DCUSTOM_PRODUCT_VERSION=${VERSION}
  if [ $? -ne 0 ]; then
    echo_red "${QT_NAME} shared Error: CMake configuration failed!"
    exit 1
  fi
  echo_info ${QT_NAME} shared project end
fi


echo_info "end"
