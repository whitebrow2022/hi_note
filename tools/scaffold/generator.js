const path = require('path');
const fs = require('fs');
const humps = require('humps');
const languageEncoding = require("detect-file-encoding-and-language");
const {spawnSync, exec} = require('child_process');
const moment = require('moment');
const config = require('./config');

const whiteList = ['.gitkeep'];
const blackList = config.BLACK_LIST;
const blackDirList = config.BLACK_DIR_LIST;

function getTemplateUnderscoreLowercaseNameReg(templateName) {
  const newRawStr = '___' + templateName.toLowerCase() + '___';
  return new RegExp(`${newRawStr}`, 'g');
}
function getTemplateUnderscoreHumpNameReg(templateName) {
  const newRawStr = '___' + humps.pascalize(templateName.toLowerCase()) + '___';
  return new RegExp(`${newRawStr}`, 'g');
}
function getTemplateUnderscoreShrinkNameReg(templateName) {
  const newRawStr = '___' + templateName.toLowerCase().replace("_", "") + '___';
  return new RegExp(`${newRawStr}`, 'g');
}
function getTemplateDashHumpNameReg(templateName) {
  const newRawStr = '---' + humps.pascalize(templateName.toLowerCase()) + '---';
  return new RegExp(`${newRawStr}`, 'g');
}

function getTemplateUppercaseNameReg(templateName) {
  const newRawStr = templateName.toUpperCase();
  return new RegExp(`${newRawStr}`, 'g');
}
function getTemplateLowercaseNameReg(templateName) {
  const newRawStr = templateName.toLowerCase();
  return new RegExp(`${newRawStr}`, 'g');
}
function getTemplateShrinkNameReg(templateName) {
  const newRawStr = templateName.toLowerCase().replace("_", "");
  return new RegExp(`${newRawStr}`, 'g');
}
function getTemplateHumpNameReg(templateName) {
  const newRawStr = humps.pascalize(templateName.toLowerCase());
  return new RegExp(`${newRawStr}`, 'g');
}
function getTemplateLittleHumpNameReg(templateName) {
  const newRawStr = humps.camelize(templateName.toLowerCase());
  return new RegExp(`${newRawStr}`, 'g');
}
function getTemplateLittleDashHumpNameReg(templateName) {
  const newRawStr = templateName.toLowerCase().replace('_', '-');
  return new RegExp(`${newRawStr}`, 'g');
}
/**
 * Collect a list of files to be processed. 
 * @param {path} dir 
 * @param {Array} fileList 
 * @param {boolean} recursive 
 */
function collectFileList(dir, fileList, recursive = true) {
  fs.readdirSync(dir).forEach(fileName => {
    if (blackList.includes(fileName)) {
      return;
    }
    const fileNameWithoutExt = path.parse(fileName).name;
    if (fileNameWithoutExt.length === 0 && !whiteList.includes(fileName)) {
      return;
    }
    const filePath = path.resolve(dir, fileName);
    const stat = fs.statSync(filePath);
    if (stat.isFile()) {
      fileList.push(filePath);
    }
    if (recursive && stat.isDirectory()) {
      collectFileList(filePath, fileList, recursive);
    }
  });
}

function makeNewPath(templatePathParam, templateParamList) {
  templatePath = templatePathParam;
  
  templateParamList.forEach(({templateName, name}) => {
    if (templateName.trim().length === 0) {
      return;
    }
    if (name.trim().length === 0) {
      return;
    }

    const underscoreLowercaseNameReg = getTemplateUnderscoreLowercaseNameReg(templateName);
    const underscoreHumpNameReg = getTemplateUnderscoreHumpNameReg(templateName);
    const underscoreShrinkNameReg = getTemplateUnderscoreShrinkNameReg(templateName);
    const lowercaseNameReg = getTemplateLowercaseNameReg(templateName);
    const shrinkNameReg = getTemplateShrinkNameReg(templateName);
    const humpNameReg = getTemplateHumpNameReg(templateName);

    const humpName = humps.pascalize(name);
    const shrinkName = name.replace("_", "");

    templatePath = templatePath
      .replace(underscoreLowercaseNameReg, name)
      .replace(underscoreHumpNameReg, humpName)
      .replace(underscoreShrinkNameReg, shrinkName)
      .replace(lowercaseNameReg, name)
      .replace(shrinkNameReg, shrinkName)
      .replace(humpNameReg, humpName);
  });

  return templatePath;
}

