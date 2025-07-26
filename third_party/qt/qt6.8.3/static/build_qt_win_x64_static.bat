@cls
@title Build Qt 6.8.3 Static
@echo off

rem The %~dp0 (that is a zero) variable when referenced within a Windows batch file will expand to the drive letter and path of that batch file.
set BAT_DIR=%~dp0%
set ROOT_DIR=%BAT_DIR%

set CMAKE_DIR=C:\Program Files\CMake\bin
if not exist "%CMAKE_DIR%\cmake.exe" (
  echo %CMAKE_DIR% invalid
  exit 1
)
set PATH=%CMAKE_DIR%;%PATH%

rem ninja
set QT_NINJA_DIR=%BAT_DIR%\..\..\..\..\tools\ninja
set QT_NINJA_PATH=%QT_NINJA_DIR%\ninja.exe
"%QT_NINJA_PATH%" --version >NUL 2>&1
set NINJA_VERSION_ERR=%ERRORLEVEL%
if %NINJA_VERSION_ERR% NEQ 0 (
  echo ninja check failed
  exit /b %NINJA_VERSION_ERR%
)
set PATH=%QT_NINJA_DIR%;%PATH%

set SEVEN_ZIP_CMD_PATH=%BAT_DIR%\..\..\..\..\tools\7z\7z.exe
if not exist "%SEVEN_ZIP_CMD_PATH%" (
  echo %SEVEN_ZIP_CMD_PATH% not exist, we need 7z.exe
  exit 1
)

rem qt static src releated infos
set QT_SRC_URL=https://download.qt.io/official_releases/qt/6.8/6.8.3/single/qt-everywhere-src-6.8.3.zip
set QT_STATIC_DIR=%ROOT_DIR%
rem set DISK_PATH=%~d0%
rem set QT_SRC_PARENT_DIR=%DISK_PATH%\qt_src
set QT_SRC_PARENT_DIR=%ROOT_DIR%
set QT_SRC_ZIP_FILE_NAME=qt-everywhere-src-6.8.3.zip
set QT_RAW_SRC_FILE_NAME=qt-everywhere-src-6.8.3
set QT_SRC_FILE_NAME=src
set QT_SRC_ZIP_FILE_PATH=%QT_SRC_PARENT_DIR%\%QT_SRC_ZIP_FILE_NAME%
set QT_RAW_SRC_DIR=%QT_SRC_PARENT_DIR%\%QT_RAW_SRC_FILE_NAME%
set QT_SRC_DIR=%QT_SRC_PARENT_DIR%\%QT_SRC_FILE_NAME%
set QT_SRC_CONFIG_PATH=%QT_SRC_DIR%\configure.bat

rem download qt
if exist "%QT_SRC_ZIP_FILE_PATH%" (
  echo %QT_SRC_ZIP_FILE_PATH% exist, not need to download
) else (
  echo %QT_SRC_ZIP_FILE_PATH% not exist, download from %QT_SRC_URL%
  if not exist "%QT_SRC_PARENT_DIR%" (
    mkdir "%QT_SRC_PARENT_DIR%"
  )
  pushd %QT_SRC_PARENT_DIR%
  curl -LO "%QT_SRC_URL%"
  popd
  echo download %QT_SRC_URL% finished
)

rem unzip qt
if exist "%QT_SRC_CONFIG_PATH%" (
  echo %QT_SRC_CONFIG_PATH% exist
) else (
  if exist "%QT_SRC_ZIP_FILE_PATH%" (
    rmdir /s /q "%QT_RAW_SRC_DIR%"
    rem unzip
    echo unzip %QT_SRC_ZIP_FILE_PATH% to %QT_SRC_PARENT_DIR%
    rem unzip -q %QT_SRC_ZIP_FILE_PATH% -d %QT_SRC_PARENT_DIR%
    echo y | %SEVEN_ZIP_CMD_PATH% x -bsp2 "%QT_SRC_ZIP_FILE_PATH%" -o"%QT_SRC_PARENT_DIR%"
    echo unzip finshed

    rmdir /s /q "%QT_SRC_DIR%"
    move "%QT_RAW_SRC_DIR%" "%QT_SRC_DIR%"
    if %ERRORLEVEL% neq 0 (
      echo move command failed with error code %ERRORLEVEL%.
      exit /b %ERRORLEVEL%
    ) 
  ) else (
    echo %QT_SRC_ZIP_FILE_PATH% not found.
    exit 1
  )
)

if exist "%QT_SRC_CONFIG_PATH%" (
  echo %QT_SRC_CONFIG_PATH% exist
) else (
  echo %QT_SRC_CONFIG_PATH% not exist
  rmdir /s /q "%QT_RAW_SRC_DIR%"
  exit 1
)

rem find qt env
set QT_ENV_DIR=C:\Qt\6.8.3\msvc2022_64
if exist "%QT_ENV_DIR%\bin\moc.exe" (
  echo QT_ENV_DIR: %QT_ENV_DIR%
) else (
  echo %QT_ENV_DIR% not exist
  exit 1
)

rem try to find 2022
set VCVARSALL_PATH="C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvarsall.bat"
if not exist %VCVARSALL_PATH% (
  set VCVARSALL_PATH="C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat"
)

if not exist %VCVARSALL_PATH% (
  echo "vcvarsall.bat path not find!"
  exit 1
) else (
  echo "vcvarsall.bat path is %VCVARSALL_PATH%"
)

call %VCVARSALL_PATH% x64 > NUL:

set QT_SHARED_DIR=%QT_ENV_DIR%
echo pre built qt dir is %QT_SHARED_DIR%
set QT_STATIC_LIB_DIR_NAME=static_msvc2022_64

