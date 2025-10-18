#!/bin/bash
#
# generate lib

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

if [[ ! -z $1 ]]; then
  readonly LITTLE_UI_NAME=$1
  echo "little ui name: ${LITTLE_UI_NAME}" 
fi

readonly REPO_DIR=$(realpath "${BASH_DIR}/../..")
readonly SCAFFOLD_DIR="${REPO_DIR}/tools/scaffold"
readonly SCAFFOLD_INIT_BASH="${SCAFFOLD_DIR}/init_node_env.sh"
readonly SCAFFOLD_FORMAT_BASH="${SCAFFOLD_DIR}/format_cplusplus_code_style.sh"

# Ref：https://stackoverflow.com/questions/5947742/how-to-change-the-output-color-of-echo-in-linux
readonly ECHOC_RED='\033[0;31m'
readonly ECHOC_GREEN='\033[0;32m'
# No Color
readonly ECHOC_NORMAL='\033[0m'

function echo_red() {
  echo -e "${ECHOC_RED}$@${ECHOC_NORMAL}"
}

function echo_green() {
  echo -e "${ECHOC_GREEN}$@${ECHOC_NORMAL}"
}

echo_green "init node env ..."
bash "${SCAFFOLD_INIT_BASH}"
scaffold_init_ret=$?
if [ $scaffold_init_ret -eq 0 ]; then
  echo_green "init node env success"
else
  echo_red "init node env failed"
  exit 0
fi

readonly TEMPLATE_DIR="${BASH_DIR}/template"
readonly DEFAULT_DEST_DIR="${REPO_DIR}/templates/x_temp"
readonly SCAFFOLD_MAIN="${SCAFFOLD_DIR}/main.js"
readonly TEMPLATE_CONFIG_JSON_PATH="${BASH_DIR}/config.json"

echo_green "generate config json"
echo "{" > "${TEMPLATE_CONFIG_JSON_PATH}"
echo "  \"templateName\": \"x_plat_lib_name\"," >> "${TEMPLATE_CONFIG_JSON_PATH}"
echo "  \"templateBaseLibName\": \"x_plat_lib_name_base\"," >> "${TEMPLATE_CONFIG_JSON_PATH}"
echo "  \"templateHookLibName\": \"x_plat_lib_name_hook\"," >> "${TEMPLATE_CONFIG_JSON_PATH}"
echo "  \"templateProtoLibName\": \"x_plat_lib_name_proto\"," >> "${TEMPLATE_CONFIG_JSON_PATH}"
echo "  \"templateWinUikitLibName\": \"x_plat_lib_name_win_uikit\"," >> "${TEMPLATE_CONFIG_JSON_PATH}"
echo "  \"templateQtCommonLibName\": \"x_plat_lib_name_qt_common\"," >> "${TEMPLATE_CONFIG_JSON_PATH}"
echo "  \"templateUiLibName\": \"x_plat_lib_name_qt_ui\"," >> "${TEMPLATE_CONFIG_JSON_PATH}"
echo "  \"templateAppLibName\": \"x_plat_lib_name_qt_app\"," >> "${TEMPLATE_CONFIG_JSON_PATH}"
echo "  \"templateIgnoreLibs\": [" >> "${TEMPLATE_CONFIG_JSON_PATH}"
echo "    \"x_plat_lib_name_imgui_app\"," >> "${TEMPLATE_CONFIG_JSON_PATH}"
echo "    \"x_plat_lib_name_mfc_app\"" >> "${TEMPLATE_CONFIG_JSON_PATH}"
echo "  ]," >> "${TEMPLATE_CONFIG_JSON_PATH}"
echo "  \"needMacIcns\": false," >> "${TEMPLATE_CONFIG_JSON_PATH}"
echo "  \"needWinIco\": false" >> "${TEMPLATE_CONFIG_JSON_PATH}"
echo "}" >> "${TEMPLATE_CONFIG_JSON_PATH}"
echo_green "generate config json end"

echo_green "execute scaffold ..."
node "${SCAFFOLD_MAIN}" "${TEMPLATE_DIR}" "${DEFAULT_DEST_DIR}" "${TEMPLATE_CONFIG_JSON_PATH}"

# if parse key-value file by bash, every line of the file must have '\n' at line end
readonly SCAFFOLD_RET_FILE_PATH="${TEMPLATE_DIR}/scaffold_ret.txt"
new_project_dir_path=""
if [[ -f ${SCAFFOLD_RET_FILE_PATH} ]]; then
  while IFS='=' read -r key value; do
    echo ".."
    if [ $key = "projectDir" ]; then
      new_project_dir_path=$value
    fi
  done < "${SCAFFOLD_RET_FILE_PATH}"
fi
if [[ -f ${SCAFFOLD_RET_FILE_PATH} ]]; then
  rm -rf "${SCAFFOLD_RET_FILE_PATH}"
fi
if [[ -d "${new_project_dir_path}" ]]; then
  echo_green "execute scaffold success"
else
  echo_red "execute scaffold failed: ${scaffold_main_ret}"
  exit 0
fi

echo_green "execute format code ..."
readonly DEST_PROJECT_DIR="${new_project_dir_path}"
bash "${SCAFFOLD_FORMAT_BASH}" "${DEST_PROJECT_DIR}"
scaffold_format_ret=$?
if [ $scaffold_format_ret -eq 0 ]; then
  echo_green "execute format code success"
else
  echo_red "execute format code failed"
  exit 0
fi