async function getFileEncoding(f) {
  const encodingResult = await languageEncoding(f);
  if (encodingResult.encoding === 'UTF-8') {
    return 'utf8';
  }
  return '';
}

async function generate(srcFullPath, destFullPath, params, templateParamList) {
  try {
    const relativePath = path.relative(params.sharedlibDir, destFullPath);
    console.log(`Generate file: ${relativePath}`);

    const destDir = path.dirname(destFullPath);
    if (!fs.existsSync(destDir)) {
      fs.mkdirSync(destDir, {recursive: true});
    }

    const extName = path.extname(relativePath);
    
    if (extName === ".ico" || extName === ".png") {
      fs.copyFileSync(srcFullPath, destFullPath);
      return;
    }

    // console.log(`${srcFullPath} check encoding`);
    const encoding = await getFileEncoding(srcFullPath);
    // console.log(`${srcFullPath} use '${encoding}'`);
    if (encoding == 'utf8') {
      srcFileContent = fs.readFileSync(srcFullPath, 'utf-8').toString();
    } else {
      console.error(`${srcFullPath} use '${encoding}'`);
      return;
    }

    let srcContent = srcFileContent;

    templateParamList.forEach(({templateName, name}) => {
      if (templateName.trim().length === 0) {
        return;
      }
      if (name.trim().length === 0) {
        return;
      }

      const underscoreLowercaseNameReg = getTemplateUnderscoreLowercaseNameReg(templateName);
      const underscoreHumpNameReg = getTemplateUnderscoreHumpNameReg(templateName);
      const lowercaseNameReg = getTemplateLowercaseNameReg(templateName);
      const shrinkNameReg = getTemplateShrinkNameReg(templateName);
      const humpNameReg = getTemplateHumpNameReg(templateName);
      const dashHumpNameReg = getTemplateDashHumpNameReg(templateName);
      const uppercaseNameReg = getTemplateUppercaseNameReg(templateName);
      const littleHumpNameReg = getTemplateLittleHumpNameReg(templateName);
      const littleDashHumpNameReg = getTemplateLittleDashHumpNameReg(templateName);
  
      const humpName = humps.pascalize(name);
      const shrinkName = name.replace("_", "");
      const upperName = name.toUpperCase();
      const littleHumpName = humps.camelize(params.name);
      const littleDashHumpName = name.replace("_", "-");
  
      srcContent = srcContent
        .replace(config.PERCENT_USERNAME_REG, params.userName)
        .replace(config.PERCENT_DATE_REG, params.date)
        .replace(config.PERCENT_YEAR_REG, params.year)
        .replace(underscoreLowercaseNameReg, name)
        .replace(underscoreHumpNameReg, humpName)
        .replace(dashHumpNameReg, humpName)
        .replace(lowercaseNameReg, name)
        .replace(uppercaseNameReg, upperName)
        .replace(shrinkNameReg, shrinkName)
        .replace(humpNameReg, humpName)
        .replace(littleHumpNameReg, littleHumpName)
        .replace(littleDashHumpNameReg, littleDashHumpName);
    });

    const fileContent = srcContent;

    if (encoding == 'utf8') {
      fs.writeFileSync(destFullPath, fileContent);
    } else if (encoding == 'utf16le') {
      const buffer = Buffer.from(fileContent, 'utf16le')
      fs.writeFileSync(destFullPath, buffer);
    }
    if (extName == '.sh') {
      exec(`chmod +x ${destFullPath}`, (error, stdout, stderr) => {
        if (error) {
          console.log(`error: ${error.message}`);
          return;
        }
        if (stderr) {
          console.log(`stderr: ${stderr}`);
          return;
        }
        //console.log(`stdout: ${stdout}`);
      });
    }
  } catch (error) {
    console.warn(`Generate file failed: ${error}`);
  }
}

