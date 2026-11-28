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