rem Force English locale to avoid weird effects of tools localization.
set LANG="en"
set QT_INSTALL_PREFIX="%QT_STATIC_DIR%\%QT_STATIC_LIB_DIR_NAME%"

if exist %QT_INSTALL_PREFIX%\bin\moc.exe (
  echo "qt static lib exist"
  exit 0
)

echo "build qt begin"

set PATH=%PATH%;%QT_SHARED_DIR%\bin;%QT_SHARED_DIR%\opt\bin

rem echo %PATH%

pushd %QT_SRC_DIR%

rem openssl
set OPENSSL_DIR=%ROOT_DIR%..\..\..\openssl\prebuilt\mt
echo openssl dir is %OPENSSL_DIR%

set OPENSSL_ROOT_DIR=%OPENSSL_DIR%

rem apply patchs
set PATCH_DIR=%ROOT_DIR%\..\patch
set PATCH_MSVC_DESKTOP_CONF_PATH=%PATCH_DIR%\msvc-desktop.conf
set QT_MSVC_DESKTOP_CONF_PATH=%QT_SRC_DIR%\qtbase\mkspecs\common\msvc-desktop.conf
echo copy /y "%PATCH_MSVC_DESKTOP_CONF_PATH%" "%QT_MSVC_DESKTOP_CONF_PATH%"
copy /y "%PATCH_MSVC_DESKTOP_CONF_PATH%" "%QT_MSVC_DESKTOP_CONF_PATH%"
if %ERRORLEVEL% neq 0 (
  echo Copy command failed with error code %ERRORLEVEL%.
  exit /b %ERRORLEVEL%
) 

set TIME_ANALYSIS_FILE_PATH=%BAT_DIR%qt_build_time_timing_analysis.txt
echo qt build timing analysis: > "%TIME_ANALYSIS_FILE_PATH%"

echo qt build begin time: %time% >> "%TIME_ANALYSIS_FILE_PATH%"

rem static debug and release
call configure.bat -static -static-runtime -debug-and-release -force-debug-info -platform win32-msvc -opensource -confirm-license -openssl-linked -prefix %QT_INSTALL_PREFIX% -qt-zlib -qt-libpng -qt-libjpeg -qt-freetype -no-opengl -skip qt3d -skip qtdeclarative -skip qtquicktimeline -skip qtquick3d -skip qtgraphs -skip qtlocation -skip qtwebengine -skip qtdoc -skip qtlottie -skip qtmqtt -skip qtopcua -skip qtquick3dphysics -skip qtquickeffectmaker -skip qtspeech -skip qtvirtualkeyboard -skip qtactiveqt -skip qtcoap -skip qtscxml -skip qtcharts -skip qtconnectivity -skip qtdatavis3d -skip qtgrpc -skip qtwebsockets -skip qtremoteobjects -skip qthttpserver -skip qtsensors -skip qtwayland -skip qtwebchannel -skip qtpdf -skip qtwebglplugin -skip qtwebview -nomake examples -nomake tests -- -D OPENSSL_ROOT_DIR="%OPENSSL_ROOT_DIR%" -D OPENSSL_USE_STATIC_LIBS=ON

rem build release
cmake --build . --parallel
set CMAKE_BUILD_ERR=%ERRORLEVEL%
if %CMAKE_BUILD_ERR% NEQ 0 (
  echo cmake build failed
  rmdir /s /q "%QT_INSTALL_PREFIX%"
  rmdir /s /q "%QT_SRC_DIR%"
  exit /b %CMAKE_BUILD_ERR%
)
cmake --install .

rem build debug
cmake --build . --parallel --config Debug
set CMAKE_BUILD_ERR=%ERRORLEVEL%
if %CMAKE_BUILD_ERR% NEQ 0 (
  echo cmake build debug failed
  rmdir /s /q "%QT_INSTALL_PREFIX%"
  rmdir /s /q "%QT_SRC_DIR%"
  exit /b %CMAKE_BUILD_ERR%
)
cmake --install . --config Debug

echo qt build   end time: %time% >> "%TIME_ANALYSIS_FILE_PATH%"

popd

echo "build qt end"

exit 0

rem copy openssl lib to qt lib dir
set OPENSSL_LIB_DIR=%OPENSSL_DIR%\lib
set OPENSSL_INSTALL_DIR="%QT_INSTALL_PREFIX%\lib"
set MT_OPENSSL_SSL_LIB_NAME=libssl
set MT_OPENSSL_CRYPTO_LIB_NAME=libcrypto
set MTD_OPENSSL_SSL_LIB_NAME=libssld
set MTD_OPENSSL_CRYPTO_LIB_NAME=libcryptod
@copy /Y "%OPENSSL_LIB_DIR%\%MT_OPENSSL_SSL_LIB_NAME%.lib" "%OPENSSL_INSTALL_DIR%\%MT_OPENSSL_SSL_LIB_NAME%.lib"
@copy /Y "%OPENSSL_LIB_DIR%\%MT_OPENSSL_CRYPTO_LIB_NAME%.lib" "%OPENSSL_INSTALL_DIR%\%MT_OPENSSL_CRYPTO_LIB_NAME%.lib"
@copy /Y "%OPENSSL_LIB_DIR%\%MTD_OPENSSL_SSL_LIB_NAME%.lib" "%OPENSSL_INSTALL_DIR%\%MTD_OPENSSL_SSL_LIB_NAME%.lib"
@copy /Y "%OPENSSL_LIB_DIR%\%MTD_OPENSSL_CRYPTO_LIB_NAME%.lib" "%OPENSSL_INSTALL_DIR%\%MTD_OPENSSL_CRYPTO_LIB_NAME%.lib"


