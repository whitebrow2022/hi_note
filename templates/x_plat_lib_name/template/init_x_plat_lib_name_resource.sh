#!/bin/bash
#
# int x_plat_lib_name resource

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

readonly REPO_DIR=$(realpath "${BASH_DIR}/../../..")
readonly REPO_RES_DIR="${REPO_DIR}/resource"
readonly CURR_RES_DIR=$(realpath "${BASH_DIR}/res")
readonly BASE_GROUP_DIR=$(realpath "${BASH_DIR}/base")
readonly BASE_SCRIPT_DIR=$(realpath "${BASE_GROUP_DIR}/script")
readonly ROOT_PROJECT_DIR=${BASH_DIR}

readonly LOG_TAG="[x_plat_lib_name]"

source "${BASE_SCRIPT_DIR}/common.sh"

echo_info "begin"

echo_green "This is ${OS_NAME} system"
echo_green "BASE_GROUP_DIR: ${BASE_GROUP_DIR}"


execute_bash_script "${BASE_GROUP_DIR}/init_base_resource.sh"

readonly GENERATE_VERSION_RC_BASH_SCRIPT="${BASE_SCRIPT_DIR}/win/generate_win_version_rc.sh"
readonly GENERATE_APP_INFO_PLIST_BASH_SCRIPT="${BASE_SCRIPT_DIR}/mac/generate_mac_app_info_plist.sh"
readonly GENERATE_FRAMEWORK_INFO_PLIST_BASH_SCRIPT="${BASE_SCRIPT_DIR}/mac/generate_mac_framework_info_plist.sh"

# generate x_plat_lib_name version rc
input_branding_file="${CURR_RES_DIR}/x_plat_lib_name.branding.in"
if [[ ! -f "${input_branding_file}" ]]; then
  echo_red "${input_branding_file} not exist"
  exit 1
fi
input_version_file="${CURR_RES_DIR}/x_plat_lib_name.version.in"
generate_version_in_file_if_needed "${input_version_file}"
if [[ "${OS_NAME}" == "${OS_WINDOWS}" ]]; then
  output_version_rc_file="${CURR_RES_DIR}/win/x_plat_lib_name_version.rc"
  execute_bash_script "${GENERATE_VERSION_RC_BASH_SCRIPT}" "${input_branding_file}" "${input_version_file}" "${output_version_rc_file}"
elif [[ "${OS_NAME}" == "${OS_MACOS}" ]]; then
  output_info_plist_file="${CURR_RES_DIR}/mac/x_plat_lib_name_info.plist"
  execute_bash_script "${GENERATE_FRAMEWORK_INFO_PLIST_BASH_SCRIPT}" "${input_branding_file}" "${input_version_file}" "${output_info_plist_file}"
else
  echo "unknown"
fi

# generate x_plat_lib_name_ui version rc
input_branding_file="${CURR_RES_DIR}/x_plat_lib_name_ui.branding.in"
if [[ ! -f "${input_branding_file}" ]]; then
  echo_red "${input_branding_file} not exist"
  exit 1
fi
input_version_file="${CURR_RES_DIR}/x_plat_lib_name_ui.version.in"
generate_version_in_file_if_needed "${input_version_file}"
if [[ "${OS_NAME}" == "${OS_WINDOWS}" ]]; then
  output_version_rc_file="${CURR_RES_DIR}/win/x_plat_lib_name_ui_version.rc"
  execute_bash_script "${GENERATE_VERSION_RC_BASH_SCRIPT}" "${input_branding_file}" "${input_version_file}" "${output_version_rc_file}"
elif [[ "${OS_NAME}" == "${OS_MACOS}" ]]; then
  output_info_plist_file="${CURR_RES_DIR}/mac/x_plat_lib_name_ui_info.plist"
  execute_bash_script "${GENERATE_FRAMEWORK_INFO_PLIST_BASH_SCRIPT}" "${input_branding_file}" "${input_version_file}" "${output_info_plist_file}"
else
  echo "unknown"
fi

# copy images
curr_ui_images_dir="${CURR_RES_DIR}/images"
curr_ui_images_qrc_path="${CURR_RES_DIR}/x_plat_lib_name_ui.qrc"
(
  repo_notepad_images_dir="${REPO_RES_DIR}/images/notepad/images"
  if [[ ! -d "${repo_notepad_images_dir}" ]]; then
    if [[ -f "${curr_ui_images_qrc_path}" ]]; then
      return;
    fi
    echo_red "${repo_notepad_images_dir} not exist"
    exit 1
  fi
  if [[ ! -d "${curr_ui_images_dir}" ]]; then
    mkdir -p "${curr_ui_images_dir}"
  fi
  ui_image_name_list=(
    exit.png
    open.png
    info.png
    create.png
  )

  for image_name in "${ui_image_name_list[@]}"
  do
    src_image_path="${repo_notepad_images_dir}/${image_name}"
    dest_image_path="${curr_ui_images_dir}/${image_name}"
    if [[ -f "${src_image_path}" ]]; then
      cp -p "${src_image_path}" "${dest_image_path}"
    else
      echo_red "${src_image_path} not exist"
    fi
  done
)
# generate images to qrc
generate_ui_qrc "${curr_ui_images_dir}" "${curr_ui_images_qrc_path}" "images"

# generate x_plat_lib_name_app version rc
input_branding_file="${CURR_RES_DIR}/x_plat_lib_name_app.branding.in"
input_version_file="${CURR_RES_DIR}/x_plat_lib_name_app.version.in"
generate_version_in_file_if_needed "${input_version_file}"
if [[ "${OS_NAME}" == "${OS_WINDOWS}" ]]; then
  output_version_rc_file="${CURR_RES_DIR}/win/x_plat_lib_name_app_version.rc"
  execute_bash_script "${GENERATE_VERSION_RC_BASH_SCRIPT}" "${input_branding_file}" "${input_version_file}" "${output_version_rc_file}"
  # icon path to icon.qrc
  generate_icon_qrc "${CURR_RES_DIR}/win" "${CURR_RES_DIR}/win/x_plat_lib_name_app_logo.qrc"
elif [[ "${OS_NAME}" == "${OS_MACOS}" ]]; then
  output_info_plist_file="${CURR_RES_DIR}/mac/x_plat_lib_name_app_info.plist"
  execute_bash_script "${GENERATE_APP_INFO_PLIST_BASH_SCRIPT}" "${input_branding_file}" "${input_version_file}" "${output_info_plist_file}"
  main_menu_storyboard="${CURR_RES_DIR}/mac/MainMenu.storyboard"
  if [[ -f "${main_menu_storyboard}" ]]; then
    output_info_plist_file="${CURR_RES_DIR}/mac/x_plat_lib_name_app_info_with_main_menu.plist"
    execute_bash_script "${GENERATE_APP_INFO_PLIST_BASH_SCRIPT}" "${input_branding_file}" "${input_version_file}" "${output_info_plist_file}" "${main_menu_storyboard}"
  fi
else
  echo "unknown"
fi

# 1. ts to qm; 2. qm to qrc 
generate_qm_qrc "${CURR_RES_DIR}/translations" "${CURR_RES_DIR}/translations" "${CURR_RES_DIR}/x_plat_lib_name_ui_qm.qrc" "translations"

echo_info "end"
