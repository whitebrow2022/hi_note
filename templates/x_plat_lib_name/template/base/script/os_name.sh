#!/bin/bash
#
# os name

if [[ -z "${OS_NAME}" ]]; then
  readonly OS_WINDOWS="windows"
  readonly OS_MACOS="macos"
  readonly OS_LINUX="linux"

  echo "OSTYPE: $OSTYPE"
  
  if [[ "$OSTYPE" == "msys" || "$OSTYPE" == "cygwin" ]]; then
    readonly OS_NAME=${OS_WINDOWS}
  elif [[ "$OSTYPE" == "darwin" ]] || [[ "$OSTYPE" == "darwin24" ]]; then
    readonly OS_NAME=${OS_MACOS}
  elif [[ "$OSTYPE" == "linux-gnu" ]]; then
    readonly OS_NAME=${OS_LINUX}
  else
    readonly OS_NAME="other"
  fi
fi
