@echo off
rem Builds the C tools into build\tools\ with the VS 2026 (v18) x64 compiler.
setlocal
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cd /d "%~dp0c" || exit /b 1
cmake --workflow --preset tools || exit /b 1
