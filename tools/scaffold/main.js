const fs = require('fs');
const path = require('path');
const inquirer = require('inquirer');
const generator = require('./generator');
// const pngToIcons = require('./png_to_icns');
// const textToImage = require('./text_to_image');
const humps = require('humps');
const {execSync} = require('child_process');

function validateReg(text, reg, prompt) {
  const regExp = new RegExp(reg);
  if (regExp.test(text)) {
    return true;
  }
  return `${prompt}(${reg})`;
}

function makePrompt(defaultSharedlibDir) {
  const INPUT_SHAREDLIB_NAME_TIP = 'Please input valid cross-platform project name';
  const INPUT_SHAREDLIB_DIR_TIP = 'Please input valid cross-platform project directory';
  const INPUT_SHAREDLIB_TEMPLATE_BASE_NAME_TIP = 'Please input valid cross-platform project base lib name';
  const prompts = [{
    type: 'input',
    message: 'Please input cross-platform project name: ',
    name: 'name',
    validate: val => validateReg(val, '^[a-z][_a-z]*[a-z]+$', INPUT_SHAREDLIB_NAME_TIP),
  }];
  prompts.push({
    type: 'input',
    message: `Please input cross-platform project dir: (${defaultSharedlibDir})`,
    name: 'sharedlibDir',
    validate: inputDir => {
      if (inputDir.trim() === '' || fs.statSync(inputDir).isDirectory()) {
        return true;
      }
      return INPUT_SHAREDLIB_DIR_TIP;
    },
  });
  return prompts;
}

async function checkMoreAnswers(params) {
  const defaultBaseLibName = params.name + "_base";
  const defaultQtCommonLibName = params.name + "_qt_common";
  const INPUT_SHAREDLIB_TEMPLATE_BASE_NAME_TIP = 'Please input valid cross-platform project base lib name';
  const INPUT_SHAREDLIB_TEMPLATE_QT_COMMON_NAME_TIP = 'Please input valid cross-platform project qt common lib name';
  const prompts = [];
  let needProcessBaseLib = false;
  if (params.templateBaseLibName.trim() !== "") {
    needProcessBaseLib = true;
  }
  if (needProcessBaseLib) {
    prompts.push({
      type: 'input',
      message: `Please input cross-platform project base lib name: (${defaultBaseLibName})`,
      name: 'baseLibName',
      validate: baseLibName => {
        if (baseLibName.trim() === '') {
          return true;
        }
        return validateReg(baseLibName, '^[a-z][_a-z]*[a-z]+$', INPUT_SHAREDLIB_TEMPLATE_BASE_NAME_TIP)
      },
    });
  }
  let needProcessQtCommonLib = false;
  if (params.templateQtCommonLibName.trim() !== "") {
    needProcessQtCommonLib = true;
  }
  if (needProcessQtCommonLib) {
    prompts.push({
      type: 'input',
      message: `Please input cross-platform project qt common lib name: (${defaultQtCommonLibName})`,
      name: 'qtCommonLibName',
      validate: qtCommonLibName => {
        if (qtCommonLibName.trim() === '') {
          return true;
        }
        return validateReg(qtCommonLibName, '^[a-z][_a-z]*[a-z]+$', INPUT_SHAREDLIB_TEMPLATE_QT_COMMON_NAME_TIP)
      },
    });
  }
  // hook
  const defaultHookLibName = params.name + "_hook";
  const INPUT_SHAREDLIB_TEMPLATE_HOOK_NAME_TIP = 'Please input valid cross-platform project hook lib name';
  let needProcessHookLib = false;
  if (params.templateHookLibName.trim() !== "") {
    needProcessHookLib = true;
  }
  if (needProcessHookLib) {
    prompts.push({
      type: 'input',
      message: `Please input cross-platform project hook lib name: (${defaultHookLibName})`,
      name: 'hookLibName',
      validate: hookLibName => {
        if (hookLibName.trim() === '') {
          return true;
        }
        return validateReg(hookLibName, '^[a-z][_a-z]*[a-z]+$', INPUT_SHAREDLIB_TEMPLATE_HOOK_NAME_TIP)
      },
    });
  }
  // proto
  const defaultProtoLibName = params.name + "_proto";
  const INPUT_SHAREDLIB_TEMPLATE_PROTO_NAME_TIP = 'Please input valid cross-platform project proto lib name';
  let needProcessProtoLib = false;
  if (params.templateProtoLibName.trim() !== "") {
    needProcessProtoLib = true;
  }
  if (needProcessProtoLib) {
    prompts.push({
      type: 'input',
      message: `Please input cross-platform project proto lib name: (${defaultProtoLibName})`,
      name: 'protoLibName',
      validate: protoLibName => {
        if (protoLibName.trim() === '') {
          return true;
        }
        return validateReg(protoLibName, '^[a-z][_a-z]*[a-z]+$', INPUT_SHAREDLIB_TEMPLATE_PROTO_NAME_TIP)
      },
    });
  }
  // win uikit
  const defaultWinUikitLibName = params.name + "_win_uikit";
  const INPUT_SHAREDLIB_TEMPLATE_WIN_UIKIT_NAME_TIP = 'Please input valid cross-platform project win uikit lib name';
  let needProcessWinUiLib = false;
  if (params.templateWinUikitLibName.trim() !== "") {
    needProcessWinUiLib = true;
  }
  if (needProcessWinUiLib) {
    prompts.push({
      type: 'input',
      message: `Please input cross-platform project win uikit lib name: (${defaultWinUikitLibName})`,
      name: 'winUikitLibName',
      validate: winUikitLibName => {
        if (winUikitLibName.trim() === '') {
          return true;
        }
        return validateReg(winUikitLibName, '^[a-z][_a-z]*[a-z]+$', INPUT_SHAREDLIB_TEMPLATE_WIN_UIKIT_NAME_TIP)
      },
    });
  }

  const moreAnswers = await inquirer.prompt(prompts);

  return moreAnswers;
}

