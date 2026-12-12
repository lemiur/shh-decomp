# Tools

C programs in `tools/c`. Build them with `tools\build-tools.cmd` (`/W4 /WX`); they land in `build\tools\`. The
script finds an x64 MSVC with vswhere (VS 2026 is the tested one; set `SHH_VCVARS` to a `vcvars64.bat` to pick
another), or uses the developer prompt it runs in. `tools\setup.cmd [<archive folder>]` builds the tools, extracts
the inputs from the archives with 7-Zip, and runs `doctor`.
- `lib/` is the shared core: PE image, MSVC map, COFF objects, project config, annotations, the VC8 compile
  driver, the function comparator and capstone disassembly.
- `lib/pdb/` is the Xbox 360 PDB reader ([pdb-tool.md](pdb-tool.md)).

Every tool finds the checkout from the current directory, or from `SHH_ROOT`. Every tool checks the retail DLL
and map against `config/target.tsv` before it reads them.

**Checks.** `tools\c\tests\run.cmd` runs the tools against known answers and prints `ok` or `FAIL` per check:
- headers from `pdb.exe header` compile under VC8 when only their `// needs:` types are supplied (`TGame`,
  `ICharacter`, `physics::TPhantom`, `scripting::TSequence`, and three that forward-declare class templates);
- a unit built from the generated `TArchive` and `TArchiveReadFile` emits retail's vtable (overload order);
- `skeleton` gives the known unit paths and places `GetThreadPathBuffer`;
- a static string-pointer table matches retail, and replacing one entry with a different pooled string fails;
- a unique anonymous-namespace symbol pairs with retail in both directions, with ambiguity checks on both
  sides. `match` finds the hash-table constructor in `StdStringManage`, and `vtables` checks the table and slots.
- `match` and `sweep --replace-unit-flags` compile `StdFilePC` with the path case retail embeds in its asserts.
- a `--flags` or `--variant` value that Git Bash rewrote stops the tool;
- `rules <file>` counts that file's markers only;
- in a vendored file, a finding on an upstream line is counted and one on an added line is reported; a file whose
  reference is missing is warned about and checked in full; every reference in `config/vendored.tsv` can be read.
- `triage`'s comparer classes hand-written bodies as `FRAME`, `SLOTS`, `OPERAND` and `CALLS`, and `triage` runs on
  one unit and writes its TSV.

The stand-in definitions are in `tools\c\tests\headers`. They are test input, never project source.

## Configuration

- `config/target.tsv` (versioned) is the contract: binary and map names, their SHA-256, image base, module tag,
  compiler flags, and the SHA-256 of the Xbox 360 PDB and map (`x360_pdb_sha256`, `x360_map_sha256`; only
  `doctor` checks those).
- `config/vendored.tsv` (versioned) lists the vendored third-party files with their upstream references
  ("rules", below).
- `config/shaders.tsv` (versioned) is the shader contract: the HLSL compiler and its version string, the compile
  flags, and the shader paks' paths below `game_dir` with their SHA-256 ([shaders](shaders.md)).