function run(params) {
  try {
    params.upperName = params.name.toUpperCase();
    params.shrinkName = params.name.replace("_", "");
    params.humpName = humps.pascalize(params.name);
    params.littleHumpName = humps.camelize(params.name);
    params.littleDashHumpName = params.name.replace("_", "-");

    try {
      const gitPipeline = spawnSync('git', ['config', '--get', 'user.name']);
      params.userName = gitPipeline.stdout.toString().trim();
      if (typeof params.userName !== 'string' || params.userName.length === 0) {
        params.userName = 'Anonymous';
      } 
    } catch (error) {
      params.userName = 'Anonymous';
    }

    params.date = moment(new Date()).format('yyyy/MM/DD');
    params.year = params.date.substr(0, 4);

    const templateParamList = [];
    if (params.templateBaseLibName.trim().length !== 0 && params.baseLibName.trim().length !== 0) {
      // base lib
      const baseCommonParam = { templateName: params.templateBaseLibName, name: params.baseLibName };
      templateParamList.push(baseCommonParam);
    }
    if (params.templateHookLibName.trim().length !== 0 && params.hookLibName.trim().length !== 0) {
      // hook lib
      const hookCommonParam = { templateName: params.templateHookLibName, name: params.hookLibName };
      templateParamList.push(hookCommonParam);
    }
    if (params.templateProtoLibName.trim().length !== 0 && params.protoLibName.trim().length !== 0) {
      // proto lib
      const protoCommonParam = { templateName: params.templateProtoLibName, name: params.protoLibName };
      templateParamList.push(protoCommonParam);
    }
    if (params.templateWinUikitLibName.trim().length !== 0 && params.winUikitLibName.trim().length !== 0) {
      // win uikit lib
      const winUikitParam = { templateName: params.templateWinUikitLibName, name: params.winUikitLibName };
      templateParamList.push(winUikitParam);
    }
    if (params.templateQtCommonLibName.trim().length !== 0 && params.qtCommonLibName.trim().length !== 0) {
      // qt common lib
      const qtCommonParam = { templateName: params.templateQtCommonLibName, name: params.qtCommonLibName };
      templateParamList.push(qtCommonParam);
    }
    if (params.templateUiLibName.trim().length !== 0 && params.uiLibName.trim().length !== 0) {
      const uiParam = { templateName: params.templateUiLibName, name: params.uiLibName };
      templateParamList.push(uiParam);
    }
    if (params.templateAppLibName.trim().length !== 0 && params.appLibName.trim().length !== 0) {
      const uiParam = { templateName: params.templateAppLibName, name: params.appLibName };
      templateParamList.push(uiParam);
    }
    // normal
    const commonParam = { templateName: params.templateName, name: params.name };
    templateParamList.push(commonParam);

    console.info(templateParamList);

    const ignoreDirList = params.templateIgnoreLibs;
    const listOfFilePath = [];
    collectFileList(params.templateDir, listOfFilePath);
    listOfFilePath.forEach(srcFilePath => {
      let needIgnore = false;
      for (const ignoreElem of ignoreDirList) {
        if (srcFilePath.includes(ignoreElem)) {
          needIgnore = true;
          break;
        }
      }
      if (needIgnore) {
        return;
      }

      needIgnore = false;
      for (const ignoreElem of blackDirList) {
        if (srcFilePath.includes(ignoreElem)) {
          needIgnore = true;
          break;
        }
      }
      if (needIgnore) {
        return;
      }

      const relativePath = path.relative(params.templateDir, srcFilePath);
      const destRelativePath = makeNewPath(relativePath, templateParamList);
      const destFilePath = path.resolve(path.join(params.sharedlibDir, params.dirName, destRelativePath));
      generate(srcFilePath, destFilePath, params, templateParamList);
    });
  } catch (error) {
    console.warn('Generate cross-platform project failed:', error)
  }
}

module.exports = {run};
