# Shaders

The game's shaders are a second match target, apart from the DLL. They ship only as compiled Direct3D 9 bytecode
in `Engine\pak\pc\SHADERS.PAK` and `SHADERSL.PAK` (the low-quality set, used when `LowQualityShaders` is on). The
HLSL under `shaders\` is reconstructed source: `shaderpak match` compiles every entry point it marks with the
original compiler and compares the bytes with both paks'.

The paks are the Steam v1.0 install's: the 2008-10-22 archive that holds our target DLL ships no game data, so they
are the only copy we have. Nothing ties them to one DLL build; the engine loads them by name.

## What the bytes keep

Each pak holds 885 shaders (681 `ps_3_0`, 204 `vs_3_0`) from 59 HLSL files. A shader's name is its HLSL file and
its entry point joined by `_` (`TRndShaderLib::LoadPixelShaderIntoSlot`), and `TRndShaderPak::Load` splits a name
at `PS_` or `VS_`, so the entry points are literally named `PS_...` and `VS_...` (`BFX_Bloom_PS_Program_Blur`,
`M_BRDF_PS_030`). 45 files are materials (`M_*`); 26 of them have the full set of 26 entry points.

Besides the instructions, a shader keeps its constant table: each global's name, type, register and default
value, and the creator string, "Microsoft (R) HLSL Shader Compiler 9.23.949.2378" in all 885. The table records a
`half` global as `float`: precision has to be read from the code. There are no source lines, local names or
comments. `shaderpak extract` writes every shader's disassembly with its constant table (docs\tools.md,
"shaderpak").

## Workflow

1. Set `game_dir` in `config\local.tsv` to an installed copy of the PC game; `doctor` checks the paks against
   `config\shaders.tsv` and that the compiler loads.
2. `build\tools\shaderpak.exe extract <game_dir>` writes the original shaders and their disassembly to
   `build\shaders\` (game data: it stays in the ignored `build\`).
3. Write `shaders\<file>.hlsl`, named as the pak names the file, and mark each entry point it reproduces.
4. `build\tools\shaderpak.exe match` compiles and compares every marked entry point; name files to check only
   those. `--summary` prints only what needs attention (a claimed shader that does not match, a parked one that
   now does). `--diff <text>` prints the disassembly of the first marked shader whose name contains the text, the
   pak's lines marked `-` and ours `+`; with `--low`, our low-quality build against `SHADERSL.PAK`'s. `--out <dir>`
   writes every shader it compiled, to compare in bulk. Exit status 1 when a claimed shader does not match
   `SHADERS.PAK`. Neither the exit status nor `--summary` checks the low build, so compare the two counts on
   the `claimed` line: they must be equal.

A marker sits on the entry point's line, or on the line that expands it:

```hlsl
float4 PS_Program_Combine(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_Program_Combine
CINEMA_ENTRY(PS_Main1110, true, true, true, false) // SHADER-STUB: ps_3_0 PS_Main1110 literal pool: def c2 and c3 swap
```

`SHADER:` claims the shader; it counts only when it matches. `SHADER-STUB:` parks one that is written but does not
match yet, with the reason: it is compiled and compared, and the report says when it starts to match. Claim a
shader when it matches both paks. The profile is `ps_3_0` or `vs_3_0`.

Shared code goes in headers with the `.hlsli` extension (`match` reads markers only from `.hlsl` files), all
directly in `shaders\`: the compiler resolves every `#include`, nested ones too, against the folder of the file
being compiled, not of the including header. To try a variant without touching the tree, copy the file and every
header it includes into a scratch folder under `build\tmp\` and run `match` on the copy.

## The source tree

One `.hlsl` per pak file, plus shared headers:

- `M_CommonPasses.hlsli`: the shadow-map and z-prepass pixel code of `M_Common` and the materials' alpha-tested
  passes (`M_<material>_S`, `M_<material>_ZPP`), which supply only their `Alpha()`.
- `M_Particle.hlsli`: the particle materials (`M_PART_*`). `M_Unlit.hlsli`: what `M_ST` and `M_MIRROR` share.
- The lit-material framework, which the 24 files with the full 26 entry points build on:
  - `Material.hlsli`: the vertex side for `M_NM`'s layout (`TransformVertex(geometry)`, `VertexLit`,
    `VertexLightmapped`, the `VS_LIT` and `VS_LIGHTMAPPED` macros) and the shared helpers `UnpackNormal`,
    `TransformUV`, `AmbientCube` and `SkinningMatrix`. `MaterialVertexNoTangent`, `MaterialVertexDualUV`,
    `MaterialVertexThreeUV` and `MaterialVertexSecondUV` hold the other layouts, each with a `TransformVertex`
    overload on its input struct; materials with a layout of their own (`M_S`, `M_DNM`, `M_GF`, `M_UVONM`,
    `M_DYNWATER`) declare it in their file.
  - `MaterialLights.hlsli`: the light, fog and ambient constants and samplers, `SpecularPower`, `HalfVector` and
    the shadow filter, with no dependency on a material.
  - `MaterialLighting.hlsli`: `BakedLight` (vertex light or lightmap), `AddSunlight`, `AddProjector`,
    `AddPointLight`, `AddDynamicLights`, `LightSurface` (all of them) and `LitPixel` (with the multipliers, the
    final tint and the fog). A material supplies `PS_INPUT`, `Surface` and `GetSurface` before including it, and
    selects variations with switches the header's first comment lists (`CUSTOM_MULTIPLIERS`,
    `CUSTOM_LIGHTMAP_COORD`, `CUSTOM_BAKED_LIGHT`, `MATERIAL_PIXEL`, `SURFACE_BRDF`, ...). A material with its own
    ending writes its pixel function on `LightSurface` (`DisplacedPixel`, `ReflectivePixel`, `WaterPixel`).
  - `MaterialBRDF.hlsli` (the BRDF-lookup materials, on top of `MaterialLighting.hlsli`) and `MaterialSkin.hlsli`
    (`M_SKIN`).
- Permutations (`LoadMaterialShaders`, `SetMaterialShaders`): `VS_<DN|SK|ST>LM<0|1>` is the geometry (dynamic,
  skinned, static) and whether the mesh is lightmapped; `PS_<sun><projectors><lightmap>` is sunlight on or off,
  0 to 4 projectors and the lightmap. The low-quality set is the same source built with `LOW_QUALITY_SHADERS`.

## The contract

`config\shaders.tsv` (versioned) names the compiler, its version string, the compile flags, each pak's path below
`game_dir` with its SHA-256, and the defines that build the low-quality set. `match` stops when a pak's hash
differs, or when the compiler writes another creator string.

- **Compiler**: `D3DXCompileShaderFromFileA` from `d3dx9_38.dll`, the D3DX of the DirectX SDK of June 2008 (the
  version the game's `DirectX` folder installs, and the one the DLL imports), loaded at run time. Install it with
  `DXSETUP.exe` from the game's `DirectX` folder or with the DirectX End-User Runtime. Its 32-bit and 64-bit builds
  write the same bytes.
- **Flags**: 0, the compiler's defaults (optimisation level 1, no forced partial precision, no debug information).
- **Low-quality set**: 416 shaders differ between the two paks, all material pixel shaders. The low set leaves out
  the shadow filter's edge refinement (the 18 entry points with projectors or sunlight) and, in `M_LMASKSKIN`, the
  wrapped diffuse. `low_defines` builds it with `LOW_QUALITY_SHADERS`; the name is ours, the original's is not
  recorded anywhere.

## Levers

What moved bytes. The compiler keeps the source's statement order, its precision and much of its operand order,
so the original's disassembly is evidence for all three.

- **Register bindings.** Every constant in both paks (17,199) has an explicit `register()` binding: the constant
  table's reserved field holds `(register << 2) | 2` for a bound constant. Bind every global as the table says;
  registers may be shared between a file's vertex and pixel shaders.
- **Precision.** `_pp` marks the instruction that writes a `half` variable, not every half operand: `half x = a *
  c;` is full precision up to the last instruction, and `half x = a; x *= c;` makes the multiply `_pp`. A texture
  fetch is `_pp` only when its result goes into a half local; a `float4` local keeps it full. A literal's type
  matters: `max(halfExpr, 0.0f)`, `1.0f - h` and `pow(h, 0.5f)` stay full, while `0`, `1` and `0.5` follow the half
  operand. A `half` helper parameter makes its products `_pp`; a `float` one keeps them full. An input is declared
  `_pp` only when every use of it is half.
- **Order.** Texture fetches stay where the source puts them; arithmetic moves more freely, but named locals in
  the original's evaluation order fix most scheduling differences. A binary operation's operands often come out in
  reverse source order (`a * b` as `mul ..., b, a`); `dot(constant, v)` keeps the constant first; in `a*b + c*d`
  the second product becomes the `mul` and the first the `mad`.
- **Literal pool.** The compiler keeps every literal operand as an object in one list: a dozen of its own first
  (`1`, `0`, `-1`, ...), then the source's literals in inlined source order, dead code included, then the literals
  later passes create (folds, `lerp`/`pow` expansions, `static const` reads). It merges equal values several times by
  an unstable heapsort, keeping whichever copy the sort puts first; then it packs the values into `def` rows in
  instruction order, and numbers the rows by the list position of the earliest surviving object in each. So which
  copy of `0`, `1` or `-1` survives, and with it the row order, depends on every literal in the shader: the order is
  chaotic in the source, and a literal's spelling counts (`* 0.5` or `/ 2`, `0` or `0.0f`, int or float, operand
  order, how many copies a helper parameter's width makes).
- **Registers.** Vertex output registers follow the output struct's member order, with gaps for members not
  written, so each output layout is its own struct; inputs are packed in declaration order of the members used.
  Two struct members may share a semantic to read one interpolator at two precisions.
- **Idioms the original used.** Skinning indexes the bone array with a float, `blendIndices * 3` (an `int4` cast
  adds `slt` fix-ups). Point lights are nested `if (mLightData.z >= n)` blocks, not a loop with `break`. `x * flag`
  with a 0/1 compare becomes a select of constants; `2*a*b + c` becomes `dp2add`; `a*t + b*(1 - t)` with half
  operands becomes `lrp_pp` where `lerp()` with a float weight does not; `normalize(v).yxz` gives `dp3`/`rsq`/`mul`
  where a plain `normalize` gives `nrm`. A BRDF lookup is `tex2Dlod(s, coord.xyyy)`. The shadow filter fetches the
  middle row as two pairs, `float4(-1,0,0,0)` and `float4(0,0,1,0)`, which is why the centre tap is fetched twice.
  The sunlight runs the filter's two steps itself and blends its colour in each branch of the edge test (a colour
  `lrp` in both branches of the pak's sunlit shaders), and the BRDF materials write that blend's unshadowed level
  out by hand (`add_pp` and `mad_pp` where the others have one `lrp`). A tail the compiler copies into both
  branches is code the source repeats there: an early `return` gives a flag and a `cmp` after the `endif` instead.
- **Checks.** Every function is type-checked whether an entry point calls it or not, so shared defaults that name
  a member some materials lack sit behind a switch; flow checks such as reading an unset member (X4575) apply only
  to reachable code.

## Walls

As of 2026-12-12, all 885 entry points are written. 577 match both paks and 308 are parked. The markers give
the remaining difference for each entry point.

- **Literal pool order accounts for 296 shaders.** Only the order of the `def` rows and the corresponding
  constant register numbers differ. Both builds differ for 168 shaders, only `SHADERS.PAK` for 65 and only
  `SHADERSL.PAK` for 63. When comparing disassemblies, include references with source modifiers such as
  `c5_abs.y`. Missing these makes a row swap look like a register allocation difference. The byte comparison
  still requires the original numbering. Naming the basis directions separately lets the flat BRDF materials
  use just the first one. The compiler also distinguishes a local scale from a `const` scale, even when both
  fold to the same value.
- **Two matches were rejected as implausible code**, six shaders in all. One read a `const float3 minWeight = 0`
  per component as the floor of the lightmap basis weights in `MaterialLighting.hlsli` (`M_DTNM_PS_011`,
  `M_DTRCNM_PS_011`, and the low builds of `M_NMWBRDF_PS_021` and `M_RCNMWBRDF_PS_021`). The other was a
  `BRDF_HALF_RANGE` hook in `MaterialBRDF.hlsli` that only `M_NMWDBRDF` overrode with a `static const`
  (`M_NMWDBRDF_PS_041` and `PS_100`). Each ordered the literal pool as the paks do, which points at those two
  sites for whoever takes the six shaders up again.
- **Register allocation accounts for 11 shaders.** In the ten `M_GF` permutations without sunlight, the
  `cmp` after the fog-hole lookup selects fog depth and world height in opposite lanes. In
  `BFX_DepthOfField_PS_DOF_WriteDepth` the blur tap coordinates occupy different components of `r0` and `r1`.
- **One vertex shader has a different instruction sequence.** In `M_PART_N_VS_ParticleLit` the pak computes
  the cross product across four components and normalises with `dp3`, `rsq` and `mul`. The source gives a
  three-component cross product and `nrm`.
