#!/bin/bash
# 
# cpplint: Some constant definitions used can be modified later.

readonly CPPLINT_FILTERS='-build/c++11,-build/include,-build/header_guard,-whitespace/comments,-whitespace/indent,-legal/copyright,-runtime/int'
declare -ir CPPLINT_LINE_LEN=120

# python2
if [[ "${OSTYPE}" == "msys" ]]; then
  readonly PYTHON2_PATH=/c/Python/Python27/python.exe
  if [[ ! -f ${PYTHON2_PATH} ]]; then
    echo_red "${PYTHON2_PATH} not exist."
  fi
else
  readonly PYTHON2_PATH=python
fi

# 需要忽略的目录
declare -ra IGNORE_LINT_DIR_LIST=(
  .git
  node_modules
  microsoft_cpp
  build
  package
  out
  im
  todo
  tools
  third_party
  third
  baseqt
  oss_anatomy
)

# 忽略这些目录下的.h
declare -ra IGNORE_LINT_DIR_HEADER_FILE_LIST=(
  mac
  ios
)

# 需要忽略的文件
declare -ra IGNORE_LINT_FILE_LIST=(
  resource.h
  stdafx.h
  .gitignore
  .gitattributes
)
