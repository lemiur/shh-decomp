# Silent Hill: Homecoming decompilation

A matching decompilation of *Silent Hill: Homecoming* (PC, 2008). The target is the retail game DLL
`g_SilentHill.sgl` (2008-10-22). Its game code was compiled with Visual C++ 2005 SP1 and the optimiser off. The
Xbox 360 June 2008 prototype's PDB supplies the original names, types and source lines.

- [AGENTS.md](AGENTS.md): how the project works (toolchain, annotations, byte gate, code rules, style profile).
- [docs/target.md](docs/target.md): why this binary was chosen over the Xbox 360 and PS3 builds.
- [docs/tools.md](docs/tools.md): the C tools.

## Quick start

```bat
tools\build-tools.cmd
build\tools\index.exe summary
build\tools\match.exe --all --summary
build\tools\gate.exe
```

Requirements:
- Visual Studio 2026, to build the tools;
- Visual C++ 2005 SP1 at `C:\Program Files (x86)\Microsoft Visual Studio 8`;
- the retail files in `_extracted\WIN` (from `[WIN] Silent Hill - Homecoming [2008-10-22] (MAP).7z`);
- the Xbox 360 prototype in `_extracted\X360`.

`config/local.example.tsv` shows how to point elsewhere.

## Local resources on this machine

| what | where |
|---|---|
| Ghidra | `E:\Pecan-MAIN-863\ghidra_12.1.3_PUBLIC` |
| Xbox 360 XDKs | `E:\xboxXDKs\xdkcollection` (compilers for the X360 build: `_tools\xdk6534`, `_tools\xdk6274`, `_tools\xdk6132`) |
| Xenia | `E:\Downloads\xenia_manager(1)\Emulators\Xenia Canary` |
| RPCS3 | `E:\Games\Resistance - Fall of Man` |
| VC 2005 RTM compiler | `E:\vc8-decomp\ref-rtm` |

The repository holds no game executable, asset or data, and no original source code.
