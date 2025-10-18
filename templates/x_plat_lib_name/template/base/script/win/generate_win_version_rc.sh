#!/bin/bash
#
# int resource

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

BRANDING_IN_PATH="${BASH_DIR}/../x_plat_lib_name_base.branding.in"
VERSION_IN_PATH="${BASH_DIR}/../x_plat_lib_name_base.branding.in"
VERSION_OUT_PATH="${BASH_DIR}/x_plat_lib_name_base_version.rc"

if [[ "$#" -ne 3 ]]; then
  echo "Error: Expected 3 arguments."
  echo "Usage: $0 <input_branding_file> <input_version_file> <output_rc_file>"
  exit 1
else
  BRANDING_IN_PATH=$1
  VERSION_IN_PATH=$2
  VERSION_OUT_PATH=$3
fi

COMPANY_FULLNAME=""
COMPANY_SHORTNAME=""
PRODUCT_FULLNAME=""
PRODUCT_SHORTNAME=""
COPYRIGHT=""
MAJOR="0"
MINOR="0"
BUILD="0"
PATCH=""
FILE_PATCH="999"
INTERNAL_NAME=""
ORIGINAL_FILENAME=""
FILE_DESCRIPTION=""

if [[ -f "${VERSION_IN_PATH}" ]]; then
  while IFS='=' read -r key value; do
    # echo ${key}
    # echo ${value}
    if [[ "MAJOR" == "${key}" ]]; then
      MAJOR=$(echo -n "${value}" | tr -d '\r\n')
    elif [[ "MINOR" == "${key}" ]]; then
      MINOR=$(echo -n "${value}" | tr -d '\r\n')
    elif [[ "BUILD" == "${key}" ]]; then
      BUILD=$(echo -n "${value}" | tr -d '\r\n')
    elif [[ "PATCH" == "${key}" ]]; then
      PATCH=$(echo -n "${value}" | tr -d '\r\n')
    fi
  done < "${VERSION_IN_PATH}"
fi
if [[ -z "${PATCH}" ]]; then
  readonly CURRENT_DATETIME=$(date '+%Y%m%d%H%M%S')
  # readonly CURRENT_DATETIME=$(date +%s)
  PATCH=${CURRENT_DATETIME}
else
  FILE_PATCH=${PATCH}
fi

if [[ -f "${BRANDING_IN_PATH}" ]]; then
  while IFS='=' read -r key value; do
    if [[ "COMPANY_FULLNAME" == "${key}" ]]; then
      # COMPANY_FULLNAME="${value}"
      # 去掉换行符
      COMPANY_FULLNAME=$(echo -n "${value}" | tr -d '\r\n')
    elif [[ "COMPANY_SHORTNAME" == "${key}" ]]; then
      COMPANY_SHORTNAME=$(echo -n "${value}" | tr -d '\r\n')
    elif [[ "PRODUCT_FULLNAME" == "${key}" ]]; then
      PRODUCT_FULLNAME=$(echo -n "${value}" | tr -d '\r\n')
    elif [[ "PRODUCT_SHORTNAME" == "${key}" ]]; then
      PRODUCT_SHORTNAME=$(echo -n "${value}" | tr -d '\r\n')
    elif [[ "COPYRIGHT" == "${key}" ]]; then
      COPYRIGHT=$(echo -n "${value}" | tr -d '\r\n')
    elif [[ "INTERNAL_NAME" == "${key}" ]]; then
      INTERNAL_NAME=$(echo -n "${value}" | tr -d '\r\n')
    elif [[ "FILE_DESCRIPTION" == "${key}" ]]; then
      FILE_DESCRIPTION=$(echo -n "${value}" | tr -d '\r\n')
    fi
  done < "${BRANDING_IN_PATH}"
fi

