@echo off
setlocal
pushd "%~dp0src" || exit /b 1
set "VITIS=C:\AMDDesignTools\2026.1\gnu\aarch32\nt\gcc-arm-none-eabi"
set "PATH=C:\msys64\ucrt64\bin;%VITIS%\bin;%VITIS%\x86_64-oesdk-mingw32\usr\bin\arm-xilinx-eabi;%PATH%"
set "ARM_BINUTILS=arm-xilinx-eabi-"
if /i not "%~1"=="auto" start "" explorer.exe "%CD%"
mingw32-make clean >nul || goto fail
echo ===== 1/3   HOST   ^|   mingw32-make build PLATFORM=HOST =====
mingw32-make build PLATFORM=HOST || goto fail
echo.
echo Running c1m2.exe
c1m2.exe || goto fail
echo.
dir /b /on
if /i not "%~1"=="auto" pause
echo.
echo ===== 2/3   MSP432   ^|   mingw32-make build PLATFORM=MSP432 =====
mingw32-make clean >nul || goto fail
mingw32-make build PLATFORM=MSP432 || goto fail
arm-xilinx-eabi-objdump -f c1m2.out || goto fail
dir /b /on
if /i not "%~1"=="auto" pause
echo.
echo ===== 3/3   CLEAN   ^|   mingw32-make clean =====
mingw32-make clean || goto fail
for %%f in (*.o *.d *.i *.asm c1m2.map c1m2.exe c1m2.out .platform-*) do if exist "%%f" goto fail
dir /b /on
echo PASS - HOST, MSP432 and CLEAN
if /i not "%~1"=="auto" pause
popd
exit /b 0
:fail
echo ERROR - Check the messages above and the paths in SHOW_C1M2.cmd.
if /i not "%~1"=="auto" pause
popd
exit /b 1
