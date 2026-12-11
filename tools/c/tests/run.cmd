@echo off
rem Checks of the evidence generators and the command lines. Run after tools\build-tools.cmd:
rem     tools\c\tests\run.cmd
rem It needs what the tools need: the retail DLL and map, the X360 PDB and VC8. Everything it writes goes to
rem build\scratch\tests and build\skeleton. Exit status 1 when a check fails.
rem   headers\*.cpp  stand-ins for a class's "needs", then the generated header: it must compile under VC8
rem   relocations    a pointer table compared with the retail table, with and without a changed entry; a .data
rem                  pointer into .bss; __DATE__ and __TIME__ in a function config\stamp-masks.tsv lists
rem   rules          a small checkout for `rules`: two units, and two vendored files with their config\vendored.tsv
setlocal
cd /d "%~dp0..\..\.." || exit /b 2
set "T=build\tools"
set "W=build\scratch\tests"
for /f "delims=" %%i in ('"%T%\doctor.exe" --get x360_pdb') do set "PDB=%%i"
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

rem ---- match: a static table of string pointers and a one-pointer mutation ----
set "POINTER_TABLE=tools\c\tests\relocations\PointerTable.cpp"
"%T%\match.exe" "%POINTER_TABLE%" --diff 0x10c5d070 > "%W%\pointer-table.log" 2>&1
findstr /b /l /c:"MATCH   10c5d070 " "%W%\pointer-table.log" >nul
if errorlevel 1 (echo FAIL  static string pointer table & type "%W%\pointer-table.log" & set FAIL=1) else echo ok    static string pointer table matches

"%T%\match.exe" "%POINTER_TABLE%" --diff 0x10c5d070 --flags="/D SHH_TEST_WRONG_POINTER" > "%W%\wrong-pointer.log" 2>&1
set "POINTER_FAIL=0"
findstr /b /l /c:"DIFF    10c5d070 " "%W%\wrong-pointer.log" >nul || set "POINTER_FAIL=1"
findstr /l /c:"selectionTypeNames +0x8 points to" "%W%\wrong-pointer.log" >nul || set "POINTER_FAIL=1"
if %POINTER_FAIL%==1 (echo FAIL  wrong string pointer in static table & type "%W%\wrong-pointer.log" & set FAIL=1) else echo ok    a pointer to the wrong string fails the referent check

rem ---- match: a .data pointer into .bss, placed by a function of the object that reads the static directly ----
set "BSS_UNIT=tools\c\tests\relocations\BssPointer.cpp"
"%T%\match.exe" "%BSS_UNIT%" --diff 0x1116f2e0 > "%W%\bss-pointer.log" 2>&1
findstr /b /l /c:"MATCH   1116f2e0 " "%W%\bss-pointer.log" >nul
if errorlevel 1 (echo FAIL  .data pointer into .bss & type "%W%\bss-pointer.log" & set FAIL=1) else echo ok    a .data pointer into .bss matches where a function of the object places the static
set "BSS_FAIL=0"
"%T%\match.exe" "%BSS_UNIT%" --diff 0x1116f2e0 --flags="/D SHH_TEST_OTHER_STATIC" > "%W%\bss-other.log" 2>&1
findstr /b /l /c:"DIFF    1116f2e0 " "%W%\bss-other.log" >nul || set "BSS_FAIL=1"
findstr /l /c:"no function of the object" "%W%\bss-other.log" >nul || set "BSS_FAIL=1"
"%T%\match.exe" "%BSS_UNIT%" --diff 0x1116f2e0 --flags="/D SHH_TEST_STATIC_OFFSET" > "%W%\bss-offset.log" 2>&1
findstr /b /l /c:"DIFF    1116f2e0 " "%W%\bss-offset.log" >nul || set "BSS_FAIL=1"
findstr /l /c:"but the pointer holds" "%W%\bss-offset.log" >nul || set "BSS_FAIL=1"
if %BSS_FAIL%==1 (echo FAIL  .data pointer to an unplaced .bss static or another offset & type "%W%\bss-other.log" "%W%\bss-offset.log" & set FAIL=1) else echo ok    a .data pointer to an unplaced .bss static, or to another offset, fails

