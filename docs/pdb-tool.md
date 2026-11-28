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
| `header <Name>...` | For each named class, struct, union or enum, a declaration meant to compile under C++98 / VC8, with its dependencies and home file. See below. |
| `find [-i] <pattern>` | Matching UDT and enum names (`class`/`struct`/`union`/`enum`, name, size; one row per name), then matching procedures (`proc` or `lproc`, name, module path). |
| `func <Name>` | For each S_GPROC32/S_LPROC32 named exactly `<Name>` (qualified, such as `TGO::FullFrameHasElapsed`): its module, `section:offset` with the RVA, the length and debug range, its type spelled as a signature, the out-of-class `definition` and in-class `declaration` lines (see below), the source file, the line range, its symbols, and its line table. |
| `at <hex-rva>` | The `func` output for the procedure whose code contains the RVA. |
| `procs <module-index>` | TSV with a header row: `rva	line_min	line_max	qname	definition`, for every procedure of one module, sorted by `line_min` (procedures without lines first), then by RVA. |
| `lines <Name>` | The line table only: a `# name  address  len  module` header, then `# file <path>`, then `offset<TAB>line` rows. |
| `globals [-i] <pattern>` | Matching S_GDATA32, S_LDATA32 and S_GTHREAD32/S_LTHREAD32 records (kind, address, name, declaration), S_PUB32 records (address, decorated name, undecorated name, `// function` flag) and S_CONSTANT records, all from the global symbol record stream. |
| `stats` | Container facts and record-kind histograms. It also prints every UDT definition and counts the places where the printer could not spell a type. |

**Patterns.** A `<pattern>` is a regular expression searched anywhere in the name. The supported syntax is `. [] [^] * + ? {m,n} | () ^ $`, plus `\d \w \s` and backslash escapes. A pattern that does not compile (for example `operator[]`) is matched as a plain substring, with a note on stderr. Matching is case-sensitive unless you pass `-i`. Names are qualified (`TGame::ExecFrame`), so `^TGame::` lists one class's procedures.

**`type` output.** The header comment gives the leaf kind and type index, the size, the member count, the unique (decorated) name, and the vtshape slot count. Bases are listed with their offsets, and virtual bases with the vbptr offset and vbtable index. The body keeps field-list order, which is declaration order, except that the overloads of one name are listed together, in reverse declaration order (`header` puts them back). Access labels are printed when the access changes. The body contains:

- data members, as `/* +0xOFF */ type name;`, or `/* +0xOFF bit N */ type name : width;` for bitfields;
- static members;
- the vfptr, as `/* +0x000 */ // vfptr, N-slot vtable`;
- methods, with `virtual`, `static`, `const`, `= 0` and their parameter types. A comment gives `vtbl +0xNN slot K` for each virtual a class introduces, and `override` for one it does not introduce. It also notes `this adjust`, `compiler-generated` and `pseudo` where they apply;
- nested types, as `enum X; // nested Outer::X`, and nested typedefs;
- friends;
- enumerators with their values.

Types are spelled from the TPI records. That covers pointers, references, `const`/`volatile` on both sides of `*`, arrays (the count is the array size divided by the element size), function pointers, bitfields, and template names as the PDB records them, such as `TArray<TString *>`. Constructors keep the PDB's method name, so a template's constructor reads `basic_ostream<char,std::char_traits<char> >(...)`.

**`header` output.** It starts with comment lines, in this order:

- `// <Name>: <leaf> 0x<ti>`.
- For a template instance, a note that the class template must be written by hand, since this is one instantiation's layout.
- `// home:`. This is the `.h`/`.hpp`/`.inl` file with the most C13 line entries among the procedures that implement the class's methods. If none of those procedures is in a header, it is `<dir>\<base>.h (guess)`, built from the `.cpp` that holds the most of them.
- `// parameter names: N of M methods have a body in the PDB`.
- `// needs:`. This lists the types that must be complete first: bases, by-value members (marked `(by value)`, `(template instance)` or `(nested)`) and every enum used (`(enum)`), because C++98 cannot forward-declare an enum.
- `// declared elsewhere`. This lists what is used only through a pointer or reference and cannot be declared here: other classes' nested types (`(nested)`), types in an anonymous namespace, and template instances with an address argument.
- `// check alignment:`, when the class is, or its members hold, a 16-byte vector type (below).
- A note that overloaded virtuals are in declaration order, when the class has such a group (below).

After those come the forward declarations for every other UDT used only through a pointer, a reference, a parameter, a return type or a static member:

- `struct X;`, with the recorded keyword, or `namespace physics { struct TPhantom; }`.
- `template <class T> struct TArray;` for a class template used only that way, once per template, with the recorded keyword and inside its namespace. The parameter list comes from the instance's name: one `class` parameter per type argument, and `int N<i>` for a numeric argument (`template <int N0> struct TBitField;`). The PDB records a non-type argument's value and not its type, so that `int` is a guess, and the line says so. A template with an instance in `// needs:` gets no declaration: its definition has to be included anyway.
- The classes that a template instance's arguments name. `TArray<TManager_Base *> m_dManager` cannot be written before `TManager_Base` is declared. The PDB keeps the arguments as text only, so each qualified name in them that the PDB knows as a type is declared (an enum goes to `// needs:`).

With these, a generated header compiles under VC8 once the types in `// needs:` are supplied (checked for `TGame`, `ICharacter`, `physics::TPhantom` and `scripting::TSequence`, with stand-in definitions of their needs).

