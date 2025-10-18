#!/bin/bash
#
# deploy x_plat_lib_name base example

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

readonly BASE_GROUP_DIR=$(realpath "${BASH_DIR}/../base")
readonly BASE_SCRIPT_DIR=$(realpath "${BASE_GROUP_DIR}/script")
readonly REPO_DIR=$(realpath "${BASH_DIR}/../../../..")
readonly TOOLS_DIR=$(realpath "${REPO_DIR}/tools")
readonly THIRD_PARTY_DIR=$(realpath "${REPO_DIR}/third_party")

readonly RC_EDIT_CMD="${TOOLS_DIR}/rcedit/rcedit-x64.exe"

# nsis
readonly NSIS_DIR="C:/Program Files (x86)/NSIS"
export PATH=${PATH}:"${NSIS_DIR}"

readonly LOG_TAG="[deploy product]"

source "${BASE_SCRIPT_DIR}/common.sh"

echo_info "begin"

if [ -z "$1" ]; then
  readonly VERSION="0.1.0.1"
else
  readonly VERSION="$1"
fi

function sign_dll_if_needed() {
  if [[ ! -f "${RC_EDIT_CMD}" ]]; then
    echo_red "${RC_EDIT_CMD} not exist"
    return 0
  fi

  local release_out_dir=$1

  # collect .dll
  local dll_full_paths=()
  while IFS= read -r bin_file; do
    dll_full_paths+=("$bin_file")
  done < <(find "$release_out_dir" -type f -name "*.dll")
  for dll_full_path in "${dll_full_paths[@]}"; do
    local bin_file_name="$(realpath --relative-to="$release_out_dir" "$dll_full_path")"
    local bin_name=${bin_file_name%.*}
    # Get the full version string
    local version_str=$(${RC_EDIT_CMD} "${dll_full_path}" --get-version-string "FileVersion")
    # Extract the main version (major version)
    local main_version=$(echo $version_str | cut -d '.' -f 1)
    echo_info "${bin_file_name} main version: ${main_version}"
    if [[ -z "$main_version" ]] || [[ "$main_version" == "0" ]]; then
      echo_info "sign ${bin_file_name}"
      ${RC_EDIT_CMD} "${dll_full_path}" --set-file-version "${VERSION}"
      ${RC_EDIT_CMD} "${dll_full_path}" --set-product-version "${VERSION}"
    fi
  done
}

function sign_exe_if_needed() {
  if [[ ! -f "${RC_EDIT_CMD}" ]]; then
    echo_red "${RC_EDIT_CMD} not exist"
    return 0
  fi

  local release_out_dir=$1

  # collect .exe
  local dll_full_paths=()
  while IFS= read -r bin_file; do
    dll_full_paths+=("$bin_file")
  done < <(find "$release_out_dir" -type f -name "*.exe")
  for dll_full_path in "${dll_full_paths[@]}"; do
    local bin_file_name="$(realpath --relative-to="$release_out_dir" "$dll_full_path")"
    local bin_name=${bin_file_name%.*}
    # Get the full version string
    local version_str=$(${RC_EDIT_CMD} "${dll_full_path}" --get-version-string "FileVersion")
    # Extract the main version (major version)
    local main_version=$(echo $version_str | cut -d '.' -f 1)
    echo_info "${bin_file_name} main version: ${main_version}"
    if [[ -z "$main_version" ]] || [[ "$main_version" == "0" ]]; then
      echo_info "sign ${bin_file_name}"
      ${RC_EDIT_CMD} "${dll_full_path}" --set-file-version "${VERSION}"
      ${RC_EDIT_CMD} "${dll_full_path}" --set-product-version "${VERSION}"
    fi
  done
}

function sign_if_needed() {
  local release_out_dir=$1

  sign_dll_if_needed "${release_out_dir}"
  sign_exe_if_needed "${release_out_dir}"
}

readonly CMAKE_BUILD_DIR="${REPO_DIR}/package/x_plat_lib_name"
readonly CMAKE_PACKAGE_DIR="${CMAKE_BUILD_DIR}/package"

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
CMAKE_PACKAGE_OUT_DIR="${CMAKE_PACKAGE_DIR}/win64"
sign_if_needed "${CMAKE_BUILD_OUT_DIR}/bin/release"
# package
cpack -G NSIS -C Release -B "${CMAKE_PACKAGE_OUT_DIR}" --config "${CMAKE_BUILD_OUT_DIR}/CPackConfig.cmake"
echo_info project end

QT_NAME=qt5.15.17
# qt 5.15.17 static 
CUSTOM_QT_ENV_DIR="${THIRD_PARTY_DIR}/qt/${QT_NAME}/static/static_msvc2022_64"
echo_green "CUSTOM_QT_ENV_DIR: ${CUSTOM_QT_ENV_DIR}"
if [[ -f "${CUSTOM_QT_ENV_DIR}/bin/moc.exe" ]]; then
  echo_info ${QT_NAME} static project begin
  CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/static/${QT_NAME}"
  sign_if_needed "${CMAKE_BUILD_OUT_DIR}/bin/release"
  # package
  echo_info ${QT_NAME} static project end
fi
# qt 5.15.17 shared
CUSTOM_QT_ENV_DIR="${THIRD_PARTY_DIR}/qt/${QT_NAME}/shared/shared_msvc2022_64"
echo_green "CUSTOM_QT_ENV_DIR: ${CUSTOM_QT_ENV_DIR}"
if [[ -f "${CUSTOM_QT_ENV_DIR}/bin/moc.exe" ]]; then
  echo_info ${QT_NAME} shared project begin
  CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/shared/${QT_NAME}"
  CMAKE_PACKAGE_OUT_DIR="${CMAKE_PACKAGE_DIR}/shared/${QT_NAME}"
  sign_if_needed "${CMAKE_BUILD_OUT_DIR}/bin/release"
  # package
  cpack -G NSIS -C Release -B "${CMAKE_PACKAGE_OUT_DIR}" --config "${CMAKE_BUILD_OUT_DIR}/CPackConfig.cmake"
  if [ $? -ne 0 ]; then
    echo_red "${QT_NAME} shared Error: CMake package failed!"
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
  sign_if_needed "${CMAKE_BUILD_OUT_DIR}/bin/release"
  # package
  echo_info ${QT_NAME} static project end
fi
# qt 6.8.3 shared
CUSTOM_QT_ENV_DIR="${THIRD_PARTY_DIR}/qt/${QT_NAME}/shared/shared_msvc2022_64"
echo_green "CUSTOM_QT_ENV_DIR: ${CUSTOM_QT_ENV_DIR}"
if [[ -f "${CUSTOM_QT_ENV_DIR}/bin/moc.exe" ]]; then
  echo_info ${QT_NAME} shared project begin
  CMAKE_BUILD_OUT_DIR="${CMAKE_BUILD_DIR}/shared/${QT_NAME}"
  CMAKE_PACKAGE_OUT_DIR="${CMAKE_PACKAGE_DIR}/shared/${QT_NAME}"
  sign_if_needed "${CMAKE_BUILD_OUT_DIR}/bin/release"
  # package
  cpack -G NSIS -C Release -B "${CMAKE_PACKAGE_OUT_DIR}" --config "${CMAKE_BUILD_OUT_DIR}/CPackConfig.cmake"
  if [ $? -ne 0 ]; then
    echo_red "${QT_NAME} shared Error: CMake package failed!"
    exit 1
  fi
  echo_info ${QT_NAME} shared project end
fi


echo_info "end"
