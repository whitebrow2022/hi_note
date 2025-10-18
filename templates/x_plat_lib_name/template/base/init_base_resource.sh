#!/bin/bash
#
# int base resource

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
readonly BASE_GROUP_DIR=$(realpath "${BASH_DIR}")
readonly BASE_SCRIPT_DIR=$(realpath "${BASE_GROUP_DIR}/script")
readonly ROOT_PROJECT_DIR=${BASE_GROUP_DIR}

readonly LOG_TAG="[base]"

source "${BASE_SCRIPT_DIR}/common.sh"

echo_info "begin"

echo_green "This is ${OS_NAME} system"
echo_green "BASE_GROUP_DIR: ${BASE_GROUP_DIR}"

readonly GENERATE_VERSION_RC_BASH_SCRIPT="${BASE_SCRIPT_DIR}/win/generate_win_version_rc.sh"
readonly GENERATE_FRAMEWORK_INFO_PLIST_BASH_SCRIPT="${BASE_SCRIPT_DIR}/mac/generate_mac_framework_info_plist.sh"

# generate x_plat_lib_name_base version rc
readonly BASE_LIB_RES_DIR="${BASE_GROUP_DIR}/x_plat_lib_name_base/res"
readonly BASE_LIB_RES_WIN_DIR="${BASE_LIB_RES_DIR}/win"
readonly BASE_LIB_RES_MAC_DIR="${BASE_LIB_RES_DIR}/mac"
input_branding_file="${BASE_LIB_RES_DIR}/x_plat_lib_name_base.branding.in"
if [[ ! -f "${input_branding_file}" ]]; then
  echo_red "${input_branding_file} not exist"
  exit 1
fi
input_version_file="${BASE_LIB_RES_DIR}/x_plat_lib_name_base.version.in"
generate_version_in_file_if_needed "${input_version_file}"
if [[ "${OS_NAME}" == "${OS_WINDOWS}" ]]; then
  if [[ ! -d "${BASE_LIB_RES_WIN_DIR}" ]]; then
    mkdir -p "${BASE_LIB_RES_WIN_DIR}"
  fi
  output_version_rc_file="${BASE_LIB_RES_WIN_DIR}/x_plat_lib_name_base_version.rc"
  execute_bash_script "${GENERATE_VERSION_RC_BASH_SCRIPT}" "${input_branding_file}" "${input_version_file}" "${output_version_rc_file}"
elif [[ "${OS_NAME}" == "${OS_MACOS}" ]]; then
  if [[ ! -d "${BASE_LIB_RES_MAC_DIR}" ]]; then
    mkdir -p "${BASE_LIB_RES_MAC_DIR}"
  fi
  output_info_plist_file="${BASE_LIB_RES_MAC_DIR}/x_plat_lib_name_base_info.plist"
  execute_bash_script "${GENERATE_FRAMEWORK_INFO_PLIST_BASH_SCRIPT}" "${input_branding_file}" "${input_version_file}" "${output_info_plist_file}"
else
  echo "unknown"
fi

# generate x_plat_lib_name_hook version rc
readonly HOOK_LIB_RES_DIR="${BASE_GROUP_DIR}/x_plat_lib_name_hook/res"
input_branding_file="${HOOK_LIB_RES_DIR}/x_plat_lib_name_hook.branding.in"
if [[ ! -f "${input_branding_file}" ]]; then
  echo_red "${input_branding_file} not exist"
  exit 1
fi
input_version_file="${HOOK_LIB_RES_DIR}/x_plat_lib_name_hook.version.in"
generate_version_in_file_if_needed "${input_version_file}"
if [[ "${OS_NAME}" == "${OS_WINDOWS}" ]]; then
  readonly HOOK_LIB_RES_WIN_DIR="${HOOK_LIB_RES_DIR}/win"
  if [[ ! -d "${HOOK_LIB_RES_WIN_DIR}" ]]; then
    mkdir -p "${HOOK_LIB_RES_WIN_DIR}"
  fi
  output_version_rc_file="${HOOK_LIB_RES_WIN_DIR}/x_plat_lib_name_hook_version.rc"
  execute_bash_script "${GENERATE_VERSION_RC_BASH_SCRIPT}" "${input_branding_file}" "${input_version_file}" "${output_version_rc_file}"
