@cls
@title Setup msvc compile env
@echo off

rem The %~dp0 (that is a zero) variable when referenced within a Windows batch file will expand to the drive letter and path of that batch file.
set BAT_DIR=%~dp0%

rem The variables %0-%9 refer to the command line parameters of the batch file.
rem %1-%9 refer to command line arguments after the batch file name. %0 refers to the batch file itself.

rem try to find 2022
set vcvarsall_path="C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvarsall.bat"
if not exist %vcvarsall_path% (
  set vcvarsall_path="C:\Program Files\Microsoft Visual Studio\2022\Preview\VC\Auxiliary\Build\vcvarsall.bat"
)
if not exist %vcvarsall_path% (
  set vcvarsall_path="C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat"
)

if not exist %vcvarsall_path% (
  echo "vcvarsall.bat path not find!"
  pause
  exit 1
) else (
  echo "vcvarsall.bat path is %vcvarsall_path%"
)

set old_path=%PATH%

if /I "%1"=="x64" (
  call %vcvarsall_path% x64 > NUL:
) else (
  call %vcvarsall_path% x86 > NUL:
)

set VS_ENV_SH_PATH=%BAT_DIR%\vs_env.sh

echo #!/bin/bash > %VS_ENV_SH_PATH%
echo export INCLUDE='%INCLUDE%' >> %VS_ENV_SH_PATH%
echo export LIB='%LIB%' >> %VS_ENV_SH_PATH%
echo export LIBPATH='%LIBPATH%'  >> %VS_ENV_SH_PATH%

call set new_path=%%PATH:%old_path%=%%
set new_path=%new_path:C:=/c%
set new_path=%new_path:\=/%
set new_path=%new_path:;=:%
echo export PATH="%new_path%:$PATH" >> %VS_ENV_SH_PATH%