rem ---- match: build stamps; DescribeEngine is listed in config\stamp-masks.tsv ----
set "STAMP_UNIT=tools\c\tests\relocations\BuildStamp.cpp"
"%T%\match.exe" "%STAMP_UNIT%" --diff 0x10c7fa20 > "%W%\stamp.log" 2>&1
findstr /b /l /c:"MATCH   10c7fa20 " "%W%\stamp.log" >nul
if errorlevel 1 (echo FAIL  __DATE__ and __TIME__ in a listed function & type "%W%\stamp.log" & set FAIL=1) else echo ok    __DATE__ and __TIME__ referents of a listed function compare by shape
set "STAMP_FAIL=0"
"%T%\match.exe" "%STAMP_UNIT%" --diff 0x10c7fa20 --flags="/D SHH_TEST_STAMPS_SWAPPED" > "%W%\stamp-swapped.log" 2>&1
findstr /b /l /c:"DIFF    10c7fa20 " "%W%\stamp-swapped.log" >nul || set "STAMP_FAIL=1"
"%T%\match.exe" "%STAMP_UNIT%" --diff 0x10c7fa20 --flags="/D SHH_TEST_NOT_A_STAMP" > "%W%\stamp-not.log" 2>&1
findstr /b /l /c:"DIFF    10c7fa20 " "%W%\stamp-not.log" >nul || set "STAMP_FAIL=1"
if %STAMP_FAIL%==1 (echo FAIL  swapped stamps or a non-stamp string & type "%W%\stamp-swapped.log" "%W%\stamp-not.log" & set FAIL=1) else echo ok    swapped stamps, or a string that is not a stamp, fail

rem ---- anonymous namespace: the hash-table constructor, its vtable and the vtable's targets ----
set "STR_UNIT=src\Slayer\Standard\StdStringManage.cpp"
set "STR_VTABLE=??_7?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@6B@"
"%T%\match.exe" "%STR_UNIT%" --diff 0x10c99470 > "%W%\anonymous-match.log" 2>&1
findstr /b /l /c:"MATCH   10c99470 " "%W%\anonymous-match.log" >nul
if errorlevel 1 (echo FAIL  anonymous-namespace constructor & type "%W%\anonymous-match.log" & set FAIL=1) else echo ok    anonymous-namespace constructor matches
"%T%\vtables.exe" "%STR_UNIT%" --class "%STR_VTABLE%" > "%W%\anonymous-vtable.log" 2>&1
findstr /b /l /c:"OK       ??_7?$TStrHashTable@" "%W%\anonymous-vtable.log" >nul
if errorlevel 1 (echo FAIL  anonymous-namespace vtable & type "%W%\anonymous-vtable.log" & set FAIL=1) else echo ok    anonymous-namespace vtable and its slots match

rem ---- original unit path: inspect the emitted path because match can accept the legacy string-prefix check ----
set "FILE_UNIT=src\Slayer\StdOS\PC\StdFilePC.cpp"
set "FILE_OBJ=src_Slayer_StdOS_PC_StdFilePC.cpp.obj"
"%T%\match.exe" "%FILE_UNIT%" --diff 0x10cbd380 > "%W%\unit-path-match.log" 2>&1
findstr /b /l /c:"MATCH   10cbd380 " "%W%\unit-path-match.log" >nul
if errorlevel 1 (echo FAIL  StdFilePC assertion function & type "%W%\unit-path-match.log" & set FAIL=1)
"%T%\sweep.exe" "%FILE_UNIT%" --replace-unit-flags --variant= > "%W%\unit-path-sweep.log" 2>&1
"%T%\shh_tool_tests.exe" "build\match\%FILE_OBJ%" "build\sweep\0\%FILE_OBJ%"
if errorlevel 1 (echo FAIL  symbol pairing or original unit path & type "%W%\unit-path-sweep.log" & set FAIL=1)

rem ---- triage: one unit, a class per differing function and its TSV ----
"%T%\triage.exe" "%FILE_UNIT%" --tsv "%W%\triage.tsv" > "%W%\triage.log" 2>&1
findstr /b /l /c:"units 1, not matching" "%W%\triage.log" >nul
if errorlevel 1 (echo FAIL  triage on one unit & type "%W%\triage.log" & set FAIL=1) else echo ok    triage classes the differing functions of one unit and writes its TSV

rem ---- command lines ----
"%T%\match.exe" x.cpp "--flags=C:/Program Files/Git/Oi" > "%W%\flags.log" 2>&1
if not errorlevel 2 (echo FAIL  match accepts a --flags value Git Bash rewrote & set FAIL=1) else (
    findstr /c:"MSYS_NO_PATHCONV=1" "%W%\flags.log" >nul
    if errorlevel 1 (echo FAIL  match does not name MSYS_NO_PATHCONV & set FAIL=1) else echo ok    a rewritten --flags value stops match, naming MSYS_NO_PATHCONV=1
)
"%T%\sweep.exe" x.cpp --variant "C:/Program Files/Git/O2 /Ob2" > "%W%\flags.log" 2>&1
if not errorlevel 2 (echo FAIL  sweep accepts a --variant value Git Bash rewrote & set FAIL=1) else echo ok    a rewritten --variant value stops sweep

