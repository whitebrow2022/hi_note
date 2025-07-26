@cls
@title Generate 'Visual Studio 17 2022' solution to build %XPlatLibNameBase%
@echo off

setlocal enabledelayedexpansion

rem code style, refer to: https://google.github.io/styleguide/shellguide.html

rem The %~dp0 (that is a zero) variable when referenced within a Windows batch file will expand to the drive letter and path of that batch file.
set BAT_DIR=%~dp0%

rem The variables %0-%9 refer to the command line parameters of the batch file.
rem %1-%9 refer to command line arguments after the batch file name. %0 refers to the batch file itself.

set BATCH_FILE=%0

echo Generate qt tutorial

set TUTORIAL_SRC_DIR=%BAT_DIR%src

rem qt static
set QT_NAME=qt5.15.17
set QT_ENV_DIR=%BAT_DIR%..\%QT_NAME%\static\static_msvc2022_64
echo QT_ENV_DIR: %QT_ENV_DIR%
if exist "%QT_ENV_DIR%\bin\moc.exe" (
  echo generate %QT_NAME% static project begin
  set qt_msvc_path=%QT_ENV_DIR%
  set vs_qt_dir=%BAT_DIR%\build\static\%QT_NAME%
  echo qt_msvc_path is !qt_msvc_path!
  echo build dir is !vs_qt_dir!

  cmake -S "%TUTORIAL_SRC_DIR%" -B "!vs_qt_dir!" -G "Visual Studio 17 2022" -A x64 -T v143 -DCMAKE_CONFIGURATION_TYPES="Debug;Release" -DUSE_STATIC_LIBS:BOOL=ON -DCMAKE_PREFIX_PATH=!qt_msvc_path!

  echo generate %QT_NAME% static project end
) else (
  echo QT_ENV_DIR: %QT_ENV_DIR% not exist
)

rem qt shared
set QT_NAME=qt5.15.17
set QT_ENV_DIR=%BAT_DIR%..\%QT_NAME%\shared\shared_msvc2022_64
echo QT_ENV_DIR: %QT_ENV_DIR%
if exist "%QT_ENV_DIR%\bin\moc.exe" (
  echo generate %QT_NAME% shared project begin
  set qt_msvc_path=%QT_ENV_DIR%
  set vs_qt_dir=%BAT_DIR%\build\shared\%QT_NAME%
  echo qt_msvc_path is !qt_msvc_path!
  echo build dir is !vs_qt_dir!

  cmake -S "%TUTORIAL_SRC_DIR%" -B "!vs_qt_dir!" -G "Visual Studio 17 2022" -A x64 -T v143 -DCMAKE_CONFIGURATION_TYPES="Debug;Release" -DUSE_STATIC_LIBS:BOOL=OFF -DCMAKE_PREFIX_PATH=!qt_msvc_path!

  echo generate %QT_NAME% shared project end
) else (
  echo QT_ENV_DIR: %QT_ENV_DIR% not exist
)

rem qt static
set QT_NAME=qt6.8.3
set QT_ENV_DIR=%BAT_DIR%..\%QT_NAME%\static\static_msvc2022_64
echo QT_ENV_DIR: %QT_ENV_DIR%
if exist "%QT_ENV_DIR%\bin\moc.exe" (
  echo generate %QT_NAME% static project begin
  set qt_msvc_path=%QT_ENV_DIR%
  set vs_qt_dir=%BAT_DIR%\build\static\%QT_NAME%
  echo qt_msvc_path is !qt_msvc_path!
  echo build dir is !vs_qt_dir!

  cmake -S "%TUTORIAL_SRC_DIR%" -B "!vs_qt_dir!" -G "Visual Studio 17 2022" -A x64 -T v143 -DCMAKE_CONFIGURATION_TYPES="Debug;Release" -DUSE_STATIC_LIBS:BOOL=ON -DCMAKE_PREFIX_PATH=!qt_msvc_path!

  echo generate %QT_NAME% static project end
) else (
  echo QT_ENV_DIR: %QT_ENV_DIR% not exist
)

rem qt shared
set QT_NAME=qt6.8.3
set QT_ENV_DIR=%BAT_DIR%..\%QT_NAME%\shared\shared_msvc2022_64
echo QT_ENV_DIR: %QT_ENV_DIR%
if exist "%QT_ENV_DIR%\bin\moc.exe" (
  echo generate %QT_NAME% shared project begin
  set qt_msvc_path=%QT_ENV_DIR%
  set vs_qt_dir=%BAT_DIR%\build\shared\%QT_NAME%
  echo qt_msvc_path is !qt_msvc_path!
  echo build dir is !vs_qt_dir!

  cmake -S "%TUTORIAL_SRC_DIR%" -B "!vs_qt_dir!" -G "Visual Studio 17 2022" -A x64 -T v143 -DCMAKE_CONFIGURATION_TYPES="Debug;Release" -DUSE_STATIC_LIBS:BOOL=OFF -DCMAKE_PREFIX_PATH=!qt_msvc_path!

  echo generate %QT_NAME% shared project end
) else (
  echo QT_ENV_DIR: %QT_ENV_DIR% not exist
)
