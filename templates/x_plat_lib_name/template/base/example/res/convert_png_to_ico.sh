#!/bin/bash
#

# README
#   icon viewer: https://jumpshare.com/viewer/ico
#   icon covert: ImageMagick
#   Resource Hacker: https://www.angusj.com/resourcehacker/

readonly BASH_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

readonly CONVERT_TOOL_PATH="/C/Program Files/ImageMagick-6.9.13-Q8/convert.exe"

readonly IMAGE_DIR="${BASH_DIR}/icon"
readonly IMAGE_16_PATH="${IMAGE_DIR}/app_ico_16x16_download.png"
readonly IMAGE_24_PATH="${IMAGE_DIR}/app_ico_24x24_upload.png"
readonly IMAGE_32_PATH="${IMAGE_DIR}/app_ico_32x32_arrow-left.png"
readonly IMAGE_48_PATH="${IMAGE_DIR}/app_ico_48x48_lite.png"
readonly IMAGE_64_PATH="${IMAGE_DIR}/app_ico_64x64_arrow-right.png"
readonly IMAGE_72_PATH="${IMAGE_DIR}/app_ico_72x72_gpxviewer.png"
readonly IMAGE_96_PATH="${IMAGE_DIR}/app_ico_96x96_firefox.png"
readonly IMAGE_128_PATH="${IMAGE_DIR}/app_ico_128x128_wifi.png"
readonly IMAGE_192_PATH="${IMAGE_DIR}/app_ico_192x192_berty.png"
readonly IMAGE_256_PATH="${IMAGE_DIR}/app_ico_256x256_app-store.png"
readonly IMAGE_512_PATH="${IMAGE_DIR}/app_ico_512x512_microsoft.png"

readonly IMAGE_ICON_PATH="${IMAGE_DIR}/app_icon_ex.ico"

"${CONVERT_TOOL_PATH}" "${IMAGE_16_PATH}" "${IMAGE_24_PATH}" "${IMAGE_32_PATH}" "${IMAGE_48_PATH}" "${IMAGE_64_PATH}" "${IMAGE_96_PATH}" "${IMAGE_128_PATH}" "${IMAGE_192_PATH}" "${IMAGE_256_PATH}" "${IMAGE_ICON_PATH}"
