const path = require('path');

const UPPERCASE_NAME_REG = /(X_PLAT_LIB_NAME)/g;
const LOWERCASE_NAME_REG = /(x_plat_lib_name)/g;
const SHRINK_NAME_REG = /(xplatlibname)/g;
const HUMP_NAME_REG = /(XPlatLibName)/g;
const LITTLE_HUMP_NAME_REG = /(xPlatLibName)/g;

const UNDERSCORE_LOWERCASE_NAME_REG = /(___x_plat_lib_name___)/g;
const UNDERSCORE_HUMP_NAME_REG = /(___XPlatLibName___)/g;
const UNDERSCORE_SHRINK_NAME_REG = /(___xplatlibname___)/g;
const DASH_HUMP_NAME_REG = /(---XPlatLibName---)/g;
const LITTLE_DASH_HUMP_NAME_REG = /(x-plat-lib-name)/g;

const PERCENT_USERNAME_REG = /(%username%)/g;
const PERCENT_DATE_REG = /(%date%)/g;
const PERCENT_YEAR_REG = /(%year%)/g;

const DEFAULT_LOWERCASE_NAME = 'x_plat_lib_name';

const BLACK_DIR_LIST = [
  'base/example',
  'base\\example',
];

const BLACK_LIST = [
  'build', 
  'Build', 
  '.sln', 
  '.idea', 
  '.gradle', 
  '.DS_Store', 
  'captures', 
  '.externalNativeBuild', 
  '.cxx', 
  'local.properties', 
  '.xcworkspace', 
  'x_plat_lib_name.xcodeproj', 
  'generate_vs2015_app_project.bat', 
  'generate_vs2015_mfc_project.bat', 
  'generate_vs2015_project.bat', 
  'generate_vs2017_app_project.bat', 
  'generate_vs2017_mfc_project.bat', 
  'generate_vs2017_project.bat', 
  'generate_vs2019_app_project.bat', 
  'generate_vs2019_mfc_project.bat', 
  'generate_vs2019_project.bat',
  'x_plat_lib_name.ico',
  'x_plat_lib_name.icns',
  'scaffold_ret.txt',
];

module.exports = {
  PERCENT_USERNAME_REG,
  PERCENT_DATE_REG,
  PERCENT_YEAR_REG,
  BLACK_DIR_LIST,
  BLACK_LIST,
  DEFAULT_LOWERCASE_NAME,
};