elif [[ "${OS_NAME}" == "${OS_MACOS}" ]]; then
  readonly HOOK_LIB_RES_MAC_DIR="${HOOK_LIB_RES_DIR}/mac"
  if [[ ! -d "${HOOK_LIB_RES_MAC_DIR}" ]]; then
    mkdir -p "${HOOK_LIB_RES_MAC_DIR}"
  fi
  output_info_plist_file="${HOOK_LIB_RES_MAC_DIR}/x_plat_lib_name_hook_info.plist"
  execute_bash_script "${GENERATE_FRAMEWORK_INFO_PLIST_BASH_SCRIPT}" "${input_branding_file}" "${input_version_file}" "${output_info_plist_file}"
else
  echo "unknown"
fi

# generate x_plat_lib_name_qt_common version rc
readonly QT_COMMON_LIB_DIR="${BASE_GROUP_DIR}/x_plat_lib_name_qt_common"
if [[ -d "${QT_COMMON_LIB_DIR}" ]]; then
  readonly QT_COMMON_LIB_RES_DIR="${QT_COMMON_LIB_DIR}/res"
  readonly QT_COMMON_LIB_RES_WIN_DIR="${QT_COMMON_LIB_RES_DIR}/win"
  readonly QT_COMMON_LIB_RES_MAC_DIR="${QT_COMMON_LIB_RES_DIR}/mac"
  input_branding_file="${QT_COMMON_LIB_RES_DIR}/x_plat_lib_name_qt_common.branding.in"
  if [[ ! -f "${input_branding_file}" ]]; then
    echo_red "${input_branding_file} not exist"
    exit 1
  fi
  input_version_file="${QT_COMMON_LIB_RES_DIR}/x_plat_lib_name_qt_common.version.in"
  generate_version_in_file_if_needed "${input_version_file}"
  if [[ "$OSTYPE" == "msys" || "$OSTYPE" == "cygwin" ]]; then
    if [[ ! -d "${QT_COMMON_LIB_RES_WIN_DIR}" ]]; then
      mkdir -p "${QT_COMMON_LIB_RES_WIN_DIR}"
    fi
    output_version_rc_file="${QT_COMMON_LIB_RES_WIN_DIR}/x_plat_lib_name_qt_common_version.rc"
    execute_bash_script "${GENERATE_VERSION_RC_BASH_SCRIPT}" "${input_branding_file}" "${input_version_file}" "${output_version_rc_file}"
  else
    if [[ ! -d "${QT_COMMON_LIB_RES_MAC_DIR}" ]]; then
      mkdir -p "${QT_COMMON_LIB_RES_MAC_DIR}"
    fi
    output_info_plist_file="${QT_COMMON_LIB_RES_MAC_DIR}/x_plat_lib_name_qt_common_info.plist"
    execute_bash_script "${GENERATE_FRAMEWORK_INFO_PLIST_BASH_SCRIPT}" "${input_branding_file}" "${input_version_file}" "${output_info_plist_file}"
  fi
fi

# generate x_plat_lib_name_win_uikit version rc
readonly WIN_UIKIT_LIB_RES_DIR="${BASE_GROUP_DIR}/x_plat_lib_name_win_uikit/res"
input_branding_file="${WIN_UIKIT_LIB_RES_DIR}/x_plat_lib_name_win_uikit.branding.in"
if [[ ! -f "${input_branding_file}" ]]; then
  echo_red "${input_branding_file} not exist"
  exit 1
fi
input_version_file="${WIN_UIKIT_LIB_RES_DIR}/x_plat_lib_name_win_uikit.version.in"
generate_version_in_file_if_needed "${input_version_file}"
if [[ "${OS_NAME}" == "${OS_WINDOWS}" ]]; then
  readonly WIN_UIKIT_LIB_RES_WIN_DIR="${WIN_UIKIT_LIB_RES_DIR}/win"
  if [[ ! -d "${WIN_UIKIT_LIB_RES_WIN_DIR}" ]]; then
    mkdir -p "${WIN_UIKIT_LIB_RES_WIN_DIR}"
  fi
  output_version_rc_file="${WIN_UIKIT_LIB_RES_WIN_DIR}/x_plat_lib_name_win_uikit_version.rc"
  execute_bash_script "${GENERATE_VERSION_RC_BASH_SCRIPT}" "${input_branding_file}" "${input_version_file}" "${output_version_rc_file}"
fi

echo_info "end"