async function main() {
  try {
    if (process.argv.length < 5) {
      throw new Error('Generate argument not right');
    }
    const templateDir = process.argv[2];
    if (!fs.existsSync(templateDir)) {
      throw new Error('Template directory not right');
    }

    const defaultSharedlibDir = process.argv[3];
    
    const jsonConfigPath = process.argv[4];
    if (!fs.existsSync(jsonConfigPath)) {
      throw new Error('Template json config not exist');
    }

    let needWinIcon = false;
    let needMacIcon = false;
    let templateName = "";
    let templateBaseLibName = "";
    let templateHookLibName = "";
    let templateProtoLibName = "";
    let templateWinUikitLibName = "";
    let templateQtCommonLibName = "";
    let templateUiLibName = "";
    let templateAppLibName = "";
    let templateIgnoreLibs = [];
    try {
      const data = fs.readFileSync(jsonConfigPath, 'utf8');
      console.log(data);
      const jsonData = JSON.parse(data);
      needWinIcon = jsonData.needWinIco;
      needMacIcon = jsonData.needMacIcns;
      templateName = jsonData.templateName;
      templateBaseLibName = jsonData.templateBaseLibName !== undefined ? jsonData.templateBaseLibName : "";
      templateHookLibName = jsonData.templateHookLibName !== undefined ? jsonData.templateHookLibName : "";
      templateProtoLibName = jsonData.templateProtoLibName !== undefined ? jsonData.templateProtoLibName : "";
      templateWinUikitLibName = jsonData.templateWinUikitLibName !== undefined ? jsonData.templateWinUikitLibName : "";
      templateQtCommonLibName = jsonData.templateQtCommonLibName !== undefined ? jsonData.templateQtCommonLibName : "";
      templateUiLibName = jsonData.templateUiLibName !== undefined ? jsonData.templateUiLibName : "";
      templateAppLibName = jsonData.templateAppLibName !== undefined ? jsonData.templateAppLibName : "";
      templateIgnoreLibs = jsonData.templateIgnoreLibs !== undefined ? jsonData.templateIgnoreLibs : [];
    } catch (err) {
      throw new Error('Generate json config not right');
    }

    let answers = await inquirer.prompt(makePrompt(defaultSharedlibDir));
    if (answers.sharedlibDir.trim() === '') {
      answers.sharedlibDir = defaultSharedlibDir;
    }

    // must config these field
    answers.templateName = templateName;
    answers.templateBaseLibName = templateBaseLibName;
    answers.templateWinUikitLibName = templateWinUikitLibName;
    answers.templateHookLibName = templateHookLibName;
    answers.templateProtoLibName = templateProtoLibName;
    answers.templateQtCommonLibName = templateQtCommonLibName;
    answers.templateUiLibName = templateUiLibName;
    answers.templateAppLibName = templateAppLibName;
    answers.templateIgnoreLibs = templateIgnoreLibs;

    const moreAnswers = await checkMoreAnswers(answers);
    answers.dirName = answers.name;
    answers.templateDir = templateDir;
    answers.baseLibName = moreAnswers.baseLibName;
    answers.hookLibName = moreAnswers.hookLibName;
    answers.protoLibName = moreAnswers.protoLibName;
    answers.winUikitLibName = moreAnswers.winUikitLibName;
    answers.qtCommonLibName = moreAnswers.qtCommonLibName;
    answers.uiLibName = answers.name + "_ui";
    answers.appLibName = answers.name + "_app";

    const newSharedlibDir = answers.sharedlibDir;

    generator.run(answers);

    // remove x
    let imageText = humps.pascalize(answers.name);
    if (imageText.substr(0, 1) == 'X') {
      imageText = imageText.substr(1, 4);
    } else {
      imageText = imageText.substr(0, 4);
    }

    const newLibFullPath = path.join(newSharedlibDir, answers.name).toString();

    if (needMacIcon) {
      const icnsPngPath = path.resolve(__dirname, 'x_plat_mac.png');
      const icnsPath = path.join(newLibFullPath, "res", "mac", `${answers.name}.icns`);
      // textToImage.textToImage(imageText, icnsPngPath, "mac");
      // pngToIcons.convertPngToIcns(icnsPngPath, icnsPath, "mac");
    }

    if (needWinIcon) {
      const iconPngPath = path.resolve(__dirname, 'x_plat_win.png');
      const iconPath = path.join(newLibFullPath, "res", "win", `${answers.name}.ico`);
      // textToImage.textToImage(imageText, iconPngPath, "win");
      // pngToIcons.convertPngToIcon(iconPngPath, iconPath, "win");
    }

    const templateScaffoldInfoFilePath = path.join(templateDir, "scaffold_ret.txt");
    try {
      fs.writeFileSync(templateScaffoldInfoFilePath, `projectDir=${newLibFullPath}\n`);
    } catch (err) {
      console.error('Error writing synchronously to the file:', err);
    }
  } catch (error) {
    console.warn(error);
  }
}

main();
