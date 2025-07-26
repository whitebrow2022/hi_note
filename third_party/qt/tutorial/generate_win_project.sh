#!/bin/bash
#
# Generate win project to build %XPlatLibName%

# code style, refer to: https://google.github.io/styleguide/shellguide.html

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

echo "begin"

readonly GENERATE_BATCH_SCRIPT="${BASH_DIR}/generate_vs2022_project.bat"
"${GENERATE_BATCH_SCRIPT}"

echo "end"