rem ---- rules: the totals of the files given, and vendored files (config\vendored.tsv) ----
rem Keep git from discovering the enclosing checkout when TEMP is inside the worktree.
setlocal
set "GIT_CEILING_DIRECTORIES=%TEMP%"
set "FX=%TEMP%\shh-tests-%RANDOM%"
mkdir "%FX%\config" || exit /b 2
xcopy /e /q /y "%~dp0rules" "%FX%\" >nul
copy /y config\target.tsv "%FX%\config\" >nul
set "SHH_ROOT=%FX%"
"%T%\rules.exe" src\B.cpp > "%W%\rules-file.log" 2>&1
"%T%\rules.exe" > "%W%\rules-all.log" 2>&1
rmdir /s /q "%FX%"
endlocal
findstr /l /c:"claimed functions 3, MATCH-PENDING 1 (1 by marker), rule-clean 2" "%W%\rules-file.log" >nul
if errorlevel 1 (echo FAIL  rules ^<file^>: the totals are not the file's & type "%W%\rules-file.log" & set FAIL=1) else echo ok    rules ^<file^> counts that file's markers only
set VENDORED=0
findstr /l /c:"src\vendored\up.c:3: R17 [match]" "%W%\rules-all.log" >nul || set VENDORED=1
findstr /l /c:"src\vendored\up.c:2:" "%W%\rules-all.log" >nul && set VENDORED=1
findstr /l /c:"(1 in unmodified upstream text)" "%W%\rules-all.log" >nul || set VENDORED=1
if %VENDORED%==1 (echo FAIL  vendored file: only the line added to upstream must be reported & type "%W%\rules-all.log" & set FAIL=1) else echo ok    vendored file: a finding on an upstream line is counted, one on an added line reported
set VENDORED=0
findstr /l /c:"warning: src\vendored\gone.c" "%W%\rules-all.log" >nul || set VENDORED=1
findstr /l /c:"src\vendored\gone.c:2: R17 [match]" "%W%\rules-all.log" >nul || set VENDORED=1
if %VENDORED%==1 (echo FAIL  vendored file without its reference: a warning and every finding & type "%W%\rules-all.log" & set FAIL=1) else echo ok    vendored file without its reference: warned about and checked in full
set SCOPE=0
findstr /l /c:"type TTwice is also defined" "%W%\rules-all.log" >nul || set SCOPE=1
findstr /l /c:"TSpacedOnly is also defined" "%W%\rules-all.log" >nul && set SCOPE=1
findstr /l /c:"TAnonOnly is also defined" "%W%\rules-all.log" >nul && set SCOPE=1
findstr /l /c:"TInline is also defined" "%W%\rules-all.log" >nul && set SCOPE=1
findstr /l /c:"type TOtherHost is also defined" "%W%\rules-all.log" >nul && set SCOPE=1
if %SCOPE%==1 (echo FAIL  rules R1: a second definition must be found, and namespaced, anonymous-namespace and function-local namesakes left alone & type "%W%\rules-all.log" & set FAIL=1) else echo ok    rules R1 keys types by namespace path, keeps anonymous namespaces per file and skips function-local types
"%T%\rules.exe" --upstream > "%W%\rules-tree.log" 2>&1
findstr /b /l /c:"warning:" "%W%\rules-tree.log" >nul
if not errorlevel 1 (echo FAIL  config\vendored.tsv names a reference that cannot be read & findstr /b /l /c:"warning:" "%W%\rules-tree.log" & set FAIL=1) else echo ok    every reference in config\vendored.tsv can be read

rem ---- report --kinds: the game-code columns are retail's and do not move with progress ----
"%T%\report.exe" --kinds --top 0 > "%W%\kinds.log" 2>&1
set KINDS=0
findstr /r /c:"^all  *76516  *14103613 " "%W%\kinds.log" >nul || set KINDS=1
findstr /r /c:"deleting destructors (??_G, ??_E)  *3118  *163453 " "%W%\kinds.log" >nul || set KINDS=1
findstr /r /c:"implicit constructors, destructors, operator=  *904  *103714 " "%W%\kinds.log" >nul || set KINDS=1
findstr /r /c:"script sequences (\*_namespace scopes)  *20974  *1782717 " "%W%\kinds.log" >nul || set KINDS=1
if %KINDS%==1 (echo FAIL  report --kinds: the game's functions by kind & type "%W%\kinds.log" & set FAIL=1) else echo ok    report --kinds: 76516 game functions, 3118 deleting destructors, 904 implicit members, 20974 sequence functions

if %FAIL%==0 (echo all checks passed) else echo SOME CHECKS FAILED
exit /b %FAIL%

:skel
"%T%\skeleton.exe" %1 > "%W%\skeleton.log" 2>&1
findstr /b /l /c:"%~1 -> %~2" "%W%\skeleton.log" >nul
if errorlevel 1 (echo FAIL  skeleton %~1 is not at %~2 & type "%W%\skeleton.log" & set FAIL=1) else echo ok    skeleton %~1 -^> %~2
exit /b 0
