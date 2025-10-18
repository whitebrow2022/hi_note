@cls
@title Generate 'Visual Studio 17 2022' solution to build %XPlatLibName%
@echo off

setlocal enabledelayedexpansion

rem code style, refer to: https://google.github.io/styleguide/shellguide.html

rem The %~dp0 (that is a zero) variable when referenced within a Windows batch file will expand to the drive letter and path of that batch file.
set BAT_DIR=%~dp0%
if "%BAT_DIR:~-1%"=="\" set "BAT_DIR=%BAT_DIR:~0,-1%"

rem The variables %0-%9 refer to the command line parameters of the batch file.
rem %1-%9 refer to command line arguments after the batch file name. %0 refers to the batch file itself.

set BATCH_FILE=%0

set THIRD_PARTY_DIR=%BAT_DIR%\..\..\..\third_party
set PROJECT_ROOT_DIR=%BAT_DIR%


echo Generate x_plat_lib_name product

rem openssl
set QT_OPENSSL_MT_DIR=%THIRD_PARTY_DIR%\openssl\prebuilt\mt
set QT_OPENSSL_MD_DIR=%THIRD_PARTY_DIR%\openssl\prebuilt\md

set CMAKE_SRC_DIR=%PROJECT_ROOT_DIR%
set CMAKE_BUILD_DIR=%PROJECT_ROOT_DIR%\build

rem find qt env
if exist "%QT_DIR%\bin\moc.exe" (
  echo QT_DIR: %QT_DIR%
  set QT_ENV_DIR=%QT_DIR%
) else if exist "%QTDIR%\bin\moc.exe" (
  echo QTDIR: %QTDIR%
  set QT_ENV_DIR=%QTDIR%
) else (
  echo qt env not found!
  echo need set qt env: QT_DIR or QTDIR
  exit 1
)

set qt_msvc_path=%QT_ENV_DIR%
set vs_qt_dir=%CMAKE_BUILD_DIR%\win_x64
echo build dir is %vs_qt_dir%
echo generate platform project ...
cmake -S %CMAKE_SRC_DIR% -B %vs_qt_dir% -G "Visual Studio 17 2022" -A x64 -T v143 -DCMAKE_CONFIGURATION_TYPES="Debug;Release" -DUSE_STATIC_LIBS:BOOL=OFF -DCMAKE_PREFIX_PATH=%qt_msvc_path% -DQT_OPENSSL_DIR="%QT_OPENSSL_MD_DIR%" -DUSE_OPENSSL:BOOL=ON
set cmake_generate_err=%ERRORLEVEL%
if %cmake_generate_err% NEQ 0 (
  echo generate platform project faild
  exit /b %cmake_generate_err%
)
echo generate platform project success
echo.
echo.

rem qt qt5.15.17 static
set QT_NAME=qt5.15.17
set QT_ENV_DIR=%THIRD_PARTY_DIR%\qt\%QT_NAME%\static\static_msvc2022_64
echo QT_ENV_DIR: %QT_ENV_DIR%
if exist "%QT_ENV_DIR%\bin\moc.exe" (
  echo generate %QT_NAME% static project begin
  set qt_msvc_path=%QT_ENV_DIR%
  set vs_qt_dir=%CMAKE_BUILD_DIR%\static\%QT_NAME%
  echo qt_msvc_path is !qt_msvc_path!
  echo build dir is !vs_qt_dir!

  cmake -S "%CMAKE_SRC_DIR%" -B "!vs_qt_dir!" -G "Visual Studio 17 2022" -A x64 -T v143 -DCMAKE_CONFIGURATION_TYPES="Debug;Release" -DUSE_STATIC_LIBS:BOOL=ON -DCMAKE_PREFIX_PATH=!qt_msvc_path! -DQT_OPENSSL_DIR="%QT_OPENSSL_MT_DIR%" -DUSE_OPENSSL:BOOL=ON

  echo generate %QT_NAME% static project end
) else (
  echo QT_ENV_DIR: %QT_ENV_DIR% not exist
)
echo.
echo.

rem qt qt5.15.17 shared
set QT_NAME=qt5.15.17
set QT_ENV_DIR=%THIRD_PARTY_DIR%\qt\%QT_NAME%\shared\shared_msvc2022_64
echo QT_ENV_DIR: %QT_ENV_DIR%
if exist "%QT_ENV_DIR%\bin\moc.exe" (
  echo generate %QT_NAME% shared project begin
  set qt_msvc_path=%QT_ENV_DIR%
  set vs_qt_dir=%CMAKE_BUILD_DIR%\shared\%QT_NAME%
  echo qt_msvc_path is !qt_msvc_path!
  echo build dir is !vs_qt_dir!

  cmake -S "%CMAKE_SRC_DIR%" -B "!vs_qt_dir!" -G "Visual Studio 17 2022" -A x64 -T v143 -DCMAKE_CONFIGURATION_TYPES="Debug;Release" -DUSE_STATIC_LIBS:BOOL=OFF -DCMAKE_PREFIX_PATH=!qt_msvc_path! -DQT_OPENSSL_DIR="%QT_OPENSSL_MD_DIR%" -DUSE_OPENSSL:BOOL=ON

  echo generate %QT_NAME% shared project end
) else (
  echo QT_ENV_DIR: %QT_ENV_DIR% not exist
)
echo.
echo.
