#!/bin/bash
#
# echo util

# Ref：https://stackoverflow.com/questions/5947742/how-to-change-the-output-color-of-echo-in-linux

function echo_red() {
  local ECHOC_RED='\033[0;31m'
  local ECHOC_NORMAL='\033[0m'
  local tag=""
  if [[ -n "${LOG_TAG}" ]]; then
    tag="${LOG_TAG}"
  fi
  echo -e "${ECHOC_RED}${tag}$@${ECHOC_NORMAL}"
}

function echo_green() {
  local ECHOC_GREEN='\033[0;32m'
  local ECHOC_NORMAL='\033[0m'
  local tag=""
  if [[ -n "${LOG_TAG}" ]]; then
    tag="${LOG_TAG}"
  fi
  echo -e "${ECHOC_GREEN}${tag}$@${ECHOC_NORMAL}"
}

function echo_info() {
  local ECHOC_NORMAL='\033[0m'
  local tag=""
  if [[ -n "${LOG_TAG}" ]]; then
    tag="${LOG_TAG}"
  fi
  echo -e "${ECHOC_NORMAL}${tag}$@${ECHOC_NORMAL}"
}
