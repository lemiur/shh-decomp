# Silent Hill: Homecoming matching decompilation: agent guide

Reconstruct the original C++ source of *Silent Hill: Homecoming* (PC, 2008, Double Helix, "Slayer" engine) so that
the original compiler, with the original flags, emits object code identical to the retail game DLL
`g_SilentHill.sgl`, function by function. Correct structure outranks any score: classes, types, ownership,
storage, control flow, calling conventions and referents.

The point is source a reader can understand. Every function must pass the reader test of the `decomp-code-rules`
skill: would a programmer on the original team have typed this? Source that matches through tricks (a
fakematch) is not a match.

The skills `matcher`, `wall-identifier`, `helper-recovery`, `permute`, `orchestrator` and `decomp-code-rules` use
the verbs of the project adapter below. **This file takes precedence over them.**

## Project adapter

Every tool is a C program in `build/tools/`. Build them with `tools\build-tools.cmd` (any x64 MSVC that vswhere
finds, VS 2026 tested; sources in `tools/c`). On a new machine, `tools\setup.cmd` builds them, extracts the inputs
and runs `doctor.exe`, which checks every prerequisite (README, "Setting up a machine"). Usage:
[docs/tools.md](docs/tools.md). A tool works on the checkout of the current directory, or on `SHH_ROOT` when that
is set.

