#!/bin/bash
#
# int resource

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

BRANDING_IN_PATH="${BASH_DIR}/../x_plat_lib_name_app.branding.in"
VERSION_IN_PATH="${BASH_DIR}/../x_plat_lib_name_app.branding.in"
INFO_PLIST_OUT_PATH="${BASH_DIR}/x_plat_lib_name_app_info.plist"
MAIN_MENU_STORYBOARD=""

if [[ "$#" -ne 3 && "$#" -ne 4 ]]; then
  echo "Error: Expected 3 or 4 arguments."
  echo "Usage: $0 <input_branding_file> <input_version_file> <output_info_plist_file>"
  exit 1
else
  BRANDING_IN_PATH=$1
  VERSION_IN_PATH=$2
  INFO_PLIST_OUT_PATH=$3
  MAIN_MENU_STORYBOARD=$4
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

# write app info.plist
echo "<?xml version=\"1.0\" encoding=\"UTF-8\"?>" > "${INFO_PLIST_OUT_PATH}"
echo "<!DOCTYPE plist PUBLIC \"-//Apple//DTD PLIST 1.0//EN\" \"http://www.apple.com/DTDs/PropertyList-1.0.dtd\">" >> "${INFO_PLIST_OUT_PATH}"
echo "<plist version=\"1.0\">" >> "${INFO_PLIST_OUT_PATH}"
echo "<dict>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <key>CFBundleDevelopmentRegion</key>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <string>English</string>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <key>CFBundleExecutable</key>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <string>\${EXECUTABLE_NAME}</string>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <key>CFBundleIconFile</key>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <string>x_plat_lib_name_app_logo.icns</string>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <key>CFBundleIdentifier</key>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <string>\${PRODUCT_BUNDLE_IDENTIFIER}</string>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <key>CFBundleName</key>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <string>\${PRODUCT_NAME}</string>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <key>CFBundlePackageType</key>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <string>APPL</string>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <key>CFBundleName</key>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <string>XPlatLibNameProduct</string>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <key>CFBundleShortVersionString</key>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <string>${MAJOR}.${MINOR}</string>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <key>CFBundleSignature</key>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <string>????</string>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <key>CFBundleVersion</key>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <string>${MAJOR}.${MINOR}.${BUILD}</string>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <key>NSHumanReadableCopyright</key>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <string>${COPYRIGHT}</string>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <key>LSEnvironment</key>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <dict>" >> "${INFO_PLIST_OUT_PATH}"
echo "  	<key>MallocNanoZone</key>" >> "${INFO_PLIST_OUT_PATH}"
echo "  	<string>0</string>" >> "${INFO_PLIST_OUT_PATH}"
echo "  </dict>" >> "${INFO_PLIST_OUT_PATH}"
if [[ -f "${MAIN_MENU_STORYBOARD}" ]]; then
  echo "  <key>NSMainStoryboardFile</key>" >> "${INFO_PLIST_OUT_PATH}"
  echo "  <string>MainMenu</string>" >> "${INFO_PLIST_OUT_PATH}"
else
  echo "  <key>NSMainNibFile</key>" >> "${INFO_PLIST_OUT_PATH}"
  echo "  <string>MainMenu</string>" >> "${INFO_PLIST_OUT_PATH}"
fi
echo "  <key>NSPrincipalClass</key>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <string>NSApplication</string>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <key>NSSupportsAutomaticGraphicsSwitching</key>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <true/>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <key>NOTE</key>" >> "${INFO_PLIST_OUT_PATH}"
echo "  <string>Please, do NOT change this file -- It was generated by tools.</string>" >> "${INFO_PLIST_OUT_PATH}"
echo "</dict>" >> "${INFO_PLIST_OUT_PATH}"
echo "</plist>" >> "${INFO_PLIST_OUT_PATH}"
echo "" >> "${INFO_PLIST_OUT_PATH}"
