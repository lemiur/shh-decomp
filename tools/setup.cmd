@echo off
rem Sets up a checkout on a new machine: builds the tools, extracts the four input files from your own archives,
rem and runs doctor. Safe to run again; it skips what is already in place.
rem     tools\setup.cmd [<folder holding the .7z archives>]
rem The folder defaults to the main checkout. Every .7z in it is searched with 7-Zip for
rem   g_SilentHill.sgl, g_SilentHill.map   (the PC release, 2008-10-22)  -> retail_dir  (_extracted\WIN)
rem   Slayer_r.pdb, Slayer_r.map           (the Xbox 360 June 2008 build) -> x360_dir   (_extracted\X360)
rem The files must match the hashes in config\target.tsv; doctor checks them. To keep them somewhere else, set
rem retail_dir and x360_dir in config\local.tsv (see config\local.example.tsv) before running this.
setlocal
cd /d "%~dp0.." || exit /b 1

echo == building the tools
call tools\build-tools.cmd || (echo setup: the tool build failed & exit /b 1)
set "T=%CD%\build\tools"

for /f "delims=" %%i in ('"%T%\doctor.exe" --get main_root') do set "MAIN=%%i"
set "SRC=%~1"
if not defined SRC set "SRC=%MAIN%"
for /f "delims=" %%i in ('"%T%\doctor.exe" --get retail_dir') do set "RETAIL=%%i"
for /f "delims=" %%i in ('"%T%\doctor.exe" --get x360_dir') do set "X360=%%i"

set "SEVENZIP="
for /f "delims=" %%i in ('where 7z 2^>nul') do if not defined SEVENZIP set "SEVENZIP=%%i"
if not defined SEVENZIP if exist "%ProgramFiles%\7-Zip\7z.exe" set "SEVENZIP=%ProgramFiles%\7-Zip\7z.exe"

call :extract "%RETAIL%" g_SilentHill.sgl g_SilentHill.map
call :extract "%X360%" Slayer_r.pdb Slayer_r.map

echo.
echo == doctor
"%T%\doctor.exe"
exit /b %ERRORLEVEL%

rem :extract <dir> <file1> <file2>: extracts both files from the first archive in SRC that has them.
:extract
if exist "%~1\%~2" if exist "%~1\%~3" (echo == %~2, %~3: already in %~1 & exit /b 0)
if not defined SEVENZIP (echo == %~2, %~3: not in %~1, and no 7-Zip to extract them & exit /b 0)
for %%A in ("%SRC%\*.7z") do (
    if not exist "%~1\%~2" (
        "%SEVENZIP%" e -y -r -bso0 -bsp0 "-o%~1" "%%~fA" %~2 %~3 >nul 2>&1
        if exist "%~1\%~2" echo == %~2, %~3: extracted from %%~nxA
    )
)
if not exist "%~1\%~2" echo == %~2, %~3: no archive in %SRC% has them
exit /b 0