Then comes one `// template instance X: size 0x.., members ...` line for each template instance needed by value, and then the definition. A class in a namespace is printed inside it (`namespace physics {`, `struct TPhantom ... {`, `} // namespace physics`), since `struct physics::TPhantom {` does not compile. A class nested in another class keeps its qualified name, under a `// nested in X` line: its definition belongs inside `X`.

The definition uses the recorded keyword, because `class` and `struct` mangle differently. It lists the bases with their access and keeps field-list order, with access labels as recorded:

- Data members end with a trailing `/* +0xOFF */` (or `/* +0xOFF bit N */`).
- Methods carry `virtual`, `static`, `const` and `= 0`. Their parameter names come from the implementing procedure `Class::Method` whose type index matches; failing that, one with the same return and argument-list types. A trailing comment gives `vtbl slot N` or `override`, then `file:line` of the body.
- **Overloads are in declaration order.** The PDB lists the overloads of one name in reverse declaration order (`TFileName::Set` is listed `(const TFileName&)`, `(const TString&)`, `(const char*)`; their bodies are at lines 444, 417 and 271). VC8 also gives an overload group its vtable slots in reverse declaration order, so the slots ascend in the PDB's list order. `header` reverses each group: the slot numbers of an overload group then descend down the page (`TArchive::operator<<`: slots 13 to 3), and the declaration compiles to the recorded vtable. Check it with `vtables.exe`. If a list ever disagreed with its slots, the slot-introducing overloads would be ordered by slot and marked `ordered by slot`; none of the 2,626 game classes checked (`T*`, `I*`, `SHV_*`, `Rnd*`, `FX*`, `Std*`) needs that. `type` still prints the PDB's own order.
- **`// check alignment`** follows a data member whose type is a 16-byte vector or matrix type, or holds one by value (`// check alignment (holds TVector)`). CodeView records no alignment: `TVector` is four floats in the PDB, but the PC build aligns it to 16 bytes, which moves the members after one (`TGame::m_earMatrix`). A type counts when all its scalars are `float` (or it is `__vector4` or `__m128`), its size is a multiple of 16, and no unpacked class in the PDB holds it by value at an offset that is not a multiple of 16: `TVector`, `TMatrix4`, `TQuat`, `TPlane`, `TRndColor` and the like. It is a comment only. Settle it with the PC bytes (`layout.exe`, the constructor's disassembly) and write `__declspec(align(16))` where they say so.
- Compiler-generated members are commented out as `// [compiler-generated]`. So are methods whose names cannot be spelled, as `// [unspellable]`: member-template instances and `` ` ``-named helpers.
- A template instance's constructors and destructor are spelled with the template's name.
- Nested UDTs are printed inside the class. Anonymous nested structs and unions are printed inline at the member that uses them, and anonymous enums where they are declared. A nested class used before its definition gets a forward declaration at the top of the class, under the default access. A nested enum used before its definition is moved to the top.
- A member that overlaps the previous one, outside a union, gets a `// overlaps ...` note. That usually means an anonymous union the PDB flattened.
- The definition ends with `}; // sizeof 0x..`.

**`func` symbols.** The symbols are listed in record order, indented by block scope (`block +0xOFF len 0xLEN` ... `end`). Each variable row is `param|local<TAB>regrel<TAB>r1+0x58<TAB>decl`, or `register<TAB>r3`, `bprel<TAB>bp+0x..`, or `local<TAB>flags`. Register numbers follow the CodeView PowerPC numbering, so 1 to 32 are `r0` to `r31` and 42 to 73 are `f0` to `f31`. A row is tagged `param` while the leading variables, at function scope, match `this` and the argument-list types in order. This is a heuristic, because these records carry no parameter flag. The listing also shows function-scope statics (`static`, with address and type), labels, S_FRAMEPROC (`frame`), local typedefs (S_UDT) and constants. Line offsets are relative to the start of the function. The compiler's hidden-line markers (0xFEEFEE, 0xF00F00) are dropped.

**`definition` and `declaration`.** The definition is `return-type Qualified::Name(params) const`, with no brace, no `static` or `virtual`, and no `this`. Constructors, destructors and conversion operators get no return type. Parameter names come from the `param` variables; a parameter the PDB does not name stays unnamed. The declaration uses the unqualified name and adds `static` (a member without `this`, or an S_LPROC32 free function), `virtual` and `= 0`, taken from the class's method record that has the same name and type index.

**Library.** The same data is available from `shhpdb` (`pdb.h`): `pdb_proc_at` (by RVA, using an index of every procedure built on first use), `pdb_module_procs`, `pdb_procs_named` and `pdb_proc_read`, which fill a `pdb_proc` (qualified name, RVA, length, module, source, definition, declaration, variables, lines, line range). `func`, `lines`, `at` and `procs` print from that structure. `pdb_header_begin`, `pdb_header_print` and `pdb_header_end` produce the `header` output. `pdb_udt_by_name` finds a definition by name; `pdb_udt_declared` also finds a class that the build only forward-declares.

**Lookup.** `func` and `lines` find procedures through the S_PROCREF/S_LPROCREF records in the global symbol stream. Only when those find nothing does `func` scan every module stream. When nothing matches, the command lists up to 20 procedures whose names contain the last name component.

**Not covered.** There is no OMAP translation (`section:offset` and RVA come straight from the section headers). C11 line records are not read. Column records are skipped. IPI and id records (S_GPROC32_ID) are read as procedures but are not resolved through IPI, because this PDB has none.
