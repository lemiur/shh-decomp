@echo off
rem Builds the C tools into build\tools\ with an x64 MSVC (VS 2026 is the tested one) and its CMake and Ninja.
rem Run it from any prompt: it finds Visual Studio with vswhere, unless a developer prompt is already set up
rem (VCINSTALLDIR set and cl on PATH). Set SHH_VCVARS to a vcvars64.bat to choose the Visual Studio yourself.
setlocal
if defined VCINSTALLDIR (
    where cl >nul 2>&1 && goto build
)
if defined SHH_VCVARS goto vcvars
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
    echo build-tools: no vswhere.exe. Install Visual Studio with "Desktop development with C++", or set SHH_VCVARS.
    exit /b 1
)
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -prerelease -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if not defined VSDIR (
    echo build-tools: no Visual Studio with the x64 C++ tools. Install "Desktop development with C++".
    exit /b 1
)
set "SHH_VCVARS=%VSDIR%\VC\Auxiliary\Build\vcvars64.bat"
:vcvars
if not exist "%SHH_VCVARS%" (
    echo build-tools: %SHH_VCVARS% not found.
    exit /b 1
)
rem vcvars64.bat runs vswhere.exe itself and expects it on PATH.
if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" set "PATH=%PATH%;%ProgramFiles(x86)%\Microsoft Visual Studio\Installer"
call "%SHH_VCVARS%" >nul || exit /b 1
:build
where cmake >nul 2>&1 || (echo build-tools: no cmake. Install the "C++ CMake tools for Windows" component. & exit /b 1)
where ninja >nul 2>&1 || (echo build-tools: no ninja. Install the "C++ CMake tools for Windows" component. & exit /b 1)
cd /d "%~dp0c" || exit /b 1
cmake --workflow --preset tools || exit /b 1
