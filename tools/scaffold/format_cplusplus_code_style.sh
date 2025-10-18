#!/bin/bash
#
# format cplusplus code

readonly DEFAULT_DEST_DIR=$1

if [[ ! -d ${DEFAULT_DEST_DIR} ]]; then
  echo "Format failed. Dest cpp directory not exist"
  exit 0
fi

if [ "$(uname)" == "Darwin" ]; then
  # brew install clang-format
  CLANG_FORMAT_PATH="/opt/homebrew/bin/clang-format"
elif [ "$(expr substr $(uname -s) 1 10)" == "MINGW32_NT" ]; then
  CLANG_FORMAT_PATH="/c/Program Files/LLVM/bin/clang-format.exe"
  if [[ ! -f "${CLANG_FORMAT_PATH}" ]]; then
    CLANG_FORMAT_PATH="/d/tools/LLVM/bin/clang-format.exe"
  fi
elif [ "$(expr substr $(uname -s) 1 10)" == "MINGW64_NT" ]; then
  CLANG_FORMAT_PATH="/c/Program Files/Microsoft Visual Studio/2022/Community/VC/Tools/Llvm/bin/clang-format.exe"
  if [[ ! -f "${CLANG_FORMAT_PATH}" ]]; then
    CLANG_FORMAT_PATH="/d/tools/LLVM/bin/clang-format.exe"
  fi
else
  # 
  exit 0
fi

if ! command -v "${CLANG_FORMAT_PATH}" &> /dev/null
then
  echo "Format failed. clang-format not found!"
  exit 0
fi

find "${DEFAULT_DEST_DIR}" -type f \( -name "*.h" -o -name "*.cc" \) -exec "${CLANG_FORMAT_PATH}" -style=file -i {} \;
