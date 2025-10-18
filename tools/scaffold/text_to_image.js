const path = require("path");
const { createCanvas } = require("canvas");
const fs = require("fs");
const os = require("node:os");

function textToImageInternal(imageText, imagePath, osName, fontSize, needX) {
  try {
    // Dimensions for the image
    let squareLength = 1024;
    const width = squareLength;
    const height = squareLength;
    const backgroundColor = "#764abc";
    const padding = squareLength / 10;
    const radius = padding;
    const textFontSize = fontSize;
    let textFontFamily = "Microsoft YaHei";
    if (os.platform() == "darwin") {
      textFontFamily = 'PingFang SC';
    } else if (os.platform() == "win32") {
      textFontFamily = "Microsoft YaHei";
    }
    
    // Instantiate the canvas object
    const canvas = createCanvas(width, height);
    const context = canvas.getContext("2d");
    
    // Fill the background rectangle
    if (osName == "mac") {
      context.fillStyle = backgroundColor;
      context.fill(context.roundRect(padding, padding, width - 2 * padding, height - 2 * padding, radius));
    }

    // draw text
    context.font = `${textFontSize}px "${textFontFamily}"`;
    context.fillStyle    = 'black';
    context.textAlign    = 'center';
    context.textBaseline = 'middle';
    let yOffset = 0;
    if (needX) {
      const xTextHeight = fontSize + padding;
      context.fillText('X', width / 2, height / 2 - xTextHeight / 2);
      yOffset = xTextHeight / 2;
    }
    context.fillText(imageText, width / 2, yOffset + height / 2);
    
    // Write the image to file
    const buffer = canvas.toBuffer("image/png");
    fs.writeFileSync(imagePath, buffer);
  } catch (error) {
    console.warn(error);
  }
}

function textToImage(imageText, imagePath, osName) {
  const fontSize = 200;
  const needX = true;
  textToImageInternal(imageText, imagePath, osName, fontSize, needX);
}

async function main() {
  try {
    const imageText = process.argv[3];
    const imagePath = process.argv[4];
    const osName = process.argv[5];

    const fontSize = 800;
    const needX = false;
    textToImageInternal(imageText, imagePath, osName, fontSize, needX);
  } catch (error) {
    console.warn(error);
  }
}

const funcName = process.argv[2];
if (funcName == "main") {
  main();
}

module.exports = {textToImage};
