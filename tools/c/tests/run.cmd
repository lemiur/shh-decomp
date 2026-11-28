@echo off
rem Checks of the evidence generators and the command lines. Run after tools\build-tools.cmd:
rem     tools\c\tests\run.cmd
rem It needs what the tools need: the retail DLL and map, the X360 PDB and VC8. Everything it writes goes to
rem build\scratch\tests and build\skeleton. Exit status 1 when a check fails.
rem   headers\*.cpp  stand-ins for a class's "needs", then the generated header: it must compile under VC8
rem   rules\src      a two-file checkout for the totals of `rules <file>`
setlocal
cd /d "%~dp0..\..\.." || exit /b 2
set "T=build\tools"
set "W=build\scratch\tests"
for /f "delims=" %%i in ('git rev-parse --path-format^=absolute --git-common-dir') do set "GITDIR=%%i"
for %%i in ("%GITDIR%\..") do set "MAIN=%%~fi"
set "PDB=%MAIN%\_extracted\X360\Slayer_r.pdb"
if not exist "%PDB%" (echo run.cmd: no %PDB% & exit /b 2)
if exist "%W%" rmdir /s /q "%W%"
mkdir "%W%" || exit /b 2
copy /y "%~dp0headers\*.cpp" "%W%\" >nul
set FAIL=0

rem ---- pdb.exe header: forward declarations, namespaces, overload order ----
"%T%\pdb.exe" "%PDB%" header TGame > "%W%\TGame.gen.h"
"%T%\pdb.exe" "%PDB%" header ICharacter > "%W%\ICharacter.gen.h"
"%T%\pdb.exe" "%PDB%" header physics::TPhantom > "%W%\physics_TPhantom.gen.h"
"%T%\pdb.exe" "%PDB%" header scripting::TSequence > "%W%\scripting_TSequence.gen.h"
"%T%\pdb.exe" "%PDB%" header TAIMgr TAIObjectBase TCameraUtility TCharEventTreeSerializer > "%W%\NoNeeds.gen.h"
"%T%\pdb.exe" "%PDB%" header TAttackTable > "%W%\TAttackTable.gen.h"
"%T%\pdb.exe" "%PDB%" header TReactionGenericTable > "%W%\TReactionGenericTable.gen.h"
"%T%\pdb.exe" "%PDB%" header TArchive TArchiveReadFile > "%W%\Archive.gen.h"

"%T%\match.exe" %W%\HdrTGame.cpp %W%\HdrICharacter.cpp %W%\HdrPhantom.cpp %W%\HdrSequence.cpp %W%\HdrNoNeeds.cpp %W%\HdrReaction.cpp %W%\HdrAttack.cpp > "%W%\headers.log" 2>&1
if errorlevel 1 (echo FAIL  generated headers compile under VC8 & type "%W%\headers.log" & set FAIL=1) else echo ok    generated headers compile under VC8: TGame, ICharacter, physics::TPhantom, scripting::TSequence, 3 more

"%T%\vtables.exe" %W%\VtArchive.cpp --class TArchiveReadFile > "%W%\vtables.log" 2>&1
if errorlevel 1 (echo FAIL  overload order: TArchiveReadFile's vtable & type "%W%\vtables.log" & set FAIL=1) else echo ok    overload order: TArchiveReadFile's vtable is retail's

findstr /l /c:"TMatrix4 m_earMatrix; /* +0x180 */ // check alignment" "%W%\TGame.gen.h" >nul
if errorlevel 1 (echo FAIL  TGame::m_earMatrix is not marked "check alignment" & set FAIL=1) else echo ok    TGame::m_earMatrix is marked "check alignment"

rem ---- skeleton: unit paths and file-static functions ----
call :skel IMapTrigger.obj "src\SrcCore\GCore\GObjects\IMapTrigger.cpp"
call :skel GO.obj "src\SrcCore\GCore\GO.cpp"
call :skel framing.obj "src\Slayer\StdAudio\Lib\Common\tremorlowmem\framing.c"
call :skel minilzo.obj "src\Slayer\Standard\compression\minilzo.cpp"
call :skel StdFileName.obj "src\Slayer\Standard\StdFileName.cpp"
call :skel WinMain.obj "src\Slayer\Engine\EShellOS\Windows\WinMain.cpp"
findstr /l /c:"static char* GetThreadPathBuffer() // static: not in the PC map" build\skeleton\StdFileName.cpp >nul
if errorlevel 1 (echo FAIL  skeleton StdFileName.obj: GetThreadPathBuffer is not placed & set FAIL=1) else echo ok    skeleton StdFileName.obj places the static GetThreadPathBuffer
findstr /b /l /c:"STATIC GetThreadPathBuffer" build\skeleton\StdFileName.evidence.txt >nul
if errorlevel 1 (echo FAIL  skeleton StdFileName.obj: the evidence file does not list GetThreadPathBuffer & set FAIL=1)

rem ---- command lines ----
"%T%\match.exe" x.cpp "--flags=C:/Program Files/Git/Oi" > "%W%\flags.log" 2>&1
if not errorlevel 2 (echo FAIL  match accepts a --flags value Git Bash rewrote & set FAIL=1) else (
    findstr /c:"MSYS_NO_PATHCONV=1" "%W%\flags.log" >nul
    if errorlevel 1 (echo FAIL  match does not name MSYS_NO_PATHCONV & set FAIL=1) else echo ok    a rewritten --flags value stops match, naming MSYS_NO_PATHCONV=1
)
"%T%\sweep.exe" x.cpp --variant "C:/Program Files/Git/O2 /Ob2" > "%W%\flags.log" 2>&1
if not errorlevel 2 (echo FAIL  sweep accepts a --variant value Git Bash rewrote & set FAIL=1) else echo ok    a rewritten --variant value stops sweep

mkdir "%W%\checkout\config" "%W%\checkout\src"
copy /y config\target.tsv "%W%\checkout\config\" >nul
copy /y "%~dp0rules\src\*.cpp" "%W%\checkout\src\" >nul
set "SHH_ROOT=%CD%\%W%\checkout"
"%T%\rules.exe" src\B.cpp > "%W%\rules.log" 2>&1
set "SHH_ROOT="
findstr /l /c:"0 [match] finding(s), 0 advisory; claimed functions 3, MATCH-PENDING 1 (1 by marker), rule-clean 2" "%W%\rules.log" >nul
if errorlevel 1 (echo FAIL  rules ^<file^>: the totals are not the file's & type "%W%\rules.log" & set FAIL=1) else echo ok    rules ^<file^> counts that file's markers only

if %FAIL%==0 (echo all checks passed) else echo SOME CHECKS FAILED
exit /b %FAIL%

:skel
"%T%\skeleton.exe" %1 > "%W%\skeleton.log" 2>&1
findstr /b /l /c:"%~1 -> %~2" "%W%\skeleton.log" >nul
if errorlevel 1 (echo FAIL  skeleton %~1 is not at %~2 & type "%W%\skeleton.log" & set FAIL=1) else echo ok    skeleton %~1 -^> %~2
exit /b 0
