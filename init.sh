#!/bin/bash
#
# Init dev env.

readonly INIT_BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

echo "[init] begin..."

readonly REPO_DIR="${INIT_BASH_DIR}"

# install pre-commit
echo "[init] install pre-commit"
cp -f ${REPO_DIR}/git/hooks/pre-commit ${REPO_DIR}/.git/hooks/

echo "[init] end!"
