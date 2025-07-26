@cls
@title Generate 'Visual Studio 17 2022' solution to build 7z
@echo off

rem code style, refer to: https://google.github.io/styleguide/shellguide.html

rem The %~dp0 (that is a zero) variable when referenced within a Windows batch file will expand to the drive letter and path of that batch file.
set BAT_DIR=%~dp0%

rem The variables %0-%9 refer to the command line parameters of the batch file.
rem %1-%9 refer to command line arguments after the batch file name. %0 refers to the batch file itself.

set BATCH_FILE=%0

echo Generate 7z

set vs_qt_dir=%bat_dir%\build\win_x64
echo build dir is %vs_qt_dir%
echo generate platform project ...
cmake -S %bat_dir% -B %vs_qt_dir% -G "Visual Studio 17 2022" -A x64 -T v143 -DCMAKE_CONFIGURATION_TYPES="Debug;Release" -DUSE_MT_LIBS:BOOL=ON
set cmake_generate_err=%ERRORLEVEL%
if %cmake_generate_err% NEQ 0 (
  echo generate platform project faild
  exit /b %cmake_generate_err%
)
echo generate platform project success
