const path = require("path");
const png2icons = require("png2icons");
const png2ico = require("png-to-ico");
const fs = require("fs");

function convertPngToIcns(pngPath, iconsPath) {
  try {
    directoryPath = path.dirname(iconsPath);
    if (!fs.existsSync(directoryPath)) {
      fs.mkdirSync(directoryPath, { recursive: true });
    }
    const pngData = fs.readFileSync(pngPath);
    const icnsData = png2icons.createICNS(pngData, png2icons.BILINEAR, 0);
    if (icnsData) {
      fs.writeFileSync(iconsPath, icnsData);
    }
  } catch (error) {
    console.warn(error);
  }
}

function convertPngToIcon(pngPath, iconsPath) {
  try {
    // const pngData = fs.readFileSync(pngPath);
    // const iconData = png2icons.createICO(pngData, png2icons.BEZIER, 20, false);
    // if (iconData) {
    //   fs.writeFileSync(iconsPath, iconData);
    // }
    directoryPath = path.dirname(iconsPath);
    if (!fs.existsSync(directoryPath)) {
      fs.mkdirSync(directoryPath, { recursive: true });
    }
    png2ico(pngPath).then(buf => {
      fs.writeFileSync(iconsPath, buf);
    });
  } catch (error) {
    console.warn(error);
  }
}

async function main() {
  try {
    const pngPath = process.argv[3];
    const iconsPath = process.argv[4];
    const osName = process.argv[5];
    
    if (osName == "mac") {
      convertPngToIcns(pngPath, iconsPath);
    } else if (osName == "win") {
      convertPngToIcon(pngPath, iconsPath);
    }
  } catch (error) {
    console.warn(error);
  }
}

const funcName = process.argv[2];
if (funcName == "main") {
  main();
}

module.exports = {convertPngToIcns, convertPngToIcon};
