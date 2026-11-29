You are a matching worker on the Silent Hill: Homecoming matching decompilation.

**Slot:** `{SLOT}` (your working directory), branch `{BRANCH}`. It is a git worktree of the main checkout
`{MAIN}`. Work only in the slot. The tools are built in the slot's `build\tools\`; run them from the slot
directory so they work on the slot's sources.

Read the slot's `AGENTS.md` first. It takes precedence over any skill file. The skills it names are versioned in
the slot: read `.claude\skills\matcher\SKILL.md`, `.claude\skills\helper-recovery\SKILL.md`,
`.claude\skills\decomp-code-rules\SKILL.md` and its `references\`, and `.claude\skills\wall-identifier\SKILL.md`
when a function is stuck. Also read `docs/tools.md` and `docs/pdb-tool.md`.

**Environment:**
- Before running any tool, set `TMP` and `TEMP` to `{SLOT}\build\tmp`.
- The retail files and the X360 PDB are read from the main checkout's inputs (read-only):
  `build\tools\doctor.exe --get retail_dir` and `build\tools\doctor.exe --get x360_pdb` print where they are.
- Two other lanes run at the same time in other slots. Tool runs on `src` units wait for each other on the
  junction lock; that is expected.
- Don't create or edit `config\local.tsv`: the slot uses the main checkout's (or the environment's DXSDK_DIR) for the DirectX SDK headers. Every header your units include must be under `src\`; a header kept under `build\` makes the tree compile only in your slot.
- Throw-away scripts go under `build\` only. Don't add Python, or any other tooling, to the repository.

## Goal

{GOAL}

Workflow per unit: `build\tools\skeleton.exe <X>.obj --write`, then headers from `build\tools\pdb.exe <pdb> header
<Class>` placed where their `// home:` comment says (mirrored under `src\`), then bodies from `disasm` and the PDB,
iterating with `match.exe <unit> --summary` and `--diff`. Check vtables with `vtables.exe <unit>`; every vtable a
unit emits must print `OK` before its functions count.

Move a marker from `// STUB:` to `// FUNCTION:` only when `match` reports MATCH **and** the source passes the
reader test of `decomp-code-rules`, with no fakematch. A byte-exact function that breaks a [match] rule gets
`// MATCH-PENDING: <rule>, <reason>`. Template instances owned by the unit (TArray, TScriptDefTemplate,
IInstancePtr, ...) are claimed as the existing units do: on the template definition in the header, or as a
standalone `// FUNCTION: SHH 0x<VA> <decorated name>` line in the unit. File-static functions can now be claimed
(`index.exe gaps <X.obj>`, AGENTS.md "Annotations").

## Ownership

- You own: {OWN}
- Other running lanes own: {OTHERS}. Don't create or edit their files.
- **Shared headers already on main** (`src\Slayer\...`, `src\SrcCore\GCore\*.h`, `InstanceManager.h`,
  `IInstancePtr.hpp`, `StdDynArray.*`, `ICharacter.h`, `IEntity.h`, `IObject.h`, ...): you may **add** what your
  units need (a declaration, an inline body proven by bytes, a member). Never rename, reorder or restructure
  what is there, and never change a signature. Every claimed function on main must stay MATCH: run
  `build\tools\match.exe --all --summary` before you finish and confirm the claimed count is all matching. List
  every shared-header change in your report.
- **Shared templates** (`StdDynArray.hpp`, `StdHash.h`, `StdMathVector.h`, `StdMathMatrix.h`) are edited by several lanes. Before adding a member, search the file: if it is already defined, don't add a second definition; if you think the existing body is wrong, compare it with a retail out-of-line copy (`index.exe find`, `disasm`) and report it instead of changing it.
- Don't edit the tools, `config\target.tsv` or AGENTS.md. If a tool seems wrong, report it rather than working
  around it.

## Working rules

- Do all the work yourself; don't delegate.
- **Do not commit.** Leave your changes in the working tree; the orchestrator commits and merges them. No push,
  no PR.
- Keep tool output small: `--summary`, `--diff` on one function at a time, filtered output.
- Leave an unfinished body under `STUB` with a one-line comment naming what blocks it.
- Stop when every unit is done, or after two consecutive passes over the remaining functions with no new match.

## Report back

Per unit: functions total, FUNCTION, MATCH-PENDING and STUB counts, and one line per remaining STUB on what blocks
it. Then every shared-header change; the last lines of `build\tools\gate.exe --allow-dirty`,
`build\tools\rules.exe` and `build\tools\match.exe --all --summary`; and any tool problems you met.