# write version.rc
echo "//" > "${VERSION_OUT_PATH}"
echo "#include <verrsrc.h>" >> "${VERSION_OUT_PATH}"
echo "" >> "${VERSION_OUT_PATH}"
echo "/////////////////////////////////////////////////////////////////////////////" >> "${VERSION_OUT_PATH}"
echo "//" >> "${VERSION_OUT_PATH}"
echo "// Version" >> "${VERSION_OUT_PATH}"
echo "//" >> "${VERSION_OUT_PATH}"
echo "" >> "${VERSION_OUT_PATH}"
echo "VS_VERSION_INFO VERSIONINFO" >> "${VERSION_OUT_PATH}"
echo " FILEVERSION ${MAJOR},${MINOR},${BUILD},${FILE_PATCH}" >> "${VERSION_OUT_PATH}"
echo " PRODUCTVERSION ${MAJOR},${MINOR},${BUILD},${PATCH}" >> "${VERSION_OUT_PATH}"
echo " FILEFLAGSMASK 0x17L" >> "${VERSION_OUT_PATH}"
echo "#ifdef _DEBUG" >> "${VERSION_OUT_PATH}"
echo " FILEFLAGS 0x1L" >> "${VERSION_OUT_PATH}"
echo "#else" >> "${VERSION_OUT_PATH}"
echo " FILEFLAGS 0x0L" >> "${VERSION_OUT_PATH}"
echo "#endif" >> "${VERSION_OUT_PATH}"
echo " FILEOS 0x4L" >> "${VERSION_OUT_PATH}"
echo " FILETYPE 0x1L" >> "${VERSION_OUT_PATH}"
echo " FILESUBTYPE 0x0L" >> "${VERSION_OUT_PATH}"
echo "BEGIN" >> "${VERSION_OUT_PATH}"
echo "    BLOCK \"StringFileInfo\"" >> "${VERSION_OUT_PATH}"
echo "    BEGIN" >> "${VERSION_OUT_PATH}"
echo "        BLOCK \"040904b0\"" >> "${VERSION_OUT_PATH}"
echo "        BEGIN" >> "${VERSION_OUT_PATH}"
echo "            VALUE \"CompanyName\", \"${COMPANY_FULLNAME}\"" >> "${VERSION_OUT_PATH}"
echo "            VALUE \"FileDescription\", \"${FILE_DESCRIPTION}\"" >> "${VERSION_OUT_PATH}"
echo "            VALUE \"FileVersion\", \"${MAJOR}.${MINOR}.${BUILD}.${FILE_PATCH}\"" >> "${VERSION_OUT_PATH}"
echo "            VALUE \"InternalName\", \"${INTERNAL_NAME}\"" >> "${VERSION_OUT_PATH}"
echo "            VALUE \"OriginalFilename\", \"${ORIGINAL_FILENAME}\"" >> "${VERSION_OUT_PATH}"
echo "            VALUE \"ProductName\", \"${PRODUCT_FULLNAME}\"" >> "${VERSION_OUT_PATH}"
echo "            VALUE \"ProductVersion\", \"${MAJOR}.${MINOR}.${BUILD}.${PATCH}\"" >> "${VERSION_OUT_PATH}"
echo "            VALUE \"CompanyShortName\", \"${COMPANY_SHORTNAME}\"" >> "${VERSION_OUT_PATH}"
echo "            VALUE \"ProductShortName\", \"${PRODUCT_SHORTNAME}\"" >> "${VERSION_OUT_PATH}"
echo "            VALUE \"LegalCopyright\", \"${COPYRIGHT}\"" >> "${VERSION_OUT_PATH}"
echo "        END" >> "${VERSION_OUT_PATH}"
echo "    END" >> "${VERSION_OUT_PATH}"
echo "    BLOCK \"VarFileInfo\"" >> "${VERSION_OUT_PATH}"
echo "    BEGIN" >> "${VERSION_OUT_PATH}"
echo "        VALUE \"Translation\", 0x409, 1200" >> "${VERSION_OUT_PATH}"
echo "    END" >> "${VERSION_OUT_PATH}"
echo "END" >> "${VERSION_OUT_PATH}"
echo "" >> "${VERSION_OUT_PATH}"
