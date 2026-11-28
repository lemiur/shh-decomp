# Tools

C programs in `tools/c`. Build them with `tools\build-tools.cmd` (VS 2026 x64, `/W4 /WX`); they land in
`build\tools\`.
- `lib/` is the shared core: PE image, MSVC map, COFF objects, project config, annotations, the VC8 compile
  driver, the function comparator and capstone disassembly.
- `lib/pdb/` is the Xbox 360 PDB reader ([pdb-tool.md](pdb-tool.md)).

Every tool finds the checkout from the current directory, or from `SHH_ROOT`. Every tool checks the retail DLL
and map against `config/target.tsv` before it reads them.

## Configuration

- `config/target.tsv` (versioned) is the contract: binary and map names, their SHA-256, image base, module tag,
  compiler flags.
- `config/local.tsv` (not versioned) holds machine paths:
  - `retail_dir` defaults to `<main checkout>\_extracted\WIN`;
  - `vc8_dir` defaults to `C:\Program Files (x86)\Microsoft Visual Studio 8`;
  - `include_extra` holds extra `INCLUDE` folders, `;`-separated.

  A lane worktree without its own `local.tsv` uses the main checkout's.

## match

```
match <src\...cpp>... | --all   [--diff <name-substring|0xVA>] [--summary] [--flags="..."]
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
- `--diff` prints ours and retail side by side, with `|` on differing rows.
- `[map owner: X.obj]` means the function is annotated in a unit whose object is not the map's owner.

Exit status: 1 when a unit fails to compile (its log is printed), else 0.

**How relocations are resolved:**
1. By name, through the map: functions, globals, `??_C@` strings, `__real@` constants, `__imp_` thunks. A function is reached through its incremental-linking thunk (AGENTS.md, "Incremental linking"), as retail does.
2. Inside the function: labels and jump tables.
3. By content, for statics the map doesn't list: the retail operand gives the address, and the bytes there must
   equal our section's bytes (up to 16). Code targets and `.bss` can't be content-checked; they are counted as
   unverified.

Every `DIR32` site must also be a HIGHLOW base relocation in retail, and every retail base relocation inside the
function must be one of ours.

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
rules [files...] [--advisory]
```

[match] findings make the function they fall under (the nearest marker above) MATCH-PENDING:
- R1: a type defined in two files;
- R2: an `extern` variable in a unit, or declared in two headers;
- R4: offset casts on `this` or `(char*)p + N`;
- R17: `volatile` (unless the line says `// hardware`), `#pragma optimize`;
- R18: `__asm`, `_emit`.

`--advisory` adds R7, placeholder names. The tool prints the claimed, MATCH-PENDING and rule-clean counts, and
exits 1 on any [match] finding. R13 (vtables) is not checked mechanically.

## index

```
index summary | objs [--all] | obj <X.obj> | addr 0x<VA> | find <text>
```

The function table from the map:
- `summary`: game and library totals;
- `objs`: per object, its function count, bytes, `framed%` (the share of functions with a `push ebp; mov ebp,esp` prologue; a low value marks an optimised object) and first VA, in address order (game objects only unless
  `--all`);
- `obj`: one object's functions with their extents;
- `addr`: the symbols at or below a VA;
- `find`: a substring search over decorated names.

## skeleton

```
skeleton <X.obj> [--write]
```

A line-faithful starting point for one unit, from the PC map, `Slayer_r.map` and `Slayer_r.pdb` (`x360_dir`,
default `<main checkout>\_extracted\X360`).

**Pairing.** Each PC function of the object is paired with its X360 procedure by decorated name. The tool tries:
- the identical name;
- `thiscall` `E` changed to `cdecl` `A` after the access and cv codes;
- `stdcall`/`fastcall` free functions changed to `cdecl`.

**Path.** The unit path comes from the X360 module, with its build-configuration folders dropped:
`c:\slayer\main\SrcCore\GCore\_Release_Xbox 360\GO.obj` becomes `src\SrcCore\GCore\GO.cpp`.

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
- line collisions (two things wanted the same line; both are kept on it);
- order inversions (map order and line order disagree);
- procedures from another X360 module.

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
