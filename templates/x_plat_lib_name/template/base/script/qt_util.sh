#!/bin/bash
#
# qt util

if [[ -z "${BASE_SCRIPT_DIR}" ]]; then
  readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
  readonly BASE_SCRIPT_DIR=$(realpath "${BASH_DIR}/../../base/script")
fi

echo "BASE_SCRIPT_DIR: ${BASE_SCRIPT_DIR}"

source "${BASE_SCRIPT_DIR}/echo_util.sh"
source "${BASE_SCRIPT_DIR}/os_name.sh"

if [[ -z "${LRELEASE_PATH}" ]]; then
  if [[ "${OS_NAME}" == "${OS_WINDOWS}" ]]; then
    # find qt env
    if [[ -f "${QT_DIR}/bin/lrelease.exe" ]]; then
      echo_info QT_DIR: ${QT_DIR}
      readonly QT_ENV_DIR="${QT_DIR}"
    elif [[ -f "${QTDIR}/bin/lrelease.exe" ]]; then
      echo_info QTDIR: ${QTDIR}
      readonly QT_ENV_DIR="${QTDIR}"
    else
      echo_red "qt env not found!"
      echo_red "need set qt env: QT_DIR or QTDIR"
      exit 1
    fi
    echo_info QT_ENV_DIR: ${QT_ENV_DIR}
    readonly LRELEASE_PATH="${QT_ENV_DIR}/bin/lrelease.exe"
  elif [[ "${OS_NAME}" == "${OS_MACOS}" ]]; then
    readonly QT_6_8_0_DIR="${HOME}/QtOnline/6.8.0/macos"
    echo_info "QT_6_8_0_DIR: ${QT_6_8_0_DIR}"
    if [[ -f "${QT_6_8_0_DIR}/bin/lrelease" ]]; then
      QT_ENV_DIR="${QT_6_8_0_DIR}"
    elif [[ -f "${QT_DIR}/bin/lrelease" ]]; then
      echo_info QT_DIR: ${QT_DIR}
      QT_ENV_DIR="${QT_DIR}"
    elif [[ -f "${QTDIR}/bin/lrelease" ]]; then
      echo_info QTDIR: ${QTDIR}
      QT_ENV_DIR="${QT_DIR}"
    else
      echo_red "qt env not found!"
      echo_red "need set qt env: QT_DIR or QTDIR"
      exit 1
    fi
    echo_info QT_ENV_DIR: ${QT_ENV_DIR}
    readonly LRELEASE_PATH="${QT_ENV_DIR}/bin/lrelease"
  else
    echo_red "unknown"
  fi
  echo_info "LRELEASE_PATH: ${LRELEASE_PATH}"
fi

#######################################
# Execute a script to generate logo.qrc.
# Globals:
#   None
# Arguments:
#   1. ico dir
#   2. qrc path
#######################################
function generate_icon_qrc() {
  local res_log_tag="[icon][qrc]"
  echo_green "${res_log_tag} begin"
  local src_icon_dir="$1"
  local dest_icon_qrc_path="$2"
  if [[ ! -d "${src_icon_dir}" ]]; then
    echo_red "${src_icon_dir} not exist"
  fi
  # collect .ico
  ico_full_paths=()
  while IFS= read -r ico_file; do
    ico_full_paths+=("$ico_file")
  done < <(find "$src_icon_dir" -type f -name "*.ico")
  # write qrc  
  echo "<RCC>" > "${dest_icon_qrc_path}"
  echo " <qresource prefix=\"/\">" >> "${dest_icon_qrc_path}"
  for icon_full_path in "${ico_full_paths[@]}"; do
    local icon_name="$(realpath --relative-to="$src_icon_dir" "$icon_full_path")"
    echo "  <file>${icon_name}</file>" >> "${dest_icon_qrc_path}"
  done
  echo " </qresource>" >> "${dest_icon_qrc_path}"
  echo "</RCC>" >> "${dest_icon_qrc_path}"
  
  echo_green "${res_log_tag} end"
}

#######################################
# Execute a script to generate qm.qrc.
# Globals:
#   None
# Arguments:
#   1. ts dir
#   2. qm dir
#   3. qrc path
#   4. ts dir name
#######################################
function generate_qm_qrc() {
  local res_log_tag="[qm][qrc]"
  echo_green "${res_log_tag} begin"
  local src_ts_dir="$1"
  local src_qm_dir="$2"
  local dest_qrc_path="$3"
  local ts_dir_name="$4"
  if [[ ! -d "${src_ts_dir}" ]]; then
    echo_red "${src_ts_dir} not exist"
    exit 1
  fi
  if [[ ! -d "${src_qm_dir}" ]]; then
    echo_red "${src_qm_dir} not exist"
    exit 1
  fi
  # collect .ts
  ts_full_paths=()
  while IFS= read -r ts_file; do
    ts_full_paths+=("$ts_file")
  done < <(find "$src_ts_dir" -type f -name "*.ts")
  for ts_full_path in "${ts_full_paths[@]}"; do
    local ts_file_name="$(realpath --relative-to="$src_ts_dir" "$ts_full_path")"
    local ts_name=${ts_file_name%.*}
    ${LRELEASE_PATH} "${src_ts_dir}/${ts_file_name}" "${src_qm_dir}/${ts_name}.qm"
  done
  # collect .qm
  qm_full_paths=()
  while IFS= read -r qm_file; do
    qm_full_paths+=("$qm_file")
  done < <(find "$src_qm_dir" -type f -name "*.qm")
  echo "<RCC>" > "${dest_qrc_path}"
  echo " <qresource prefix=\"/\">" >> "${dest_qrc_path}"
  for qm_full_path in "${qm_full_paths[@]}"; do
    local qm_file_name="$(realpath --relative-to="$src_qm_dir" "$qm_full_path")"
    echo "  <file>${ts_dir_name}/${qm_file_name}</file>" >> "${dest_qrc_path}"
  done
  echo " </qresource>" >> "${dest_qrc_path}"
  echo "</RCC>" >> "${dest_qrc_path}"
  echo_green "${res_log_tag} end"
}

#######################################
# Execute a script to generate ui.qrc.
# Globals:
#   None
# Arguments:
#   1. image dir path
#   2. qrc path
#   3. image root dir name
#######################################
function generate_ui_qrc() {
  local res_log_tag="[ui][qrc]"
  echo_green "${res_log_tag} begin"
  local src_ui_images_dir="$1"
  local dest_ui_images_qrc_path="$2"
  local images_dir_name="$3"
  if [[ ! -d "${src_ui_images_dir}" ]]; then
    if [[ -f "${dest_ui_images_qrc_path}" ]]; then
      return;
    fi
    echo_red "${res_log_tag} failed: ${src_ui_images_dir} not exist"
    exit 1
  fi
  
  # collect .qm
  image_full_paths=()
  while IFS= read -r image_file; do
    image_full_paths+=("$image_file")
  done < <(find "$src_ui_images_dir" -type f -name "*.png")
  # generate qrc
  echo "<RCC>" > "${dest_ui_images_qrc_path}"
  echo " <qresource prefix=\"/\">" >> "${dest_ui_images_qrc_path}"
  for image_full_path in "${image_full_paths[@]}"; do
    local image_file_name="$(realpath --relative-to="$src_ui_images_dir" "$image_full_path")"
    echo "  <file>${images_dir_name}/${image_file_name}</file>" >> "${dest_ui_images_qrc_path}"
  done
  echo " </qresource>" >> "${dest_ui_images_qrc_path}"
  echo "</RCC>" >> "${dest_ui_images_qrc_path}"
  echo_green "${res_log_tag} end"
}
