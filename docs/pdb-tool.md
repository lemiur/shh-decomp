# pdb.exe: the Xbox 360 PDB reader

`build/tools/pdb.exe` reads `_extracted/X360/Slayer_r.pdb`, the MSF 7.00 PDB of the Xbox 360 build (MSVC 14.00, PowerPC). This PDB is the evidence for class layouts, member names, signatures, parameter and local names, source paths and statement line numbers. The source lives in `tools/c/lib/pdb/` (the library `shhpdb`) and `tools/c/tools/pdb_main.c`. Build it with `tools\build-tools.cmd`, or build this target alone with `cmake --build build/tools-cmake --target pdb`.

```
pdb.exe <pdbfile> <command> [args]
```

Output is UTF-8 text with LF line endings on stdout. Errors and "not found" messages go to stderr. The exit code is 0 on success, 1 when nothing matched, and 2 on a usage or file error.

| command | prints |
|---|---|
| `modules` | TSV with a header row: `index	module_path	obj_basename	primary_source`. `index` is the 0-based DBI module index. `obj_basename` is the file name of `module_path`. `primary_source` is the `.cpp`/`.c`/`.cxx` file with the most C13 line entries in the module, taken from its file-checksum subsection and `/names`. It is empty when there is no such file (for example the precompiled-header objects, or modules with no lines). |
| `type <Name>` | A C++ declaration of every non-forward-reference class, struct, union or enum whose name is exactly `<Name>`. See below. |
| `find [-i] <pattern>` | Matching UDT and enum names (`class`/`struct`/`union`/`enum`, name, size; one row per name), then matching procedures (`proc` or `lproc`, name, module path). |
| `func <Name>` | For each S_GPROC32/S_LPROC32 named exactly `<Name>` (qualified, such as `TGO::FullFrameHasElapsed`): its module, `section:offset` with the RVA, the length and debug range, its type spelled as a signature, the source file, its symbols, and its line table. |
| `lines <Name>` | The line table only: a `# name  address  len  module` header, then `# file <path>`, then `offset<TAB>line` rows. |
| `globals [-i] <pattern>` | Matching S_GDATA32, S_LDATA32 and S_GTHREAD32/S_LTHREAD32 records (kind, address, name, declaration), S_PUB32 records (address, decorated name, undecorated name, `// function` flag) and S_CONSTANT records, all from the global symbol record stream. |
| `stats` | Container facts and record-kind histograms. It also prints every UDT definition and counts the places where the printer could not spell a type. |

**Patterns.** A `<pattern>` is a regular expression searched anywhere in the name. The supported syntax is `. [] [^] * + ? {m,n} | () ^ $`, plus `\d \w \s` and backslash escapes. A pattern that does not compile (for example `operator[]`) is matched as a plain substring, with a note on stderr. Matching is case-sensitive unless you pass `-i`. Names are qualified (`TGame::ExecFrame`), so `^TGame::` lists one class's procedures.

**`type` output.** The header comment gives the leaf kind and type index, the size, the member count, the unique (decorated) name, and the vtshape slot count. Bases are listed with their offsets, and virtual bases with the vbptr offset and vbtable index. The body keeps field-list order, which is declaration order. Access labels are printed when the access changes. The body contains:

- data members, as `/* +0xOFF */ type name;`, or `/* +0xOFF bit N */ type name : width;` for bitfields;
- static members;
- the vfptr, as `/* +0x000 */ // vfptr, N-slot vtable`;
- methods, with `virtual`, `static`, `const`, `= 0` and their parameter types. A comment gives `vtbl +0xNN slot K` for each virtual a class introduces, and `override` for one it does not introduce. It also notes `this adjust`, `compiler-generated` and `pseudo` where they apply;
- nested types, as `enum X; // nested Outer::X`, and nested typedefs;
- friends;
- enumerators with their values.

Types are spelled from the TPI records. That covers pointers, references, `const`/`volatile` on both sides of `*`, arrays (the count is the array size divided by the element size), function pointers, bitfields, and template names as the PDB records them, such as `TArray<TString *>`. Constructors keep the PDB's method name, so a template's constructor reads `basic_ostream<char,std::char_traits<char> >(...)`.

**`func` symbols.** The symbols are listed in record order, indented by block scope (`block +0xOFF len 0xLEN` ... `end`). Each variable row is `param|local<TAB>regrel<TAB>r1+0x58<TAB>decl`, or `register<TAB>r3`, `bprel<TAB>bp+0x..`, or `local<TAB>flags`. Register numbers follow the CodeView PowerPC numbering, so 1 to 32 are `r0` to `r31` and 42 to 73 are `f0` to `f31`. A row is tagged `param` while the leading variables, at function scope, match `this` and the argument-list types in order. This is a heuristic, because these records carry no parameter flag. The listing also shows function-scope statics (`static`, with address and type), labels, S_FRAMEPROC (`frame`), local typedefs (S_UDT) and constants. Line offsets are relative to the start of the function. The compiler's hidden-line markers (0xFEEFEE, 0xF00F00) print as `hidden`.

**Lookup.** `func` and `lines` find procedures through the S_PROCREF/S_LPROCREF records in the global symbol stream. Only when those find nothing does `func` scan every module stream. When nothing matches, the command lists up to 20 procedures whose names contain the last name component.

**Not covered.** There is no OMAP translation (`section:offset` and RVA come straight from the section headers). C11 line records are not read. Column records are skipped. IPI and id records (S_GPROC32_ID) are read as procedures but are not resolved through IPI, because this PDB has none.
