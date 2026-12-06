# Shaders

The game's shaders are a second match target, apart from the DLL. They ship only as compiled Direct3D 9 bytecode
in `Engine\pak\pc\SHADERS.PAK` and `SHADERSL.PAK` (the low-quality set, used when `LowQualityShaders` is on). The
HLSL under `shaders\` is reconstructed source: `shaderpak match` compiles every entry point it marks with the
original compiler and compares the bytes with the pak's.

The paks are the Steam v1.0 install's: the 2008-10-22 archive that holds our target DLL ships no game data, so they
are the only copy we have. Nothing ties them to one DLL build; the engine loads them by name.

## What the bytes keep

Each pak holds 885 shaders (681 `ps_3_0`, 204 `vs_3_0`) from 59 HLSL files. A shader's name is its HLSL file and
its entry point joined by `_` (`TRndShaderLib::LoadPixelShaderIntoSlot`), and `TRndShaderPak::Load` splits a name
at `PS_` or `VS_`, so the entry points are literally named `PS_...` and `VS_...` (`BFX_Bloom_PS_Program_Blur`,
`M_BRDF_PS_030`). 45 files are materials (`M_*`); 26 of them have the full set of 26 entry points (`PS_000` to
`PS_141`, `VS_DNLM0/1`, `VS_SKLM0/1`, `VS_STLM0/1`).

Besides the instructions, a shader keeps its constant table: each global's name, type, register and default
value, and the creator string, "Microsoft (R) HLSL Shader Compiler 9.23.949.2378" in all 885. There are no source
lines, local names or comments. `shaderpak extract` writes every shader's disassembly with its constant table
(docs\tools.md, "shaderpak").

## Workflow

1. Set `game_dir` in `config\local.tsv` to an installed copy of the PC game; `doctor` checks the paks against
   `config\shaders.tsv` and that the compiler loads.
2. `build\tools\shaderpak.exe extract <game_dir>` writes the original shaders and their disassembly to
   `build\shaders\` (game data: it stays in the ignored `build\`).
3. Write `shaders\<file>.hlsl`, named as the pak names the file, and mark each entry point it reproduces.
4. `build\tools\shaderpak.exe match` compiles and compares every marked entry point. `--summary` prints only what
   needs attention (a claimed shader that does not match, a parked one that now does), `--diff <text>` prints the
   disassembly of the first marked shader whose name contains the text, the pak's lines marked `-` and ours `+`.
   Name files to check only those. Exit status 1 when a claimed shader does not match.

A marker sits on the entry point's line, or on the line that expands it:

```hlsl
float4 PS_Program_Combine(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_Program_Combine
CINEMA_ENTRY(PS_Main1110, true, true, true, false) // SHADER-STUB: ps_3_0 PS_Main1110 literal pool: def c2 and c3 swap
```

`SHADER:` claims the shader; it counts only when it matches. `SHADER-STUB:` parks one that is written but does not
match yet, with the reason: it is compiled and compared, and the report says when it starts to match. The profile
is `ps_3_0` or `vs_3_0`. `#include` resolves relative to the including file; a shared header takes another
extension (`.hlsli`), since `match` reads markers only from `.hlsl` files.

## The contract

`config\shaders.tsv` (versioned) names the compiler, its version string, the compile flags, and each pak's path
below `game_dir` with its SHA-256. `match` stops when a pak's hash differs, or when the compiler writes another
creator string.

- **Compiler**: `D3DXCompileShaderFromFileA` from `d3dx9_38.dll`, the D3DX of the DirectX SDK of June 2008 (the
  version the game's `DirectX` folder installs, and the one the DLL imports), loaded at run time. Install it with
  `DXSETUP.exe` from the game's `DirectX` folder or with the DirectX End-User Runtime. Its 32-bit and 64-bit builds
  write the same bytes.
- **Flags**: 0, the compiler's defaults (optimisation level 1, no forced partial precision, no debug information).
- **Low-quality set**: 416 shaders differ between the two paks, all material pixel shaders: the 18 entry points
  `PS_010` to `PS_141` of 23 material files, and `M_LMASKSKIN`'s `PS_000` and `PS_001`. The defines that build the
  low set are not known yet (`low_defines`, empty); until they are, `match` compares the same build with both
  paks, which is right for the 469 shaders the paks share.

## Levers and walls

What has moved bytes so far (`BFX_Bloom`, `BFX_CinemaFiltersMain`):

- **Register bindings.** Every constant in both paks (17,199) has an explicit `register()` binding: the constant
  table's reserved field holds `(register << 2) | 2` for a bound constant, 0 for one the compiler placed. Bind every
  global as the table says; registers may be shared between the vertex and the pixel shader of a file
  (`mWorldViewProj` and `mOffset` are both `c0`).
- **Precision.** `half` arithmetic shows as `_pp`. An input is declared `_pp` (`dcl_texcoord_pp`) only when every
  use of it is half, and the output write is `_pp` when the returned value is half; a `float` helper parameter
  keeps its arithmetic full. Read the `_pp` markers in the original to choose each variable's type.
- **Permutations.** A family of entry points that differ by feature switches is one function with `uniform bool`
  parameters and one entry point per combination (`BFX_CinemaFiltersMain`, named by the four switch bits).
- **Literal pool order.** The compiler numbers `def c<n>` constants in the order it meets their values; two
  cinema shaders differ only by two such constants in swapped order. No spelling found yet changes the order
  without changing other code.
