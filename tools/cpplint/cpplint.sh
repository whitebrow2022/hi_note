#!/bin/bash
#
# cpplint

readonly CPPLINT_SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
# echo "${CPPLINT_SCRIPT_DIR}"

readonly REPO_DIR=$(readlink -f "${CPPLINT_SCRIPT_DIR}/../..")

if [[ $# -eq 0 || ! -d $1 ]]; then
  readonly CPP_CODE_DIR="${REPO_DIR}"
else
  readonly CPP_CODE_DIR="$1"
fi
echo "CPP_CODE_DIR: ${CPP_CODE_DIR}"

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

readonly CPPLINT_DEFINES_PATH="${REPO_DIR}/tools/cpplint/cpplint_defines.sh"
source "${CPPLINT_DEFINES_PATH}"

readonly CPPLINT_PYTHON_SCRIPT="${REPO_DIR}/tools/cpplint/src/cpplint.py"
if [[ -f "${CPPLINT_SCRIPT_DIR}/cpplint.exe" ]]; then
  readonly CPPLINT_CMD="${CPPLINT_SCRIPT_DIR}/cpplint.exe"
else
  readonly CPPLINT_CMD="${PYTHON2_PATH} ${CPPLINT_PYTHON_SCRIPT}"
fi
echo_green "[cpplint] cmd: ${CPPLINT_CMD}"

echo_green "[cpplint] start"

cpplint_ret='true'

while read relative_file_path; do
  need_ignore='false'
  file_path=$(readlink -f "${relative_file_path}")
  # echo "${file_path}"
  for ignore_lint_dir in ${IGNORE_LINT_DIR_LIST[@]}; do
    if [[ "${file_path}" == */"${ignore_lint_dir}"/* ]]; then
      #　echo "${file_path}"
      need_ignore='true'
      break
    fi
  done

  if [[ ${need_ignore} == 'true' ]]; then
    continue
  fi

  for ignore_lint_dir in ${IGNORE_LINT_DIR_HEADER_FILE_LIST[@]}; do
    if [[ "${file_path}" == *"/${ignore_lint_dir}/"*.h ]]; then
      # echo "${file_path}"
      need_ignore='true'
      break
    fi
  done

  if [[ ${need_ignore} == 'true' ]]; then
    continue
  fi 
  
  file_name=$(basename -- "${file_path}")
  for ignore_lint_file in ${IGNORE_LINT_FILE_LIST[@]}; do 
    if [[ "${file_name}" == "${ignore_lint_file}" ]]; then
      # echo "${file_path}"
      need_ignore='true'
      break
    fi
  done

  if [[ ${need_ignore} == 'true' ]]; then
    continue
  fi

  # echo "${file_path}"
 
  file_ext="${file_name##*.}"
  if [[ "${file_ext}" == "h" || "${file_ext}" == "cc" ]]; then
    ${CPPLINT_CMD} --linelength=${CPPLINT_LINE_LEN} --filter="${CPPLINT_FILTERS}" ${file_path}
    if [[ $? != 0 ]]; then
      cpplint_ret="false"
    fi
  fi
done < <(find "${CPP_CODE_DIR}" -type f)

if [[ ${cpplint_ret} == 'true' ]]; then
  echo_green "[cpplint] success."
else
  echo_red "[cpplint] failed!"
  exit 1
fi

exit 0