| verb | command (in `build/tools/`) |
|---|---|
| `build`: every unit, every annotated function | `match.exe --all` (`--summary` lists only what is not MATCH) |
| `match <unit>`: the inner loop | `match.exe src\<path>.cpp` |
| `diff <function>` | `match.exe src\<path>.cpp --diff <name-substring or 0xVA>` |
| `report` | `report.exe` (the two numbers, below, per unit; lost matches); `report.exe --write` also updates the ledger `config/ledger.tsv`. Only `gate.exe` banks |
| `gate` | `gate.exe` (committed tree; `--allow-dirty` only to look) |
| `disasm` / `xref` | `disasm.exe 0x<VA>` or `<decorated name>`; `disasm.exe --xref 0x<VA>` |
| `class`: vtable and layout evidence | `pdb.exe <X360 PDB> type <Class>` (members, offsets, virtual slots), `vtables.exe --retail <Class>` (retail's vtable, slot by slot), `disasm` of the constructor |
| `class`: layout check | `layout.exe <Class>... --include <header>[,<header>...]` (the header's sizes, offsets, bases and vtable slot count against the X360 PDB; nothing is run) |
| `class`: vtable check (R13) | `vtables.exe src\<path>.cpp [--class <Name>]` (each vtable the unit emits against retail's: slot count, slot targets, RTTI pointer) |
| function evidence | `pdb.exe <X360 PDB> func <Class::Method>` (signature, parameter and local names, source file, lines) |
| lookup | `index.exe find <text>`, `index.exe obj <X.obj>`, `index.exe addr 0x<VA>`, `index.exe objs` |
| `permute <function>` | none yet |
| `rules [<unit>]` | `rules.exe [files] [--advisory]` (with files, the totals are those files'; vendored files are checked against `config/vendored.tsv`) |
| machine check | `doctor.exe` (inputs and their hashes, VC8, DirectX headers, the `c:\slayer\PC` junction); `doctor.exe --get <key>` prints one resolved path |

The X360 PDB is `Slayer_r.pdb` in `x360_dir`, by default `_extracted\X360` in the main checkout
(`doctor.exe --get x360_pdb` prints it).

### Toolchain

- **Compiler:** Visual C++ 2005 SP1, `cl` 14.00.50727.762, in `vc8_dir` (by default
  `C:\Program Files (x86)\Microsoft Visual Studio 8`; `doctor.exe` checks the version). SP1, not RTM, comes from
  both PC binaries' embedded `Microsoft.VC80.CRT` manifest, `8.0.50727.762`. The Rich header records 1,856 C++
  objects of build 50727; it can't tell RTM from SP1. A sweep that needs the RTM compiler points `vc8_dir` at it.
- **Flags** (`config/target.tsv`, `cflags`): `/Od /Ob1 /Oy /MD /GF /EHsc /GR- /GS- /arch:SSE2`, plus
  `/D WIN32 /D _WINDOWS /D NDEBUG`. The `sweep` of the first three units (`IMapTrigger`, `StdFileName`, `framing`),
  each with its own flag line replaced, gave this evidence:
  - `/Ob1`: `/Od` code expands functions declared `inline` (TString accessors, small constructors, the assert's
    `TErrorString`). `IMapTrigger` matches 28 functions with it and 18 without.
  - `/GS-`: there are no security cookies. `StdFileName` matches 65 with it and 50 without; `IMapTrigger` 28 against
    21.
  - `/arch:SSE2`: float code is scalar SSE2 (`movss`, `cvtss2sd`). `IMapTrigger` matches 28 with it and 22 without.
  - `/Oy`: under `/Od` it changes only the frames that need 16-byte alignment. Retail builds them as `push ebp; mov ebp,esp; and esp,-16` with esp-relative locals, where VC8 without `/Oy` uses `push ebx; mov ebx,esp`. Sweeping all 640 functions with it: +1 (`IGroupEntity::Tick_PreProcess`), -0.
  - The game code is unoptimised: 95.6% of its functions have `/Od` frames that reload `this` from `[ebp-4]`.
    The PDB path is `c:\slayer\PC\_Release\g_SilentHill.pdb`, so the PC port shipped Release with the optimiser
    off.
  - `/GF` shows in the pooled `??_C@` strings, and `/MD` in the MSVCR80 imports.
  - `/GR-`: 5,803 of the 5,810 game vtables have no RTTI locator (`vtables --retail`). Only `NetStream`,
    `NetSocket_PC_Xbox` and `GameNetDebugClient` were built `/GR`, and they carry `// flags: /GR`. `/EHsc` and the
    defines are provisional.
  - `/RTC` is off: no `_RTC_` calls.
  - **Optimised objects.** 43 objects (3,310 functions) were built optimised, most of them the engine's Standard
    library (`StdString`, `StdFile`, `StdMemory`, `StdMath*`, `TProperty*`, `TModulator*`, `MXML`, `WinMain`).
    `index.exe objs` shows them with a low `framed%`. `TString::Empty` matches with `/O2` or `/Ox` and not with
    `/O1` or `/Ob1`, because `*this = ""` inlines `operator=` from later in the unit. These units carry
    `// flags: /O2 /Ob2`. The `/Ob2` is required: an explicit `/Ob1` in the contract wins over `/O2`'s implied
    `/Ob2` whatever the order (`StdFileName` matches 42 with it missing). `/O2` and `/Ox` are not separated yet. Partly framed objects (`StdMathQuat`, 41%) may mix
    inline accessors into an optimised unit; check them per function.
  - **Incremental linking.** `.text` opens with about 92k `jmp` thunks (0x10001005-0x10072000). Every call and
    every function address goes through a function's thunk, and the tools resolve references that way. A name in
    `disasm` output is the function the thunk jumps to.
  - A unit that needs other options says so in a `// flags: ...` line in its first 40 lines. That is a unit-level
    fact to prove, not a lever.
- **Libraries are not game targets:** the CRT, Bink and DirectX code linked from `.lib` files. `index` counts as
  game code only objects linked directly (no `lib:` prefix in the map): 76,516 functions in 1,103 objects,
  14.1 MB.
- **Havok is a separate target** (owner ruling 2026-12-12): the 13 Havok 5.0.0 libraries (`hk*` in the map,
  11,504 functions in 729 objects), scored apart from the game code, as the shaders are. Rebuilt Havok source is
  published like the rest of the reconstructed source; the owner-supplied SDK text in `ref\havok` stays local
  (cite or quote it, never commit a file whole). Its objects are VC8 `/O2` with x87 floating point (no
  `/arch:SSE2`), measured on PC functions that match byte for byte. The evidence is the X360 PDB, whose Havok
  modules keep source paths, line tables, parameters, locals and types. The tools do not score it yet.
- **Inlining:**
  - The `/Od` game code is `/Ob1`, so functions declared `inline` (in-class bodies included) are expanded, and every
    other function stays a call: a call in retail means a function in source, and an expanded body means an
    `inline` helper (`helper-recovery`).
  - The optimised units inline anything they can see (`/Ob2`).
- **Local names reach the bytes.** VC8 `/Od` orders stack locals by their names, so renaming a local moves its
  slot. The PDB's local names are evidence for layout as well as naming, and an invented local name should sort
  where the bytes put it.
- **Overloaded virtuals:** VC8 lays an overload set out in the vtable in reverse declaration order. `pdb.exe header`
  prints each overload group in declaration order, so its slot numbers descend down the page
  (`TArchive::operator<<`); keep that order. Check the result with `vtables`.
- **16-byte alignment:** CodeView records none. `TVector` is `__declspec(align(16))` on PC, so it and every type
  that holds one move the members after them (`TGame::m_earMatrix`). `pdb.exe header` marks such members
  `// check alignment`; settle each with `layout` and the PC bytes.
- **Evidence generators:**
  - `skeleton.exe <X>.obj` writes a unit with every function on its PDB lines, the file-static ones included
    (they carry `// static: not in the PC map` and no marker), at the unit's original path;
  - `pdb.exe <PDB> header <Class>...` writes class declarations with members, offsets, methods and parameter
    names, and the forward declarations they need (class templates and namespaces included). It compiles once
    the types on its `// needs:` line are included. Its gaps are listed in [docs/pdb-tool.md](docs/pdb-tool.md):
    template definitions, inline bodies, default arguments, anonymous unions, alignment.

  Both are starting points. The PC bytes decide.
- **Flags from Git Bash:** Git Bash rewrites an argument that starts with `/` into a path (`/Oi` becomes
  `C:/Program Files/Git/Oi`). Prefix a command that passes `--flags` or `--variant` with `MSYS_NO_PATHCONV=1`;
  the tools stop with that advice when they see a rewritten value.

### Annotations

- `// FUNCTION: SHH 0x<VA>` claims the function. The gate splices it, and it must match. Write the marker as a
  trailing comment on the definition line (`unsigned int TGO::GetSceneVersion() // FUNCTION: SHH 0x102115c0`),
  so it adds no line to a line-faithful file. A marker on its own line above the definition is accepted too,
  where the PDB leaves a free line.
- `skeleton.exe <X>.obj --write` starts a unit: it lays out every function on its PDB lines, each marked
  `STUB`.
- A file-static function, which the map doesn't list, is claimed with its name after the VA:
  `// FUNCTION: SHH 0x10099080 static STD_UNIQUEID_MD4::Permute`. `index.exe gaps <X.obj>` finds the VAs
  ([docs/tools.md](docs/tools.md), "File-static functions").
- `// STUB: SHH 0x<VA>` parks a function. It is compiled and compared by `match`, but never spliced or counted.
  This is the parking mechanism: an unfinished body stays in its unit under `STUB` until it matches.
- `// MATCH-PENDING: <rule>, <reason>` means the bytes are exact, but the source fails a [match] rule. The function
  counts in "bytes matched" and not in "matched under the rules". In a line-faithful file, write it after the
  marker on the same line (`... // FUNCTION: SHH 0x... // MATCH-PENDING: R4, <reason>`); on a macro line it
  applies to the marker just before it. A `// MATCH-PENDING:` line directly below a marker is also accepted.
- `// GLOBAL: SHH 0x<VA>` above a data definition. It is recorded, not yet gated.
- A function defined in a header (an inline method, a template) carries its marker in the header. `match`
  compares it in the unit whose object the map names as its owner.

## Objective and scores

- The goal is an exact match for every function: identical instructions, constants and *ordered relocation
  targets*. Percentages are navigation only.
- **Two numbers, always:**
  - **matched under the rules** (the headline): functions the gate banks that `rules` doesn't flag;
  - **bytes matched**: functions the gate banks.
- A matching body that calls the wrong function or names the wrong global is a defect. The comparator resolves
  every relocation:
  - by name through the map;
  - inside the function itself;
  - or by content for statics the map doesn't list.

  It also checks that our absolute addresses sit exactly on retail's base relocations.

## Workflow

1. **Pick work.** Pick a unit (one PC object, see "Units"), the lowest-scoring functions, a lost match, or a unit
   close to complete. Read the unit's existing notes first.
2. **Gather evidence:**
   - `index.exe obj <X>.obj` for the function list and order;
   - `pdb.exe ... func` and `type` for the original names, types, parameters, locals and lines;
   - `disasm.exe` for retail.
3. **Classify the gap** (`wall-identifier`): referent, then inline/call set, then control flow, then
   register/schedule. Under `/Od` almost every gap is source shape: statement order, temporaries,
   `if`/`else` form, types. There is very little register noise.
4. **Reconstruct** (`matcher`, `helper-recovery`). Iterate with `match`.
5. **Commit** matched work the moment it exists, then **gate**.
6. **Stop.** Leave a complete body that doesn't match under `STUB`, with a one-line reason.

## The byte gate

A function is done when **the retail DLL, with that function's compiled bytes spliced in at its address and its
relocations resolved to the game's addresses, still hashes to the contract's SHA-256** (`config/target.tsv`).
Nothing else counts: not "looks equivalent", not a MATCH line from `match`, not a score, not an agent's verdict.

- **`gate.exe`:**
  - verifies the retail DLL and map against the contract;
  - refuses a dirty `src`, `include`, `config` or `tools`;
  - rebuilds every unit into a fresh `build\gate`;
  - splices every `FUNCTION`-marked function into a copy of the image;
  - hashes the copy;
  - is also red when a claimed function's referent or extent check fails, even if its bytes are equal.

  It prints `GATE OK` or `GATE RED`, naming each function and unit at fault.
- **Coverage:** the gate is green at 0%, because the image starts as retail. It prints the functions and bytes
  that came from source, and the share of game-code bytes.
- **"Banked" is a printed line.** Write "matched" or "banked" only from the gate's `GATE OK` line, run on a
  committed tree.
- **Batch, then bisect.** One gate run checks a lane. On red, fix or re-park the named functions, then re-gate.

## Units

- **One unit per PC object.** The map's object column (`GO.obj`) is the unit, and the unit's file is named after
  it (`GO.cpp`).
- **Unit paths mirror the original tree.** A unit sits at its module's primary source path, which the X360 PDB
  records (`pdb.exe ... modules`, last column): `c:\slayer\main\srccore\gcore\gobjects\imaptrigger.cpp` becomes
  `src\SrcCore\GCore\GObjects\IMapTrigger.cpp`, not the module folder's `src\SrcCore\GCore\`. The PDB records
  those paths in lowercase; the case of each directory comes from the retail DLL's `__FILE__` strings
  (`c:\slayer\PC\SrcCore\GCore\GObjects\AI.cpp`). `skeleton.exe` prints the path and the evidence for it
  ([docs/tools.md](docs/tools.md), "skeleton"). Headers sit beside their sources, as in the original.
- **Function order in a unit follows the map** (R15). An object's functions appear in the map in their source
  order. The X360 PDB's line numbers confirm the order where they exist. Whether the build used `/Gy` is not
  settled yet.
- The original build's include directories are rebuilt as they become known, with their evidence. They go in
  `include_dirs` in `config/target.tsv`, spelled as the original project spelled them (see below).

### Original build paths

The asserts embed `__FILE__`: the path the original build gave `cl` for a unit
(`c:\slayer\PC\Slayer\Standard\StdFileName.cpp`), or the path a header was found through
(`c:\slayer\pc\srccore\gcore\gobjects\InstanceManager.h`, lowercase because its include directory was typed that
way). The compile driver reproduces those paths; source never does (owner ruling 2026-11-28; no `#line` in
source).

- A unit under `src` compiles as `<orig_root>\<path below src>` (`orig_root` is `c:\slayer\PC`), with its folder in
  the same spelling. Units outside `src` (scratch files) compile from their own path.
- `include_dirs` lists the original `/I` directories, `;`-separated, in their original spelling
  (`c:\slayer\pc\srccore\gcore\gobjects`).
- **Every tool but `gate` compiles without a lock.** Each checkout has its own junction to its `src`,
  `c:\slayer\w\<id>\PC`, made by its first compile. `cl` preprocesses the unit through it, the tool takes `w\<id>\`
  out of the text (`__FILE__`, `#line`), and `cl` compiles that text. Runs from different lanes don't wait for each
  other.
- **`gate` compiles at `c:\slayer\PC` itself**, a junction that serves one checkout at a time. It takes the exclusive
  lock file `C:\slayer\.shh-junction.lock` before it points the junction at its own checkout, and keeps it until it
  exits. Gate runs therefore wait for each other, and say so. A crashed gate releases the lock when its process ends.
- `gate` never touches `C:\slayer\PC` when it is a real folder rather than a junction.

## Code rules

The catalogue is the `decomp-code-rules` skill. The two laws:
1. **The bytes win.** A change made for style must not change what the compiler emits. When a rule and the bytes
   disagree, keep the bytes and write `// RULE-EXCEPTION: <rule>, <reason the bytes give>` at the code.
2. **Identical bytes alone are not a match.** A function counts only when its bytes match *and* it passes every
   [match] rule (R1, R2, R4, R13, R17, R18). A function that fails is `MATCH-PENDING`. A function that was
   originally assembly is `ORIGINAL-ASM`, listed apart.
3. **Ruling 2026-11-29: genuine original quirks count.** A byte-exact function whose source reproduces something odd
   the original really did is matched, not pending: an unused local that holds a real value (a dead store `/Od`
   keeps, such as `pfNoiseOriginal` in `StdAudioNoise::Heartbeat`), or a bug such as the shadowing self-assignment in
   `TNavMesh::FindAreaAndSector`. Keep the code, label the quirk (R36) and, where a [match] rule objects, write
   `// RULE-EXCEPTION: <rule>, <the original's behaviour the bytes show>`. A local with no meaning (`dummy`, `pad`)
   that exists only to shape the frame is still a fakematch.

### Project profile

| item | this project |
|---|---|
| dialect (R22) | VC8 C++: C++98/03 with MSVC extensions. No C++11. `/Zc:forScope` and `/Zc:wchar_t` are on (VC8 defaults). `bool` is 1 byte, `wchar_t` 2, `long` 4, `enum` 4. `__declspec(novtable)`, `__forceinline` and `#pragma pack` exist. |
| naming (R7, R8) | **From the X360 PDB, which has the original names.** Classes are PascalCase with a `T` prefix for concrete and engine types (`TGame`, `TString`) and an `I` prefix for game-object interfaces and systems (`ICharacter`, `IWoundManager`). Script and AI classes keep their recorded `SHV_` names. Members are `m_` plus a type tag plus camelCase (`m_bFirstLoad`, `m_pUI`, `m_dManager` for dynamic arrays, `m_szPendingMapChange`, `m_fCriticalHealth`); the original mixes in untagged `m_camelCase` and a few bare names (`initialized`, `pState`), and those keep their recorded spelling. Methods are PascalCase (`FullFrameHasElapsed`, `Interface_GameMapManager`). Globals take a `g` prefix (`gGame`); static members `sm_` (`sm_pGCoreInterface`); interface singletons are named as recorded (`IStandard`). A name that reaches the bytes (mangled names, RTTI, `__FUNCTION__`) is evidence and is never changed. |
| layout (R23, R32, R33) | **Line-faithful (owner ruling 2026-11-28).** Each statement sits on the line the X360 `Slayer_r.pdb` records for it (`pdb.exe ... lines <Class::Method>`), so the file's layout mirrors the original and `__LINE__` matches. Brace placement and blank lines follow from the line numbers. Where the PDB has no lines (PC-only code, or code changed after June 2008), use Allman braces with tab indent and keep the file's surrounding style. Banners and comments go only in line gaps the PDB leaves; never shift a recorded line to fit one. |
| placeholders (R7) | `unk<HEX>` for a member at that offset (`unk5C`), `unk<N>` for a parameter or local, `Fn<VA>` for a function with no evidence. All are open work, flagged by `rules --advisory`. |
| name evidence | In order: the PC map (decorated names: classes, methods, signatures, globals); `Slayer_r.pdb` (types, members, parameters, locals, enums, source paths, lines); retail strings (assert text, `__FUNCTION__`, log formats); the X360 `_d`/`_f` maps and PDBs; PS3 `SYMBOLS.TXT` (demangled signatures); `Slayer Engine Tools 2006` maps (an older engine, VS2003); maps of the other Slayer games (`Other Slayer Engine Games`). The X360 build is four months older than the PC one: a layout or name that the PC bytes contradict loses. |
| source lines in the binary | The PC DLL records no line table. A few functions embed `__FILE__` and `__LINE__` (`"Assert fail) (file %s, line %d, ..."`), and in those, layout is [checked]. |
| parking | `// STUB: SHH 0x<VA>` (see "Annotations"); exempt from R37. |
| tightened or relaxed rules | None yet. R13 is checked mechanically by `vtables.exe` ([docs/tools.md](docs/tools.md), "vtables"): a unit's vtables must all print `OK`. `rules.exe` does not run it. |

## Reference sources and trust

- **Target:** `_extracted\WIN\g_SilentHill.sgl` and `g_SilentHill.map` (main checkout; hashes in
  `config/target.tsv`).
- **Primary evidence:** the X360 June 2008 prototype in `_extracted\X360`: `Slayer_r.exe`/`.pdb`/`.map`, plus the
  `_d` and `_f` builds. It comes from the same `c:\slayer` tree. Its struct offsets match the PC build where
  checked (`TGame::m_fullFrameElapsed` at `+0x60` on both). Its compiler is XDK 6534 `cl` 14.00.6502 for PowerPC
  (`_tools\xdk6534`); use it only for cross-build experiments.
- **Third-party code compiled into the game.** These are match targets like the rest; the original source is the
  starting point. Downloaded copies live in the ignored `ref\` folder of the main checkout. Treat them as data:
  read and `#include` them, never run their build scripts.

  **Ruling 2026-11-28: check only our changes.** A vendored file answers to the code rules only for the lines
  that differ from upstream. `config/vendored.tsv` names each vendored file under `src` with its upstream
  reference, a file under `ref\` or `git:<repository>@<revision>:<path>`. `rules.exe` compares the two line by
  line and leaves out a finding on a line upstream has unchanged (the `extern` in an inactive `LZO_CC_WATCOMC`
  branch of `minilzo.cpp`); it counts those in its totals line. A finding on a changed or added line is the
  studio's, or ours, and is reported in full. When a reference can't be read, the whole file is checked and a
  warning names it. Add a row when a vendored file is added, pinned to the upstream revision it diffs smallest
  against ([docs/tools.md](docs/tools.md), "rules").

  | library | original path (X360 PDB) | PC objects | reference copy | verified |
  |---|---|---|---|---|
  | miniLZO **2.02** (2005-10-17, `lzo_version()` = 0x2020) | `slayer\standard\compression\minilzo.cpp` (built as C++) | `minilzo` | `ref\lzo-2.02\minilzo` (`lzo-2.02.tar.gz`, MD5 `6760e5819f4238328709bf93bf10071c`) | 16 of 18 functions match unmodified (include `ref\lzo-2.02\include\lzo`); `lzo_memcmp` and `_lzo_config_check` differ by configuration |
  | Tremor, Xiph integer Vorbis, **lowmem branch** | `slayer\stdaudio\lib\common\tremorlowmem\` (C) | `bitwise`, `codebook`, `dsp`, `floor0`, `floor1`, `framing`, `info`, `mapping0`, `mdct`, `misc`, `res012`, `vorbisfile` | `ref\tremor`, the Xiph git `lowmem` branch (gitlab.xiph.org). The studio vendored files from different revisions, recorded per file in `config/vendored.tsv`: bitwise and info `3bc061c`, codebook, floor1 and res012 `a2e192f` (before the 2007 `used_entries` guards), dsp `cc95c32`, floor0 and mdct `d39ddde`, mapping0 `1631064`, vorbisfile `851cd60`, misc `833f4a1`, framing `384501d` (2007-06-21, the `ogg_stream_destroy` leak fix). `ref\tremor-lowmem` (Wayback captures of the old SVN branch) is a second witness. | 100 of 104 functions match (merged under `src\Slayer\StdAudio\Lib\Common\tremorlowmem\`). The studio routed `_ogg_malloc`/`_ogg_calloc`/`_ogg_realloc`/`_ogg_free` to `StdAudioPoolMalloc`/`Calloc`/`Realloc`/`Free` in `os_types.h`, built with `/Oi` plus `/D inline=__inline /D LITTLE_ENDIAN=1234 /D BIG_ENDIAN=4321 /D BYTE_ORDER=1234`, and cast `void*` arithmetic to `char*` for MSVC. Open: `vorbis_dsp_synthesis`, `vorbis_lsp_to_curve`, `mdct_backward` and `mdct_unroll_lap`. The studio's `mdct.c` has butterfly helpers (`mdct_butterfly_8` and up) that no lowmem revision has. |
  | Parsifal XML parser, version not pinned (0.9.0 and 1.0.0 score the same; 1.1.0 is later, 2008-09) | `3rdparty\parsifallib\src\` (C), wrapped by `TSaxParser` | `bistream`, `encoding`, `parsifal`, `xmlhash`, `xmlsbuf`, `xmlvect` (`dtdvalid` and `xmlpool` not built) | `ref\libparsifal-0.9.0`, `-1.0.0` (Wayback copies of the author's site), `-1.1.0` (FreeBSD distfile) | 6 of 37 match unmodified. Retail allocates through `StdMalloc`, `StdRealloc` and `StdFree`, and was built with other `optcfg.h` options, so the vendored copy is configured or modified. |
  | MD4 and MD5 (Christopher Hertel's ubiqx implementations, licence not yet checked) | inside `slayer\standard\stdsimple.cpp` | `StdSimple`: `md4Sum`, `md5SumCtx`, `md5CloseCtx`, and two file-static `Permute` functions | none yet: identified from the code shape | all match (merged). The two `Permute` statics are not in the map, so `match` cannot claim them. A one-off object compare (relocations masked) found 0 differences over 500 and 536 bytes. |
  | VC8 STL (Dinkumware) and COM support (`comip.h`, `comutil.h`, `#import` of MSXML) | — | about 196 `std::` and 50 `_com_ptr_t`/`_bstr_t` instances | the VS2005 SP1 headers | they come from the headers, not from game source |

  These are prebuilt libraries, so they are not targets: `xcompress`, the CRT stubs and `comsuppw`. Havok 5.0.0
  (about 11.5k functions) is a separate target ("Toolchain", "Havok is a separate target"). Bink, D3DX
  (`d3dx9_38.dll`, the DirectX SDK of March 2008), XInput 1.3 and DInput 8 are DLL imports only.
  `Slayer\Standard\crc32.c` is the studio's own code, not zlib.
- **Secondary:** PS3 `_extracted\PS3_EU\SYMBOLS.TXT`; the 2006 engine tools; the other Slayer games. Use them for
  names and shapes, never as source.
- **Decompilers:** Ghidra may be used (where a machine has it: `config/local.md`). Its output is a hint about
  structure, never source. Read the assembly.
- **Runtime:** the game is not run. The static byte gate is the proof (owner ruling 2026-11-28).
- **Tooling language:** tools are written in C (owner preference). Avoid Python for tooling; a one-off check
  while investigating is fine, but nothing that others depend on.

## Repository hygiene

- Tool inputs go in `config/`, generated output in ignored `build/`, history in git. Retail binaries, archives,
  the extracted SDK tools and the other games' files are never committed (`.gitignore`).
- Docs describe current usage and contracts only: no diaries, score snapshots or campaign logs.
- Source comments explain the code:
  - markers;
  - ABI and codegen constraints;
  - `RULE-EXCEPTION`s;
  - banners;
  - the original's quirks (R36).

  No history, scores or dates.
- Commit messages name the change: `match: GO.cpp TGO accessors`, `tools: check base relocations`. Stage only your
  own unit of work.

## Machines

- Each machine keeps its own paths in the unversioned `config/local.tsv` (template
  `config/local.example.tsv`); `doctor.exe` shows what is in use. Notes about one machine (where its Ghidra,
  emulators, SDKs or other compilers are) go in the unversioned `config/local.md`, never in a versioned file.
- The skills this file names are versioned in `.claude/skills/`, so every clone has them; Claude Code loads them
  as project skills, and a Codex brief points at the same files.
- `main` on GitHub (`origin`) is the shared history. Start each session with `git pull --ff-only`; push banked
  work as soon as it is committed, so two machines don't bank the same functions. The repository is public:
  commit with an address you are willing to publish, such as your GitHub noreply address.
- Two machines don't work on the same units at once. Record which machine owns which lane where every machine
  sees it (an issue or a draft pull request per lane), as the lane table does within one machine.

## Lanes and worktrees

- Slots are worktrees beside the main checkout, `<main checkout>-wt\slot1` to `slot3` (for example
  `git worktree add --detach "..\<checkout name>-wt\slot1" main`), one lane branch each, parked at `main` between
  lanes. Build the tools in each slot (`tools\build-tools.cmd`).
- A worktree finds the inputs and `config/local.tsv` through the main checkout (`git rev-parse
  --git-common-dir`); a slot's own `config/local.tsv` overrides them.
- Lanes are disjoint by unit. A lane that changes a shared header owns that header until it merges.
- The lane brief is [docs/lane-brief.md](docs/lane-brief.md): fill in `{SLOT}`, `{BRANCH}`, `{GOAL}`, `{OWN}`,
  `{OTHERS}`, and `{MAIN}` (the main checkout's path).

## Models and effort

Every agent launch states its **model and effort explicitly**. Don't rely on defaults: the API defaults to `high`,
or `medium` on Opus 5.5 and Haiku 5.5.

### What the published numbers say

The basis is the Artificial Analysis tables the owner supplied on 2026-11-28. They are general benchmarks; this
project's own measurement (below) overrides them.

| model, effort | index | coding (FrontierCode-AA 2.0) | agentic (Terminal-Bench 4.1) | cost / task | time / task |
|---|---|---|---|---|---|
| Haiku 5.5 xhigh | 35 | 29.9% | 28.8% | $0.25 | 9.8 min |
| Haiku 5.5 max | 37 | 34.9% | 33.3% | $0.41 | 15.4 min |
| Sonnet 5.5 high | 41 | 25.5% | 43.9% | $1.64 | 6.9 min |
| Opus 5.5 medium | 48 | 33.1% | 53.0% | $2.45 | 6.8 min |
| Fable 5.2 low | 54 | 38.4% | 54.5% | $3.10 | 5.4 min |
| Fable 5.2 medium | 56 | 41.3% | 54.5% | $3.80 | 6.5 min |
| Opus 5.5 xhigh | 58 | 44.2% | 59.6% | $6.05 | 15.6 min |
| Fable 5.2 high | 62 | 49.1% | 60.1% | $9.08 | 14.6 min |

**Dominated, so not used:** another row is both cheaper and stronger.
- Opus 5.5 low (index 35, $0.98) loses to Haiku 5.5 xhigh.
- Opus 5.5 high (52, $3.46) loses to Fable 5.2 low.
- Opus 5.5 max (59, $10.04) loses to Fable 5.2 high.
- Sonnet 5.5 low and medium lose to Haiku 5.5 xhigh and max.
- Sonnet 5.5 xhigh (50, $4.09) loses to Fable 5.2 low.
- Fable 5.2 xhigh scores the same as high (62) at 1.6× the cost.

Fable 5.2 max (65, $26.54) and Sonnet 5.5 max (55, $10.02; it has the best Terminal-Bench, 65.2%) are last
resorts for one named function, not lane defaults.

### Who does what

| work | model, effort | why |
|---|---|---|
| **Mechanical:** run `skeleton`/`index`/`pdb` and condense their output, read large files or logs, build marker lists, triage `match --summary` output, collect evidence | Haiku 5.5 **xhigh**; **max** when the extraction needs judgment | Opus-low quality at a quarter of the price. Keep every Haiku prompt **under 100k tokens**: above that its price rises fivefold. |
| **Third-party code and simple Standard units:** vendored libraries with their original source, small optimised units with full PDB evidence | Haiku 5.5 **max** (bake-off ruling below) | Matched all 26 Tremor `framing` functions and half of `StdFileName` at an eighth to a quarter of Opus's price per token. It stalls on deep type closures (`IMapTrigger`), so escalate a stalled lane to Opus 5.5 medium. |
| **Standard matching lanes:** `matcher` and `helper-recovery` passes over game units | GPT-6.2 Sol **high**, through `codex exec` (owner ruling 2026-11-28; recipe under "Trial lane" below). Fallback: Opus 5.5 **medium**, as a Claude subagent. | It tied the best Claude run in the bake-off at about a third of Opus's cost, and its trial lane banked 140 of 154, rule-clean. Use the fallback when Codex is unavailable, when it declines the lane even with the brief's preface (a decline comes within seconds, with about 20k tokens used and no changes), or when the lane needs to message the orchestrator mid-run (Codex runs to completion with no messages). Codex reads only the first 32 KB of this file (`project_doc_max_bytes`); a Codex brief names the sections past that point that it needs. |
| **Hard work:** type and header-ownership lanes (Standard types, templates), structural passes, `wall-identifier` triage, permuter interpretation | Fable 5.2 **high** | The best coding (49.1%) and agentic (60.1%) scores of the set, below Opus max's cost. |
| **Orchestration:** lane planning, merge review against the reader test, rulings, tool design | Fable 5.2 high, or Opus 5.5 xhigh | Mistakes here spread into every lane. A merge review is a small share of the total cost. |

### Effort and the prompt cache

- **Hold a conversation's top-level effort constant.** Changing it between requests can invalidate all or part of
  the prompt cache. Long-lived workers depend on cache hits, which cost a tenth (Haiku) to a fortieth (Fable) of fresh input.
- **Escalate at pass boundaries, not mid-pass.** A worker that moves from plain matching to a structural pass
  either takes a per-message effort change, where the model supports it (this keeps the cache), or hands its
  state to a new worker at the higher effort. Don't change the top-level effort of a resumed worker on every
  message.
- **Vary effort across workloads, not within one.** A lane picks its effort when it starts: low for skeleton
  filling, high for a structural lane.
- **Resume rather than respawn.** A worker resumed for its next pass (the `orchestrator` passes: plain matching,
  helper recovery, structural, finishing) keeps its cached context. A fresh worker pays to read the evidence
  again.

### Measure it here

Before a configuration becomes the default for a kind of work, run a **bake-off**:
- **Sample:** the same 3 units (one `/Od` game unit, one optimised Standard unit, one third-party unit) for each
  candidate, which is Haiku 5.5 max, Fable 5.2 low, Fable 5.2 medium and Opus 5.5 medium.
- **Score:** gate-banked, rule-clean functions per dollar. Also count the fakematches the merge review rejects.

Record the outcome here as an owner ruling, with its date, and use it in place of the published numbers above.
Repeat the bake-off when a new model or version arrives.

**Ruling 2026-11-28: the first bake-off.** Units `IMapTrigger.obj` (29), `StdFileName.obj` (67) and `framing.obj`
(26), with no delegation. Every branch was rebased onto `main` and scored with `main`'s gate and rules. Cost is
relative: the tokens each run used (517k to 650k) times the model's price per token, with Opus as 1.0. The
completion reports give tokens, not dollars.

| candidate | rule-clean banked | game unit | time | relative cost | rule-clean per cost |
|---|---|---|---|---|---|
| Haiku 5.5 max | 59 | not started (type closure too deep) | 38 min | about 0.13 to 0.26 | highest, with a ceiling |
| Fable 5.2 low | 103 (118 with `#line` in source) | 28 of 29 | 40 min | 1.64 | 63 |
| Fable 5.2 medium | 104 (119 with `#line` in source) | 28 of 29 | 42 min | 1.79 | 58 |
| Opus 5.5 medium | 102 (15 more parked for `__FILE__`) | 24 of 29 | 54 min | 1.00 | 102 |
| GPT-6.2 Sol high (`codex exec`, run 2026-11-28 on the same base and brief) | 104 (119 with `#line` in source) | 28 of 29 | 35 min | about 0.34 (426k tokens at half Opus's price; Codex counts tokens its own way) | about 300 |

- **Defaults:**
  - standard matching lanes: GPT-6.2 Sol high through `codex exec` (owner ruling 2026-11-28, after the trial lane), with Opus 5.5 medium as the Claude fallback;
  - third-party code and simple Standard units: Haiku 5.5 max, escalating a stalled lane to the standard-lane default;
  - hard work (types and templates, structural passes, walls): Fable 5.2 high.
- All three capable candidates found the same 15 functions blocked by `__FILE__`. The fix is in the compile driver
  ("Original build paths"), not in source.
- **GPT-6.2 Sol high**, added after the first four. It matched the strongest Claude run (104 strict) in the
  shortest time (35 min), at the lowest relative cost of the capable candidates. Its source passed the same review:
  PDB names, the recovered `operator*` helper, and no fakematch. Like the Fable runs, it used `#line` for
  `__FILE__`, which the compile driver now supplies instead.
  - **Caveats:** one run on three units, and Codex counts tokens its own way.
  - **Running it as a lane worker** means `codex exec -m gpt-6.2-sol -c model_reasoning_effort="high"
    -s workspace-write` in the lane's worktree. That sandbox cannot write the worktree's git metadata, so the
    orchestrator commits for it. It also cannot write `C:\slayer` (the junction and its lock), so a lane on current
    `main` needs that folder added as a writable root.
  - The owner ruled it the standard-lane default on 2026-11-28 (see "Defaults" above).
- **Trial lane, 2026-11-28 (owner ruling: trial GPT-6.2 Sol high in lanes).**
  - **The lane:** GObjects batch 2 (`ILetterBox`, `IEventDialogue`, `IObjectDeleter`, `IDialogCondition`,
    `ITextureSwap`, `IStreamGroup`, `IStreamBucket`; 154 functions). It ran on current `main` under the same brief
    shape and ownership as lane A.
  - **Result:** 140 banked, all rule-clean, with no `#line` and every vtable OK. It took 25.5 min and 396k tokens.
    Lane A's first pass (Opus 5.5 medium, 7 comparable units) banked 134 in 29.7 min with 503k tokens.
  - **Caveat:** this is not a controlled comparison. Lane A had to build the `IObject`/`IEntity` hierarchy;
    batch 2 reused it. The bake-off above is the controlled comparison.
  - **Exceptions it reported:** 14 open functions, nearly all waiting on Standard or renderer declarations, each
    with the exact change and a scratch-verified byte count. The review found no fakematch.
  - **How to run a Codex lane** from PowerShell 5.1. The escaped quotes matter: without them the writable-root list
    arrives unquoted and Codex refuses to start.

    ```powershell
    Get-Content <brief.md> -Raw | & codex.cmd exec -m gpt-6.2-sol -c 'model_reasoning_effort=\"high\"' `
      -c 'sandbox_workspace_write.writable_roots=[\"C:/slayer\"]' -s workspace-write -C <worktree> -o <result.md> --color never -
    ```

    - The brief starts with [config/codex-preface.md](config/codex-preface.md), a short statement of what the
      project is and of the Codex lanes already merged. Without it, Codex declined all three lanes of one round;
      with it, it took the same brief it had declined. Keep its facts current when lanes merge.
    - The brief tells it to read the skill files in `.claude\skills\`, to set `TMP`/`TEMP` to the worktree's
      `build\tmp`, and not to commit.
    - The orchestrator commits its working tree and runs the merge procedure as for any lane.
- No claimed function in any run was a fakematch. The review notes were invented macro names marked with the
  wrong tag (`RULE-EXCEPTION` instead of a provenance comment), and one `__declspec(noinline)` stand-in in an
  unclaimed caller chain.
