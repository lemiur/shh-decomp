# Silent Hill: Homecoming — decomp target selection (2026-11-28)

## Recommendation

**Target: PC retail `g_SilentHill.sgl` (2008-10-22), from `[WIN] Silent Hill - Homecoming [2008-10-22] (MAP).7z`.**
It is the game DLL. `SilentHill.exe` is a 33 KB launcher and a good first unit.

**Evidence oracle (not a match target): Xbox 360 `Slayer_r.exe` + `Slayer_r.pdb` (2008-06-19).** It is the same
`c:\slayer` source tree four months earlier, with a full PDB: types, members, locals, parameters, source paths and
line numbers.

## Why the PC DLL wins

| | PC `g_SilentHill.sgl` | X360 `Slayer_r` | X360 `Slayer_f` | X360 `Slayer_d` | PS3 EU/DE EBOOT | PS3 SHV proto |
|---|---|---|---|---|---|---|
| Release status | **retail** | prototype | prototype (final cfg) | prototype | retail | prototype |
| Game-code optimisation | **`/Od` (unoptimised)** | optimised | optimised | optimised | `-O2`-class GCC | ? |
| Symbols | MAP: every function, mangled, with its obj | **full PDB** + MAP | thin PDB (18k procs) + MAP | full PDB + MAP | `nm` list, demangled | none |
| Compiler | VS2005 14.00.50727, **installed** (SP1 .762) | XDK 6534 cl 14.00.6502, **on hand** | same | same | ppu-lv2-gcc 4.1.1 SDK **2.20.002, not on hand** | SDK 2.10.001 |
| Binary form | plain PE DLL with relocs | plain PE (pre-XEX) | plain PE | plain PE | encrypted SELF | plain ELF |
| Tooling maturity | x86 COFF: objdiff, plus your VC8 C toolkit (`E:\avp3-decomp\tools\c`) | PPC-BE COFF: objdiff (new), `x360_compare` | same | same | objdiff, `E:\avp-ps3-decomp` | — |
| Runtime testing | native, hook injection (avp3 style) | Xenia | Xenia | Xenia | RPCS3 | RPCS3 |

The deciding facts, all measured:
- **The PC game code is unoptimised.** 75,975 of its 79,461 game functions (95.6%) open with `/Od` frames that
  reload `this` from `[ebp-4]` before each statement. The CRT and Havok are optimised and are not targets.
  `/RTC` is off. The PDB path is `c:\slayer\PC\_Release\`, so the PC port shipped "Release" with the optimiser off.
  `/Od` codegen is close to deterministic: no register-allocation or scheduling walls, and no inlining, so each
  helper shows up as its own named function in the MAP.
- **Pilot:** `TGO::FullFrameHasElapsed` and `TGO::Interface_GameMapManager` matched byte for byte, relocation
  aside, on the first try with `cl /Od /GS-` from the installed VS2005. Both read `gGame` (`TGame*`) at
  `+0x60`/`+0x5C`. The X360 build uses the same offsets, so the X360 PDB's struct layouts carry over.
- No LTCG on PC: Rich shows 1,856 plain C++ 14.00.50727 objects. Two VS2008 objects come from libraries.
- The X360 compilers match the binaries exactly:
  - game code (1,159 modules): cl 14.00.6502, which ships in XDK 6534 (Nov 2007);
  - Havok: 14.00.6251 (XDK 6274) and 14.00.6130 (XDK 6132).

  All three XDKs are in `E:\xboxXDKs`, and the compilers run (`_tools\xdk6534`). That makes X360 a credible
  second target, but its code is optimised and it is not the retail release.
- PS3 is out for now. The exact SDK 2.20 toolchain is missing (only Linux 2.10 and Win 2.70 are in
  `E:\PS3 Compiler Identification`), and AvP-PS3 work showed that the SDK patch level matters (529 exact vs 264).
  Its `SYMBOLS.TXT` (93,972 symbols) is still useful evidence for signatures. EU and DE differ slightly.
- Online: I found no existing Homecoming or Slayer-engine decomp. The Steam006 "PC Fix" is the only documentation
  of the PC binary. objdiff supports x86 and, recently, PowerPC COFF (Xenon).

## Evidence available to the PC project
- X360 `Slayer_r.pdb`:
  - 332k types and 132k procedures;
  - C13 line info for 2,378 modules;
  - module paths (`c:\slayer\main\SrcCore\GCore`, `SrcSilentHill\GScript_SilentHill`, ...).
- X360 `_d`/`_f` PDBs and MAPs.
- PS3 `SYMBOLS.TXT`.
- `Slayer Engine Tools 2006`: about 40 MAPs of 2005-06 engine tools (VS2003). `Standard`, `GCore` and others
  overlap.
- `Other Slayer Engine Games`: MAPs for Buffy, Emperor's Tomb, Getting Up, Da Vinci Code and Strider.

## Open questions before lanes
1. VS2005 RTM (50727.42) or SP1 (50727.762): Rich records only "50727". Settle it with a codegen sweep. SP1 is
   installed; the pilot functions are too simple to tell the two apart.
2. Flags beyond `/Od /GS-`: `/EH`, `/GR`, `/Zp`, `/fp`. Sweep them on the first unit.
3. Project profile rulings (style, naming, placeholders) for `AGENTS.md`, per the orchestrator skill.

## Files produced
- `_extracted\` holds the unpacked archives (about 575 MB).
- `_tools\xdk6534|6274|6132|6995\XDK\bin\win32` holds the XDK compilers (6995 has cl 14.00.7032, for reference).