- `config/local.tsv` (not versioned; template `config/local.example.tsv`) holds machine paths. A key it leaves
  out falls back to an environment variable, then to a default:
  - `retail_dir`: default `<main checkout>\_extracted\WIN`;
  - `x360_dir`: default `<main checkout>\_extracted\X360` (`Slayer_r.pdb`, `Slayer_r.map`);
  - `vc8_dir`: `%VS80COMNTOOLS%\..\..` when the VS 2005 installer set that variable, else
    `C:\Program Files (x86)\Microsoft Visual Studio 8`;
  - `include_extra` holds extra `INCLUDE` folders, `;`-separated: `%DXSDK_DIR%Include` when the DirectX SDK
    installer set that variable, else none. The renderer units include `d3d9.h`, so it must name a DirectX SDK
    `Include` folder (the June 2010 SDK works; retail imports `d3dx9_38.dll`, the June 2008 SDK's). It must not
    name folders under `build\`: a header there shadows the one in `src\`, and the tree then compiles only in that
    worktree.
  - `game_dir`: an installed copy of the PC game, whose shader paks `shaderpak match` reads; default none.

  A lane worktree without its own `local.tsv` uses the main checkout's.
- `config/local.md` (not versioned, optional): notes about one machine, such as where its Ghidra, emulators or
  other compilers are.

## doctor

```
doctor               every check, one line each
doctor --get <key>   one resolved path: root, main_root, local_tsv, retail_dir, retail_binary, retail_map,
                     x360_dir, x360_pdb, x360_map, vc8_dir, include_extra, orig_root, game_dir
```

Checks that the tools are built in this checkout, git, the retail DLL and map and the X360 PDB and map (present,
and their SHA-256 against `config/target.tsv`), that `cl.exe` in `vc8_dir` reports 14.00.50727.762 and has its
headers, that `include_extra` holds `d3d9.h`, and that `orig_root` (`c:\slayer\PC`) is a junction or can become
one. It also checks the shader inputs: the paks under `game_dir` against `config/shaders.tsv`, and that the shader
compiler loads. Those lines say `absent` for a missing input and never fail the run, since only shader work needs
them. Each line is `ok`, `MISSING`
or `WRONG`, with the path and the fix; the machine paths say where they came
from (`local.tsv`, an environment variable, or the default). Exit status 1 when a check fails. Nothing is
changed. Scripts use `--get` instead of working the paths out themselves (`tests\run.cmd` does).

### Original unit paths

Units under `src` compile at their path below `orig_root` (AGENTS.md, "Original build paths"). When the original build passed a unit to `cl` with
different case, put `// path: <path below src>` on its own line in the first 40 lines, alongside any
`// flags:` directive. For example, `src\Slayer\StdOS\PC\StdFilePC.cpp` uses
`// path: Slayer\StdOS\Pc\StdFilePC.cpp`. Use the existing path with backslashes and the original case.
The compiler receives `<orig_root>\<path below src>` with that spelling. Use an existing blank line to
preserve the source line numbers. This keeps the compile setting with its unit and applies it in every tool
that compiles the unit, including flag sweeps that replace the unit's flags.

A unit's `// flags:` follow the contract `cflags`. A token written `-/<option>` removes that option from the contract
for the unit instead, for an option no later `cl` flag switches off: `GameNetDebugClient.cpp` uses `-/arch:SSE2`,
because retail built it with x87 floating point.

The include search order is `include\`, then the original directories of `include_dirs` (`config/target.tsv`, in
their original spelling), then the unit's own folder. An angle include of a header that sits in one of the
original directories is therefore found through it, as in the original build, and its `__FILE__` carries that
spelling: `<TProperty.h>` from `Slayer\Standard\TPropertySystem.cpp` is `c:\slayer\pc\slayer\standard\TProperty.h`.

The original projects did not all spell their include directories alike: retail's `__FILE__` strings name
`Slayer\Standard` headers as `c:\slayer\pc\slayer\standard\`, `c:\slayer\PC\Slayer\Standard\`,
`c:\slayer\PC\Slayer\standard\` and `c:\slayer\PC\slayer\standard\` (VC8 resolves `..` in `__FILE__`, so a relative
include cannot give these). A unit names its own project's directories with `// include: <directory>` lines in its
first 40 lines (on blank lines, to keep the layout), searched before `include_dirs`; the header is then included by
name (`#include "StdHashMulti.h"` with `// include: c:\slayer\PC\Slayer\Standard` in the StdAudio and Engine units).

## match

```
match <src\...cpp>... | --all   [--diff <name-substring|0xVA>] [--summary] [--fresh] [--flags="..."]
```

Compiles each unit with VC8 into `build\match\`, then compares every `FUNCTION` and `STUB` function annotated in
the unit. It also compares header-annotated functions that the map assigns to the unit's object. One line per
function:

```
MATCH   10212860   13/13   100.0% ?FullFrameHasElapsed@TGO@@SA_NXZ
DIFF    102114c0   63/65    72.3% ?Interface_GetGameName@TGO@@SAPBDXZ
        unresolved external ?sm_pGCoreInterface@TGCoreInterface@@2PAU1@A at +0x1d; ...
```

The columns are: status, VA, our and retail length, score, and the decorated name.
- Our length has its alignment padding stripped. The retail length is the map gap: an upper bound, because
  statics are not in the map.
- The score is navigation only.
- The notes name each problem:
  - a relocation that resolves nowhere (usually a mangling difference: access, `const`, calling convention);
  - an absolute address where retail has none, or the reverse;
  - a referent whose bytes differ;
  - retail continuing past our end.
- `--diff` prints only the selected function: its line, its notes, then ours and retail side by side, with `|` on
  differing rows. The other functions' lines and the totals line are left out. A name substring that several
  functions contain selects them all.
- `[map owner: X.obj]` means the function is annotated in a unit whose object is not the map's owner.

Exit status: 1 when a unit fails to compile (its log is printed) or when `--diff` selects no function, else 0.

**Concurrent runs.** `match`, `sweep`, `vtables`, `layout` and `report` compile in `build\<tool>\run-<pid>` and
rename the object and log onto the usual names when done, so several runs on one checkout don't collide. A killed
run's folder is removed by the next run. Runs on different checkouts don't wait for each other either. Only `gate`
does: it builds into `build\gate` under the junction lock (AGENTS.md, "Original build paths"). `match`, `vtables` and
`gate` compile their units on every processor. `match` and `vtables` also reuse an earlier run's object while the
unit, every file it included and the flags are unchanged. `match --fresh` compiles everything (needed only when a new
header now hides one found in a later include directory). Compiler logs name files by their paths in the checkout.

**File-static functions.** The map lists no statics, so a static is claimed with its name after the VA:
`// FUNCTION: SHH 0x10099080 static STD_UNIQUEID_MD4::Permute` (or `STUB`). The name is the decorated name, the
qualified name, or its last components; it must select exactly one function of the unit (a bare `Permute` in
`StdSimple.cpp` is ambiguous and reported `MISSING`). The VA must not be a map symbol, must be 16-byte aligned
code, and must fall on a function boundary when the functions after the preceding map symbol are walked;
otherwise the marker is refused. Such lines are tagged `[static]`. `match`, `gate`, `sweep` and `report` compare
them and `rules` counts them; references to a placed static resolve to its VA.

**Flags from Git Bash.** Git Bash rewrites an argument that starts with `/` into a path, so `--flags="/Oi"` reaches
the tool as `--flags=C:/Program Files/Git/Oi`. `match`, `sweep`, `layout` and `vtables` stop with exit status 2
when a `--flags` or `--variant` value starts with a drive path. Set `MSYS_NO_PATHCONV=1` for the command
(`MSYS_NO_PATHCONV=1 build/tools/match.exe src/... --flags="/Oi"`), or run it from cmd or PowerShell.

**How relocations are resolved:**
1. By name, through the map: functions, globals, `??_C@` strings, `__real@` constants, `__imp_` thunks. A function is reached through its incremental-linking thunk (AGENTS.md, "Incremental linking"), as retail does.
2. Inside the function: labels and jump tables.
3. By content, for unmapped statics: the retail operand places the object. Its extent comes from the next COFF
   object symbol in the section or the section end. The whole extent must fit before the next retail map symbol
   and within the retail section's backed bytes. Ordinary bytes must agree, and each relocation is resolved by
   these same rules. This also covers VC8's exception handler thunks and their `.xdata$x` records, including
   filter and handler labels inside the function. An EH funclet's reference to uninitialised storage can use
   the parent function's operands to verify the address. A visited set tracks object addresses through cycles. One
   traversal can check up to 32 levels, 4,096 objects and 1 MiB of content.
   A pointer in initialised data to a static in uninitialised storage (`.data` to `.bss`, owner ruling 2026-12-11)
   has no bytes to compare. It passes only when the object's functions that the map names in the compared
   function's object, whose bytes equal retail's outside relocations and that address the same symbol, place it
   where the pointer does: at least one, all agreeing, at the pointer's own offset.

**Anonymous namespaces.** `match`, `gate`, `sweep`, `report` and `vtables` try exact decorated names first.
When VC8 emits a different `?A0x<hex>@` namespace tag, lookup may ignore the tag's hex digits. Every other
part of the decorated name must agree, the map entry must belong to the unit's object, and each side
must have a unique candidate. The same rule applies to function definitions, relocation targets and vtables.

Every `DIR32` site must also be a HIGHLOW base relocation in retail, and every retail base relocation inside the
function or content-checked object must be one of ours.

Direct references to unmapped ordinary code or uninitialised storage still count as unverified. For compatibility,
a direct reference to a differently named pooled string can still pass on the old 16-byte prefix check and is
counted as unverified. A string reached through an object must resolve by name or agree over its full extent.

**Build stamps.** `config/stamp-masks.tsv` lists, by VA and decorated name, the functions whose `__DATE__` and
`__TIME__` referents compare by shape (owner ruling 2026-12-11). In a listed function, a direct reference to a string
literal whose bytes differ from retail's passes when retail's is a pooled string the map lists, of the same length,
and both are `Mmm dd yyyy` or both `hh:mm:ss`; it counts as unverified. A row whose name is not the map's at its VA
stops the tool.

## gate

```
gate [--allow-dirty]
```

The byte gate (AGENTS.md, "The byte gate"):
- refuses a dirty `src`/`include`/`config`/`tools`;
- rebuilds every unit into a fresh `build\gate`;
- splices every `FUNCTION`-claimed function's expected bytes into a copy of the DLL;
- compares the SHA-256 with the contract.

It is red on a compile error, a claimed function that is missing, a VA claimed twice, a failed referent or extent
check, or a hash mismatch (with the functions whose spliced bytes differ). On success it prints:

```
GATE OK: <n> functions from source (<p> of them MATCH-PENDING), <bytes> bytes; game code <N> functions, <B> bytes (<x>% of bytes)
```

## rules

```
rules [files...] [--advisory] [--upstream]
```

[match] findings make the function they fall under (the nearest marker above) MATCH-PENDING:
- R1: a type defined in two files. Only types at file or namespace scope count, keyed by their namespace path (`xml::TSaxParser` is not `::TSaxParser`); a type in an anonymous namespace belongs to its file, and one nested in a class or local to a function (the original's `struct TInline` helpers) to that scope;
- R2: an `extern` variable in a unit, or declared in two headers;
- R4: offset casts on `this` or `(char*)p + N`;
- R17: `volatile` (unless the line says `// hardware`, or `// volatile: <evidence>` for a member the X360 PDB records as volatile), `#pragma optimize`;
- R18: `__asm`, `_emit`.

`--advisory` adds R7, placeholder names. The tool prints the claimed, MATCH-PENDING and rule-clean counts, and
exits 1 on any [match] finding. R13 (real vtables) is checked by `vtables` (below), which compiles units; `rules` does not run it.

With files (repo-relative, or absolute under the checkout), the findings and every count of the totals line cover
those files' markers only, and the exit status follows the findings printed. The whole tree is still read, because
R1 and R2 compare across files.

**Vendored files: only our changes are checked** (owner ruling 2026-11-28). `config/vendored.tsv` (versioned) lists
each vendored third-party file with its upstream reference:

```
src_path	reference
src\Slayer\Standard\compression\minilzo.cpp	ref\lzo-2.02\minilzo\minilzo.c
src\Slayer\StdAudio\Lib\Common\tremorlowmem\codebook.c	git:ref\tremor@a2e192f:codebook.c
```

- `reference` is a file below the **main** checkout, or `git:<repository below the main checkout>@<revision>:<path
  in the repository>`, which is read with `git show`. `ref\` is not versioned and exists only in the main checkout;
  a lane worktree finds it through the git common directory, as it finds `_extracted`.
- A listed file is checked like any other. Then it is compared with its reference line by line (a longest common
  subsequence; trailing whitespace is ignored, so CRLF and LF compare equal). A finding on a line that upstream has
  unchanged is not reported and flags no function. A finding on a changed or added line is reported in full: those
  lines are the studio's, such as the allocator routing and the MSVC casts.
- The totals line counts what was left out: `rules: 0 [match] finding(s), 0 advisory (1 in unmodified upstream
  text); ...`. `report` prints the same count.
- **Fail safe.** When a reference is missing, cannot be read, or differs too much to compare, nothing is left out:
  every finding of the file is reported, and a `warning:` line names the file and the reference.
- A reference is read only when its file has a finding. `--upstream` reads them all, so every unusable one is
  warned about, and also lists the findings left out, marked `[upstream]`.

## index

```
index summary | objs [--all] | obj <X.obj> | addr 0x<VA> | find <text> | gaps [<X.obj>]
```

The function table from the map:
- `summary`: game and library totals;
- `objs`: per object, its function count, bytes, `framed%` (the share of functions with a `push ebp; mov ebp,esp` prologue; a low value marks an optimised object) and first VA, in address order (game objects only unless
  `--all`);
- `obj`: one object's functions with their extents;
- `addr`: the symbols at or below a VA;
- `find`: a substring search over decorated names;
- `gaps`: the functions the map does not list (file statics), with VA and length, found by walking the code after
  each map symbol; for one object or the whole image.

## skeleton

```
skeleton <X.obj> [--write]
```

A line-faithful starting point for one unit, from the PC map, `Slayer_r.map` and `Slayer_r.pdb` (`x360_dir`,
default `<main checkout>\_extracted\X360`).

**Pairing.** Each PC function of the object is paired with its X360 procedure by decorated name. The tool tries:
- the identical name;
- `thiscall` `E` changed to `cdecl` `A` after the access and cv codes;
- `stdcall`/`fastcall` free functions changed to `cdecl`;
- a PC-virtual `SlayEd_` method paired with the X360 non-virtual method of the same class and name (the evidence
  file says `(X360 non-virtual)`). Those with no X360 method in the class are appended after the placed functions.

**Path.** The unit path is the X360 module's primary source path (the file most of the unit's procedures are in),
below `src`: `c:\slayer\main\srccore\gcore\gobjects\imaptrigger.cpp` becomes
`src\SrcCore\GCore\GObjects\IMapTrigger.cpp`. The file is named after the PC object, as the map spells it.

When the retail DLL embeds a unit path whose file has the object's name, that path's directory is used instead of
the X360 one. It places the PC-only units: `WinMain.obj` goes to `src\Slayer\Engine\EShellOS\Windows\WinMain.cpp`,
though its functions pair with `eshellos\xbox360\xmain.cpp`. An object with neither goes to `src\_unplaced\`.

The PDB records source paths in lowercase, so each directory's case comes from the first of:
1. the retail DLL's embedded `__FILE__` strings (`lib/origpath.h`), about 650 distinct paths under `orig_root`. A
   directory takes the spelling of the units below it (`c:\slayer\PC\SrcCore\GCore\GObjects\AI.cpp`: the path `cl`
   was given), then of headers found beside a unit, then of the lowercase `c:\slayer\pc\...` paths, which are
   include-directory spellings. Where the units disagree (`GObjects` in 114 unit paths, `gobjects` in one) the
   majority wins;
2. the X360 module path, for the leading directories it shares with the source path
   (`c:\slayer\main\Slayer\Standard\_Release_Xbox 360\minilzo.obj` gives `Slayer\Standard`);
3. the PDB's own spelling (`compression`, `tremorlowmem`).

The evidence file says which rule gave each directory, and prints the unit's own `__FILE__` when retail embeds it.
- A directory has one spelling, the majority's. Three units were given to `cl` in another one
  (`GCore\gobjects\IInteractiveMesh.cpp`, `platform_specific\DX9\RndMoviePlayer_DX9.cpp`, `StdOS\Pc\StdFilePC.cpp`);
  the evidence file says so with a `NOTE`. Use the recorded spelling in a `// path:` directive when the
  compiler needs to reproduce it in assertions.
- A `note:` line on stdout says when the checkout already has the path in another case: a directory has one
  spelling on disk, which the compile driver uses by default.

**Layout.** It follows the PDB's lines, Allman style (AGENTS.md, "layout"):
- the definition line goes on the line above the function's first line record, with a trailing
  `// STUB: SHH 0x<VA>`;
- `{` goes on the first record;
- `// statement` goes on each recorded statement line;
- `}` goes on the last record.

The closing brace of a function that ends in `return` can be one line later than the last record; the evidence
file says which functions that may affect.

**Shared lines:**
- **Template members.** Instances of one template member defined in the unit
  (`TDataCache<TCharacterLoadInfo>::OnMapUnload`, `TDataCache<TCharacterBoneInfo>::OnMapUnload`) share their lines.
  They are written as one definition carrying every instance's marker, and the evidence file says to make it a
  template definition.
- **Macros.** Other functions whose line ranges overlap come from one macro invocation, such as a script class's
  `GetClassScriptDef`, `GetScriptDef`, `GetScriptSize`, `GetScriptName` and `GetSingleton` on one line. They are
  written as a single `// macro expansion ...` line carrying every marker. Replace that comment with the macro
  call.

**File-static functions.** The PC map lists no statics, but they are real code. Every `S_LPROC32` procedure of the
X360 module that has lines in the unit's source and no PC function paired with it (`GetThreadPathBuffer` in
`StdFileName`, Tremor's `_fetch_buffer`) is placed on its lines like the others, with `static` and a trailing
`// static: not in the PC map` in place of a marker. To claim one, find its VA with `index gaps <X.obj>` and
write a static marker ("match", "File-static functions"). The evidence file lists each under `STATIC`, with its X360 address and size. The compiler's own local
procedures (`` `dynamic initializer for 'x'' ``) are not placed; the evidence file lists them under `GENERATED`
with the lines of the definition they run.

**Compiler-generated functions:** deleting destructors (`??_G`, `??_E`), dynamic initialisers and atexit
destructors (`??__E`, `??__F`), vector iterators, EH funclets, and implicit constructors, destructors and
`operator=` with no PDB lines. They get marker-only lines at the end of the unit. They need no source: they match
once the declarations that produce them are right.

**Not placed on lines:**
- Functions with no PDB lines, or no X360 counterpart, are appended in map order. For example, `TXString`
  exists only in the PC build.
- Functions whose X360 source is a header (inline methods, templates) are left out of the unit and listed in the
  evidence file. Their markers belong in that header.

**Output:**
- `build\skeleton\<X>.cpp`, the unit;
- `build\skeleton\<X>.evidence.txt`: per function, the PC VA and decorated name, the X360 declaration and
  definition, the source file and line range, parameters and locals with their types, the line table, and
  every collision or order inversion;
- `--write` copies the unit to its `src\` path, and never overwrites an existing file.

The summary line counts:
- functions placed on lines, appended, header-owned and unpaired;
- file-static procedures placed without a marker;
- line collisions (two things wanted the same line; both are kept on it);
- order inversions (map order and line order disagree);
- procedures from another X360 module.

## seqgen

```
seqgen <X.obj> [--write]
```

A draft unit for a script-sequence object (`SHV_*_Seq*.obj`, the `seq_<name>_namespace::seq_<name>` classes of
`GScript_SilentHill`), written with the `SCRIPT_SEQUENCE` macros of `SrcCore\GScriptCore\Scripting.h` and decoded
from the retail code. Run `skeleton <X.obj>` first: seqgen reads its evidence file for the X360 line records and
lays each sequence out on them.

Per sequence it decodes:

| function | what it reads |
|---|---|
| constructor | the owner class (the `TTypeInfoPrim` name string), the index global and the sequence name |
| `Init` | `m_defaultCategory.Set(<category>)` (names from `Scripting.h` and `SHV_SequenceCategories.h`), `m_ScriptBinds.Add(TString("..."))`, and stores to `m_animName`, `m_speed` and the other `TSequence` members up to `m_stylePoseCounts`; with or without an exception frame |
| `InitEvents` | the events in order: `TDummyCondition`, `TAnimEventCondition`, `TFrameRangeCondition`, `TJumpCondition` and `TLengthModCondition` |
| functors | an empty body; direct calls on `c` or `s` with constant `int`, `bool`, `float` and string arguments and sequence indices; stores of constants to `c`'s members (`c.bSawMotorIsOn = false;`, `c.IV.PackTweenOut = true;`), `c`'s 4-byte members passed to an `int` or `unsigned int` parameter, virtual calls on `c` (the method read from the owner class's retail vtable at the called slot), and `if (<bool call>)` or `if (!<bool call>)` around any of these, nested up to four deep (no `else`) |
| `InternalTick` | the macro's body, then the tick's own statements under the same rule as the functors (between `SCRIPT_SEQUENCE_TICK` and `SCRIPT_SEQUENCE_INSTANCE`) |

Every function is written as a `STUB`: match the unit, then promote what matches. What seqgen cannot decode is a
`STUB` with a `// seqgen: <reason>` note:
- a functor it cannot read gets an empty body, so the unit still compiles and `InitEvents` can still match;
- a sequence whose constructor or events it cannot read is written as marker lines only;
- a sequence with no X360 line records is appended after the others, laid out compactly.

The output is `build\seqgen\<X>.cpp`; `--write` also copies it to
`src\SrcSilentHill\GScript_SilentHill\<X>.cpp`, never over an existing file. It prints a line per sequence with
what it left open, and a `needs:` line per method the functors call, so missing declarations can be added to the
character headers before the first compile, and an `index:` line per sequence index they pass (each needs its
`extern` in `AutoGenCharSeq.h`). The include is `SHV_<Character>Character.h`, plus `SHV_SequenceCategories.h` and
`AutoGenCharSeq.h` when they are needed.

Member stores need the owner class's PC member offsets, which differ from the X360 build's. seqgen takes the
members' names and types from the X360 PDB (the class, its bases, and one level into members of struct type such
as `IV`) and measures their offsets in our header with a probe (`lib/probe.h`). The table is cached in
`build\seqgen\members_<class>.tsv` (offset, kind `b`/`i`/`f`, name); delete it after changing the character's
header. Members are named only for sequences whose owner is the object's first owner class.

## harvest

```
harvest [--all] [--top N]
harvest <X.obj> [--write]
```

Template instances that already match at another instance, gathered into their own objects' units. A template
body is one member of one template, with the instance's own arguments written as `T` and every template argument
list emptied (`TArray<>::SetLength(int,T const &)`). When one instance of a body is claimed, the others differ only
in their arguments: they match once their object's unit emits them with the same arguments.

With no object it ranks the objects by such instances that no marker names yet: how many there are, how many it
can declare from src, and whether the object has a unit. With an object it writes the block that emits them:
- the headers and declarations the arguments need. A type the instance uses only through a pointer or reference
  gets a forward declaration, in its namespace (`namespace _UI { struct TUIFont; }`); a nested one needs its outer
  class's header. Every other type needs the header in src that defines it. The templates' own bodies come from
  their headers (`StdDynArray.hpp` for `TArray` and `ClearAndDelete`);
- a `STUB` marker per instance;
- an explicit instantiation per instance, so the unit emits what retail's object emitted:
  `template TArray<TWeaponProjectile*>::TArray();`. Deleting destructors have no line of their own: they come
  with the class's vtable, which the constructor or destructor brings. They are kept only when one of those is in
  the block.

An instance it cannot declare is left out and listed with the reason (`TProjectileManager: no header in src
defines it`). The block goes to `build\harvest\<X>.cpp`. With `--write`, an object with no unit gets one at the
path `skeleton` gives it, holding only the block; it is never written over an existing file. For an object that
has a unit, paste the block into it. Then match the unit and promote what matches. When the rest of the unit is
reconstructed, its own code emits most of these instances, and their explicit instantiations can go.

## Markers on the definition line

`match`, `gate` and `rules` accept a marker either on its own line or as a trailing comment on the definition line
(`unsigned int TGO::GetSceneVersion() // FUNCTION: SHH 0x102115c0`). The trailing form adds no line, so it keeps a
line-faithful file aligned with the PDB.

## disasm

```
disasm <0xVA|decorated-name> [--size 0xN]
disasm --xref <0xVA|decorated-name>
```

Retail disassembly (capstone) with map names on branch and memory targets. `--xref` sweeps every game function
for references to an address.

## shaderpak

```
shaderpak list <pak|game folder>... [--match <text>]
shaderpak extract <pak|game folder>... [--match <text>] [--out <dir>] [--raw]
shaderpak disasm <file>...
shaderpak match [<file.hlsl>...] [--summary] [--diff <text> [--low]] [--out <dir>]
```

The game's shaders, a match target of their own ([shaders](shaders.md)). They ship only as compiled Direct3D 9
bytecode in `Engine\pak\pc\SHADERS.PAK` and `SHADERSL.PAK` (the low-quality set, used when `LowQualityShaders` is
on). A game folder argument stands for the `SHADERS*.PAK` files under it.
- `list`: one row per shader: index, shader model, bytes, name. A `!` marks bytecode whose type disagrees with its
  entry.
- `extract`: writes each shader as `<name>.pso` or `<name>.vso`, the names the engine reads in loose-file mode
  (`TRndShaderLib::LoadPixelShaderIntoSlot`), its disassembly as `<name>.asm` (unless `--raw`), and an `index.tsv`
  (name, type, model, bytes, pak offset, compiler). The output goes to `build\shaders\<pak name>\`, or under
  `--out`. Extracted shaders are game data: they stay in the ignored `build\`.
- `disasm`: disassembles compiled shader files, for example one rebuilt with `fxc` to compare with the original.
- `match`: compiles each entry point that the HLSL under `shaders\` marks (`// SHADER:`, or `// SHADER-STUB:` for
  a parked one) with the compiler of `config/shaders.tsv`, and compares it with both paks under `game_dir`. One
  line per shader (`MATCH`, `DIFF` with the first differing byte, `MISSING`, `ERROR`), then the totals.
  `--summary` prints only a claimed shader that does not match both paks and a parked one that matches
  `SHADERS.PAK`; `--diff <text>` prints the two disassemblies of the first marked shader whose name contains the
  text (with `--low`, our low-quality build against `SHADERSL.PAK`'s); `--out <dir>` writes every shader it
  compiled as `<dir>\<name>.pso` or `.vso`, the low-quality build under `<dir>\low`. Files named on the command
  line replace the whole tree. Exit status 1 when a claimed shader does not match both paks (`SHADERSL.PAK` only
  when `config/shaders.tsv` names its `low_defines`).

The disassembler is `D3DDisassemble` from `d3dcompiler_47.dll` (Windows 10 and later), loaded at run time. It
reads shader model 3.0 and prints each shader's constant table (parameter names, types and registers). No other
debug information survives: each pak holds 885 shaders (681 `ps_3_0`, 204 `vs_3_0`), all built by "Microsoft (R)
HLSL Shader Compiler 9.23.949.2378". A name is the HLSL file and the entry point joined by `_`
(`M_BRDF_PS_030`, `BFX_Bloom_VS_Program`); 59 files account for the 885 names.

**Pak format** (`TRndShaderPak::Open`): a 16-byte header (`PAK_`, version 1, entry count, 0), one 76-byte entry
per shader (name[64], file position, size, type: 0 pixel, 1 vertex), then the shaders.

## triage

```
triage --all | <src\...cpp>...  [--tsv <file>] [--top N]
       [--missing-inlines] [--over-inlined] [--deltas] [--operands]
```

Why the written functions that do not match differ from retail, and which shared causes (a header, an inline
body) block the most of them. Units are compiled as `match` compiles them, into `build\match` with the same object
reuse, so after a `match` run nothing is compiled again; `--all` takes a few seconds then. Nothing is changed.

Every `STUB` (and `FUNCTION`) marker that is not MATCH becomes one row. A function with a body is compared with
retail instruction by instruction (`lib/funcdiff.h`):
- both sides are decoded with capstone and normalised: the instruction that allocates the frame (`sub esp,N`,
  `push ecx`, a stack probe) and `mov esp,ebp` are left out; a local's offset (`[ebp-N]`, or `[esp+N]` in an
  aligned or unframed function), branch distances and relocated addresses do not count;
- call and data targets are compared by the retail address they resolve to: ours through the object's relocations
  and the map (as `match` names them), retail's through the operand and the incremental-linking thunks. Unnamed
  static data and EH records on our side agree with any address;
- the two sequences are aligned by a weighted longest common subsequence (equal instructions, then the same shape
  with another value, then the same shape with other registers), so a difference early on does not hide the calls
  one side makes later.

The class:

| class | meaning |
|---|---|
| `FRAME` | the instructions agree; only the frame size differs (the detail gives retail's extra bytes, and whether locals move) |
| `SLOTS` | the instructions and the frame size agree; locals sit at other offsets (the X360 debug build's local names are in the TSV) |
| `OPERAND` | the same instructions; a member offset, an immediate or a referent differs (the first one is named) |
| `CALLS` | the first difference that is more than a value is a call only one side makes (every such call is listed) |
| `SHAPE` | anything else: the first differing instruction and the share of instructions that align |
| `SAME` | no instruction differs: a call or jump goes through another thunk of the same function, or a referent or funclet differs (`match --diff`) |
| `EMPTY` | the STUB's body is a placeholder: at most 12 instructions where retail has three times as many |
| `MISSING` | a marker without an emitted body |

Without a ranking option it prints the rows (`--top`, default 40), closest first, and a line of counts per class.
`--tsv` writes every row: VA, size, unit, name, class, both frames, aligned and total instructions, detail, cause
(below), the calls only retail makes, those only ours makes, the COMDAT functions our object calls without a body,
and for `FRAME` and `SLOTS` the locals the X360 debug build records.

**Why a frame differs.** Under `/Od /Ob1` VC8 reserves an inline function's locals in its caller's frame even
when it declines to expand the call ([compiler.md](compiler.md)). A declined call reserves the callee's retail
frame less its own spill of `this`. So a caller's frame is right only when each inline callee has, in its object,
the frame retail's copy has. The rankings use this:
- a callee is a *COMDAT* function: the map flags it `f i` (an inline function, or a template instance);
- its *state* in an object: a body with retail's frame, a body with another frame, no body (declared only), or not
  comparable (the linked copy or ours was built optimised);
- matching `/Od` functions that call a callee in the same state are evidence against it, and are printed as `ok`.

**`--missing-inlines`**: the retail COMDAT functions our objects call with no body behind them, ranked by the
differing functions that call them directly (`funcs`, with `FRAME`+`SLOTS` among them), those that reach them
through one of our own inline functions (`via`), against `ok`. `reserve` is what a declined call reserves (-1:
retail's copy is optimised). Under each: the symbol, where its marker is (`file:line` and `M` matching, `D`
differing, `-` no body), and its *home*: the file and line of the X360 copy (`Slayer_d.pdb`, whose debug build has
a copy of every inline function, else `Slayer_r.pdb`), as our file of that name when there is one.

**`--over-inlined`**: calls only retail makes (ours expands the function or lacks the code), with how our object
has the function, and calls only ours makes, with how retail's map has it (`f i`, `f`, or `absent`: never out of
line, so inline everywhere). Rows less than half aligned are left out.

**`--deltas`**, for `FRAME` (and `SLOTS`) functions:
1. the deepest callee, following inline callees down, whose frame is wrong in our object or that has no body there.
   Fixing it fixes the functions above it (`sole`: those that depend on it alone);
2. a callee whose reservation is exactly a function's whole difference: `+` retail reserves it and ours does not
   (declare it `inline`, or give it the body retail has), `-` the reverse. Ranked by functions explained against
   `ok`, counted over every instance of a template member;
3. the rest, by function (a template member's instances together) and difference.
The TSV's `cause` column names the callee a function was put under.

**`--operands`**: value differences of well-aligned rows (`OPERAND`, or at least 90% aligned), grouped by what the
base register holds and the two values: a class (`this`, a parameter or a return value of that type),
`X->+0x1c` (a member's pointee), a global, `parameter`, `number`, `call`, or `referent` (a string or global; a
`__FILE__` string whose case differs is an include directory's spelling).

The rankings are leads, not proof: confirm a change with `match` on the units that include the header, and keep it
only when nothing claimed breaks.

## sweep

```
sweep <src\...cpp>... | --all  --variant "<flags>" [--variant "<flags>"]...
      [--replace-unit-flags] [--per-function] [-j N]
```

A compiler-flag sweep: which flags was a unit built with? Every unit is compiled once per `--variant` into
`build\sweep\<variant-index>\`, and every `FUNCTION` and `STUB` function is compared as `match` does. Compiles run
in parallel (`-j`, default the number of logical processors).

- A variant's flags come last on the command line: after the contract `cflags` and after the unit's own
  `// flags:` line. Where they conflict the variant wins (`cl` warns D9025 in the log), but a composite such as
  `/O2` followed by `/O1` leaves part of the first in force. `--replace-unit-flags` drops the unit's line for the
  sweep, so each variant stands alone on the contract flags.
- An empty variant is the baseline: `--variant=` (or `--variant ""` where the shell passes an empty argument).
- A unit path is repo-relative, so a scratch unit works too: `sweep build\scratch\Pilot.cpp --variant /O2`.

One row per variant:

```
sweep: 1 unit(s), 2 function(s), 4 variant(s), 4 compile(s) on 24 thread(s), 0.1 s; unit flags kept
  #   exact   >=90%     mean  failed  flags
  0       0       0    9.72%       0  (none)
  1       2       2  100.00%       0  /O2
  2       2       2  100.00%       0  /Ox
  3       0       0   19.23%       0  /O1
```

- `exact`: functions that are MATCH;
- `>=90%`: functions at or above 90%, the exact ones included;
- `mean`: the mean score over every annotated function; a function of a unit that failed to compile scores 0;
- `failed`: units that failed to compile. Each is named below the table with its log.

`--per-function` then lists, for each variant after the first, the functions whose MATCH status differs from
variant 0, with both scores:

```
variant 1 (/O2) against variant 0 ((none)): gains 2, loses 0
  gain  1009c2c0  16.7% -> 100.0% ?Empty@TString@@QAEXXZ (build\scratch\StdStringPilot.cpp)
```

Exit status: 0; 2 on a usage error. A sweep result is evidence for a `// flags:` line or a contract change, not a
match: the gate decides.

## report

```
report [--write] [-j N]
report --kinds [--top N]
report --objdiff <report.json>
```

The project's two numbers (AGENTS.md, "Objective and scores"), from one run: every unit is built into a fresh
`build\report` and compared as `match --all` does, in parallel, and the rule checker runs over every unit and
header.

- **matched under the rules**: `FUNCTION`-claimed functions that are MATCH, have no [match] finding and no
  `// MATCH-PENDING:` marker;
- **bytes matched**: every `FUNCTION`-claimed function that is MATCH, with the byte count.

It prints a row per unit and the totals:

```
unit                        claimed  matched  pending    stubs  stub-ok
src\Standard\StdString.cpp        4        2        1        0        0
all                               4        2        1        0        0
claimed, not matching: DIFF    0x1009aee0   0.0% ?Length@TString@@QBEHXZ (src\Standard\StdString.cpp:18)

rules: 1 [match] finding(s) (rules.exe lists them)
matched under the rules: 1 functions, 26 bytes (0.000% of game code)
bytes matched:           2 functions, 48 bytes (0.000% of game code)
claimed: 4 (1 MATCH-PENDING among the matched, 2 not matching); game code 76516 functions, 14103613 bytes
stubs: 0 (MATCH 0, DIFF 0, MISSING 0, ERROR 0)
```

- `claimed`: `FUNCTION` markers; `matched`: those that are MATCH; `pending`: the matched ones that are
  MATCH-PENDING, by marker or by a [match] finding; `stubs` and `stub-ok`: `STUB` markers and those that are MATCH.
- A claimed function that is not MATCH is named: the gate would be red on it.
- The numbers come from the comparator. They are banked only by `gate.exe` on a committed tree.

Then the ledger: its row counts, the lost matches and the regressions (below). `--write` saves it. Exit status: 1
when a unit fails to compile, else 0.

### report --objdiff

```
report --objdiff <report.json>
```

The progress as an objdiff report (objdiff's `report.proto`, version 2, written as JSON with the proto's field
names and 64-bit counts as strings, as objdiff writes them), for the progress sites that read objdiff reports. It
builds nothing: the game functions and their sizes come from the map, their state from `config/ledger.tsv`, so run
`report --write` first.

- One unit per game object, named after its unit's path without `src/` and the extension
  (`SrcSilentHill/GScript_SilentHill/SHV_Alex_SeqIMS`), or `unbuilt/<object>` when it has no unit yet. A unit's
  `metadata` gives its `source_path` and `complete` (every function matched).
- A function is matched when it is claimed (`FUNCTION`) and its bytes match (`MATCH` or `PENDING`); its
  `fuzzy_match_percent` is 100, else its current score, else 0. Functions are listed for built units only; an unbuilt
  unit carries its totals.
- Sizes are map extents, and file statics (not in the map) are not counted, so the figures differ slightly from the
  gate's.
- There is no data measure (`total_data` 0).

`progress/report.json` is this report, committed; `.github/workflows/progress.yml` hands it to decmp.dev and
ByteMatch when it changes (CI cannot build the project). After banking work: `report --write`, then
`report --objdiff progress\report.json`, and commit both files.

### report --kinds

```
report --kinds [--top N]
```

What the game's functions and the claimed ones are made of. It builds nothing: it reads the `FUNCTION` markers,
the retail map and the X360 PDB, and takes about two seconds. Each game function (as the coverage counts them) has
one kind, from its name undecorated by dbghelp:

| kind | what |
|---|---|
| deleting destructors | `` `scalar deleting destructor' `` and `` `vector deleting destructor' `` (`??_G`, `??_E`) |
| implicit constructors, destructors, `operator=` | a special member whose X360 procedures all lack line records: the compiler wrote it |
| thunks | `` `vcall' `` and adjustor thunks |
| dynamic initialisers, atexit destructors | `??__E`, `??__F` (most are file statics and absent from the map) |
| other helpers | vector constructor and destructor iterators, closures |
| script sequences | functions in a `*_namespace` scope: the sequence classes of `GScript_SilentHill` (`seq_<name>_namespace::seq_<name>` and their event functors) |
| template instances | a qualified name with template arguments |
| ordinary | the rest, including members of local classes and special members the X360 build lacks |

The first five are the compiler-generated rows: they have no source of their own and match once the declarations
that produce them are right. A further row counts the template and ordinary functions the type-info and heap
macros stamp out (`GetTypeInfo`, `IsTypeOf`, `GetTypeName`, `GetParentTypeInfo`, `OnHeapReset`, `OnHeapSwitch`,
the script-definition accessors). Bytes are map extents, so they differ a little from the gate's compiled bytes.

Below the table:
- template instances and the distinct bodies they come from (each signature with its template argument lists
  emptied, `TArray<>::At(int)`), claimed and in all;
- claimed markers at game functions, at file statics (which the map does not list, so they are outside the
  function count), and elsewhere;
- the claimed share by functions and by bytes, with and without the compiler-generated rows;
- the `--top` template bodies (default 20; 0 for none) with the most unclaimed bytes: instances, claimed
  instances, unclaimed bytes and the body. One correct definition in a header serves every instance (each still
  needs its types right and its marker in the unit that emits it), so this ranks the headers worth finishing.

## The ledger

`config/ledger.tsv` (versioned) holds one row per annotated function, sorted by VA so that a merge conflicts per
row:

```
va	unit	name	kind	status	current	best	historical	historical_rev	body_hash
```

- `unit`: the unit that compiles the function, with forward slashes; `name`: the decorated name; `kind`:
  `FUNCTION` or `STUB`.
- `status`: `MATCH`, `PENDING` (a claimed function that is MATCH but MATCH-PENDING), `DIFF`, `MISSING`, `ERROR`,
  or `ABSENT` (the function has no marker in this tree any more; `current` and `best` are 0 and the hash is `-`).
- `current`: this run's score. Only MATCH is 100.00; equal bytes with a failed referent or extent check stay at
  99.99 or below.
- `body_hash`: SHA-256 (16 hex digits) of the function's source text, from its marker's line to the next marker's
  line or the end of the file, with the marker comments and all whitespace outside string and character literals
  removed. Re-laying a function out, moving it, or changing `STUB` to `FUNCTION` keeps the hash. The markers of
  one line (a macro, a template's instances) share it. The hash doesn't cover headers or the unit's flags.
- `best`: the best score seen for the current `body_hash`. It starts again when the hash changes.
- `historical`: the best score ever; `historical_rev`: `git rev-parse HEAD` when it was reached. With uncommitted
  changes under `src`, `include` or `config/target.tsv` the stamp is `<rev>+dirty`; a later run on a clean tree
  that reaches the same score replaces it with that commit.

`report` prints two lists from it, with or without `--write`:
- **lost matches**, `historical > best`: an earlier source scored better. Recover it with
  `git show <historical_rev>:<file>`.
- **regressed with the same body**, `best > current`: the same text scored better before, so a header, a flag or
  a declaration changed under it.

Use: commit the source, run `report --write`, commit the ledger; `historical_rev` then names a commit that holds
the source. `gate` refuses a dirty `config`, so commit the ledger before gating. After a merge conflict keep one
row per VA and run `report --write` again; `report` stops on a conflict marker or a VA with two rows.

## layout

```
layout <Class>... --include <header>[,<header>...] [--flags="..."] [--members] [--types] [--bases] [--no-nested]
```

Checks that the headers lay each class out as the X360 `Slayer_r.pdb` records it. Nothing is run: the tool
compiles one probe unit with VC8 and the contract's flags, and reads the object.

A header path is relative to the current directory or to the checkout. Each header's folder is added as an
include directory. A class name is spelled as the PDB spells it (`TGame`, `"TArray<int>"`,
`TString::static_initialization_helper`). The nested classes of a class are checked with it, unless
`--no-nested` is given. `--bases` adds its base classes, and theirs.

```
TGame: differs from the X360 PDB: sizeof 0x1f0, 62 members, 0 bases; 4 differences
    TGame::m_frameCapture_frame ours +0x14 bit 0 width 12 PDB +0x14 (a bitfield only in the header)
    TGame::m_bPendingMapChange not in header, PDB +0x63
    TGame::m_szPendingMapChange ours +0x63 PDB +0x64
    TGame::m_onlyInHeader ours +0xf2, not in the PDB
TArray<int>: matches the X360 PDB: sizeof 0x20, 3 members, 1 bases
    base TArrayManaged: PDB +0x0 size 0x14, first member m_eManagedFlags at +0x4; ours +0x0 size 0x14, first member at +0x4
    vfptr: PDB inherited, 5-slot vtable; ours inherited, 5 slots
classes 2: match 1, differ 1; probe <checkout>\build\layout\probe_TGame.cpp (2 compiles)
```

**The X360 build is evidence, not truth** (AGENTS.md, "name evidence"). A difference is a question to settle with
the PC bytes, not an error in the header. `TVector` is an example: the PDB places `TGame::m_earMatrix` at
`+0x180`, which a header only reproduces when `TVector` is 16-byte aligned. CodeView records no alignment, so
`pdb.exe header` cannot print it; it marks such members `// check alignment` instead ([pdb-tool.md](pdb-tool.md)).

**What is compared**, per class:
- `sizeof`;
- every data member's offset, and for a bitfield its bit position and width;
- members on one side only: `not in header`, or `not in the PDB`;
- each base: its offset, its `sizeof`, and the offset of its first data member reached through the class;
- whether the class introduces a vfptr, and the slot count of its vtable.

The `base` and `vfptr` lines are always printed: they show what the PDB records and what was measured.
- `--members` lists the members that agree too.
- `--types` adds a note for each member whose type is spelled differently (not counted as a difference).
- A `keyword` note says when one side is a `class` and the other a `struct`. That is not layout, but the two
  decorate differently.

**Where our numbers come from.** The probe unit is `build\layout\probe_<Class>.cpp`
(`lib/probe.h`); it is probe-only code, never project source:

```cpp
#include <stddef.h>
#define private public
#define protected public
#include "<header>"
typedef TGame shh_t_0;
extern "C" {
unsigned int shh_size_0_TGame = sizeof(shh_t_0);
unsigned int shh_off_0_3_m_pUI = offsetof(shh_t_0, m_pUI);
shh_t_0 *shh_ptr_0 = 0;
}
```

1. **Constants.** Each initialised global lands in `.data`, and its value is read from the object. (VC8 puts a
   C++ unit's uninitialised globals in `.bss`, not in common symbols, so an array-size probe can't be read
   back.) A value that is not a compile-time constant, such as a member of a virtual base, gets a dynamic
   initialiser and is reported as not checked.
2. **Compile errors.** A probe line that fails is blanked and the unit is compiled again. The first error on the
   line gives the reason: C2039 is `not in header`; an undeclared or incomplete class is `not defined by the
   headers`. An error anywhere else is the headers' own: the tool prints the log and exits 2.
3. **Debug types.** The unit is compiled with `/Z7`, and the pointer globals make the compiler emit each class's
   full type record. The tool reads the object's `.debug$T` with the PDB library. That gives what `offsetof`
   can't: bitfields, the base list, the vtable's slot count, members the PDB lacks, and members that are private
   by default in a `class` (the two `#define`s don't open those). Where both sources give an offset they must
   agree.

**Bit positions** are compared in x86 numbering. PowerPC allocates the bitfields of a storage unit from its top
bit, x86 from bit 0, so the PDB's position is renumbered: `unit bits - position - width`.

Exit status: 0 when every class matches, 1 when a class differs or is not in the PDB, 2 when the headers don't
compile.

**Limits:**
- Alignment and packing are seen only through their effect on offsets and sizes.
- Static members, methods and enumerators are not compared. `vtables` checks virtual functions.
- A class the PDB names with an unspellable name (`<unnamed-tag>`) is skipped.
- A template is checked one instance at a time, by the instance's name.

## vtables

```
vtables <unit>... [--class <Name>] [--slots] [--flags="..."]
vtables --retail <Class>...
```

The mechanical check for rule R13: the vtables a unit emits against retail's. It compiles each unit into
`build\vtables\`, as `match` does, and compares every `??_7` symbol the object defines that the PC map also
lists.

```
OK       ??_7TRTTI@@6B@  115ecc00  5 slots  (src\...\StdRTTI.cpp)
MISMATCH ??_7TRTTI@@6B@  115ecc00  slots ours 5, retail 5; 2 differ  (src\...\StdRTTI.cpp)
    slot   1  !=  ours ?GetParentTypeInfo@TRTTI@@UBE?AUTTypeInfoPrim@@XZ 1008a960  |  retail ?IsTypeOf@TRTTI@@UBE_NUTTypeInfoPrim@@@Z 1008a920
    slot   2  !=  ours ?IsTypeOf@TRTTI@@UBE_NUTTypeInfoPrim@@@Z 1008a920  |  retail ?GetParentTypeInfo@TRTTI@@UBE?AUTTypeInfoPrim@@XZ 1008a960
units 1, vtables 1: OK 0, MISMATCH 1; not in the map 0
```

- `--class` limits the check to one class (`TGO`, `Outer::Inner`, or the decorated class part of a template,
  `?$TArray@H`). A class with several vtables (multiple inheritance, `??_7X@@6BBase@@@`) has all of them
  checked.
- `--slots` prints every slot, not only the differing ones.
- `NOT-IN-MAP` marks a vtable of ours that the map doesn't list: the class or its name is not retail's. It is
  not counted.
- `--retail` prints retail's vtables for a class, one slot per line. Use it with `pdb.exe type` when writing
  the class.

Exit status: 1 when a vtable mismatches or a unit fails to compile, else 0.

**Ours.** A vtable is a COMDAT `.rdata` section. Each slot is four zero bytes with one `DIR32` relocation that
names the function. The table runs from the `??_7` symbol to the end of its section.

**Retail.** The table is the data at the map's VA. Each slot holds the address of a function's
incremental-linking thunk; `pe_thunk_target` gives the function, and the map names it.

**Slot count.** Retail's table ends at the first of:
- the next map symbol;
- a dword that is not a base-relocated pointer into code.

The second rule is the one that usually applies. Of the 6,367 vtables in the map, 311 run up to the next symbol.
The others stop earlier: at the zero padding that incremental linking leaves after a COMDAT, at the `??_R4`
pointer that precedes the next vtable (that pointer has no map symbol of its own), or at static data the map
doesn't list. A table followed directly by unlisted function pointers would be read too long; none is known.

**Slots agree by address.** Our relocation's symbol is looked up in the map, and its VA is compared with the
function retail's slot reaches. Several names at one address therefore agree: identical COMDAT folding, or the
vector deleting destructor `??_E` and the scalar one `??_G`, which share an address in a unit with no vector
delete. A symbol the map doesn't list is a mismatch (`not in the map`): usually a signature that decorates
differently (`const`, access, calling convention).

**RTTI pointer.** With `/GR` the compiler puts a pointer to the RTTI complete object locator (`??_R4`) before
slot 0. Retail has one when the dword before the table is a relocated pointer to a `??_R4` map symbol.
- A `/GR` vtable COMDAT has the selection "pick largest", so a single `/GR` object among those that emit a
  class's vtable gives the linked table its RTTI pointer. The map's object column names the object whose copy
  was linked.
- Ours has one and retail none: `MISMATCH`. No object that emits this vtable was built with `/GR`, so the unit
  was not.
- Retail has one and ours none: a `MISMATCH` when the map names the unit's own object, else only a note.
- In the retail DLL 5,803 of the 5,810 vtables in game objects have no RTTI pointer. The seven that have one
  come from `GameNetDebugClient.obj`, `NetSocket_PC_Xbox.obj` and `NetStream.obj`.
