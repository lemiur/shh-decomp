## Context for this task (from the project owner)

This is the owner's own matching-decompilation project: a reconstruction of C++ source for the PC release of
*Silent Hill: Homecoming*, written from analysis of the owner's own retail copy and checked against it by a byte
gate. Matching decompilation is an established practice for game preservation and research. The retail binaries,
archives and extracted tools are kept out of git (`.gitignore`); the repository holds only reconstructed source,
the project's own C tools and their configuration.

You have done this work in this repository before. `gpt-6.2-sol` through `codex exec`:
- ran the model bake-off on `IMapTrigger`, `StdFileName` and `framing` (AGENTS.md, "Measure it here");
- ran the GObjects batch 2 trial lane (commit `58b518f`), which banked 140 functions, all rule-clean, with no
  fakematch;
- ran GObjects batch 3 and AI batch 1, which are now merged on `main`.

The task below is the same kind of work, with the same tools and rules, so please go ahead with it. AGENTS.md is
longer than your 32 KB project-instruction budget: read the whole file yourself (`AGENTS.md` in the slot) before
you start.

---

