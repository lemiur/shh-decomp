// shaderpak -- the game's shader paks (Engine\pak\pc\SHADERS.PAK and SHADERSL.PAK): list, unpack, disassemble.
//   shaderpak list <pak|game folder>... [--match <text>]
//       one row per shader: index, type, shader model, bytes, name
//   shaderpak extract <pak|game folder>... [--match <text>] [--out <dir>] [--raw]
//       writes each shader as <name>.pso or <name>.vso (the names the engine reads in loose-file mode) and, unless
//       --raw, its disassembly as <name>.asm, plus an index.tsv, into <dir>\<pak name> (default:
//       build\shaders\<pak name> in the checkout)
//   shaderpak disasm <file>...
//       prints the disassembly of compiled shader files (a .pso/.vso from a pak, or one fxc wrote)
//   shaderpak match [<file.hlsl>...] [--summary] [--diff <text> [--low]] [--out <dir>]
//       compiles each entry point the HLSL under shaders\ marks (every file, or the files named) and compares it
//       with the paks of config\shaders.tsv, found under game_dir; --summary prints only what needs attention,
//       --diff prints the disassembly of ours against the pak's for the first shader whose name contains the text
//       (with --low, our low-quality build against the low-quality pak's), and --out writes every shader it
//       compiled as <dir>\<name>.pso or .vso (the low-quality build as <dir>\low\<name>.pso)
// A game folder stands for the SHADERS*.PAK files under it. --match keeps the shaders whose name contains the text
// (case ignored). Exit status: 0, 1 when a shader is malformed or did not disassemble (match: when a claimed shader
// does not match both paks; the low-quality one only when the contract names its defines), 2 on a usage or input
// error.
//
// The format is the one TRndShaderPak::Open reads: a 16-byte header {"PAK_", version 1, entry count, 0}, then one
// 76-byte entry per shader {name[64], file position, size, type: 0 pixel, 1 vertex}, then the shaders. The name is
// the HLSL file and the entry point, joined by "_" (TRndShaderLib::LoadPixelShaderIntoSlot). A shader is Direct3D 9
// bytecode as the HLSL compiler wrote it. The disassembler is D3DDisassemble from d3dcompiler_47.dll (Windows 10
// and later), loaded at run time; it reads shader model 3.0 and prints each shader's constant table.
//
// match: a marker on an entry point's line claims that shader (docs\shaders.md):
//     float4 PS_Main0000(float2 texCoord : TEXCOORD0) : COLOR // SHADER: ps_3_0 PS_Main0000
//     // SHADER-STUB: ps_3_0 PS_Main1110 <reason>   parks it: compiled and compared, not counted
// The pak name is the file's name without its extension, "_", and the entry point. The compiler is
// D3DXCompileShaderFromFileA from the contract's D3DX DLL, loaded at run time, with the contract's flags.
#include "project.h"
#include "linediff.h"

#define COBJMACROS
#include <windows.h>
#pragma warning(push)
#pragma warning(disable : 4115) // d3dcompiler.h declares ID3D10Effect inside a parameter list (C)
#include <d3dcompiler.h>
#pragma warning(pop)
#include <stdlib.h>
#include <string.h>

enum { PAK_HEADER_SIZE = 16, PAK_ENTRY_SIZE = 76, PAK_NAME_SIZE = 64 };
enum { SHADER_PIXEL = 0, SHADER_VERTEX = 1 };

typedef struct {
    char name[PAK_NAME_SIZE + 1];
    uint32_t pos, size, type;
} PakEntry;

typedef struct {
    char *path;
    uint8_t *data;
    size_t size;
    VEC(PakEntry) entries;
} Pak;

static uint32_t rd32(const uint8_t *p)
{
    uint32_t v;
    memcpy(&v, p, 4);
    return v;
}

static void pak_load(const char *path, Pak *pak)
{
    memset(pak, 0, sizeof(*pak));
    pak->path = xstrdup(path);
    pak->data = read_file(path, &pak->size);
    if (!pak->data) die("cannot read %s", path);
    if (pak->size < PAK_HEADER_SIZE || memcmp(pak->data, "PAK_", 4)) die("%s: not a shader pak (no PAK_ header)", path);
    uint32_t version = rd32(pak->data + 4), count = rd32(pak->data + 8);
    if (version != 1) die("%s: pak version %u, expected 1", path, version);
    if ((uint64_t)count * PAK_ENTRY_SIZE + PAK_HEADER_SIZE > pak->size) die("%s: %u entries do not fit in the file", path, count);
    for (uint32_t i = 0; i < count; i++) {
        const uint8_t *e = pak->data + PAK_HEADER_SIZE + (size_t)i * PAK_ENTRY_SIZE;
        PakEntry entry;
        memcpy(entry.name, e, PAK_NAME_SIZE);
        entry.name[PAK_NAME_SIZE] = 0;
        entry.pos = rd32(e + PAK_NAME_SIZE);
        entry.size = rd32(e + PAK_NAME_SIZE + 4);
        entry.type = rd32(e + PAK_NAME_SIZE + 8);
        if (!entry.name[0]) die("%s: entry %u has no name", path, i);
        if ((uint64_t)entry.pos + entry.size > pak->size) die("%s: %s lies past the end of the file", path, entry.name);
        VEC_PUSH(pak->entries, entry);
    }
}

// The bytecode's version token: 'p' or 'v' and the shader model, or 0 when the data is not D3D9 shader bytecode.
static char shader_kind(const uint8_t *code, size_t size, unsigned *major, unsigned *minor)
{
    if (size < 8 || size % 4) return 0;
    uint32_t token = rd32(code);
    *major = (token >> 8) & 0xff;
    *minor = token & 0xff;
    if (token >> 16 == 0xffff) return 'p';
    if (token >> 16 == 0xfffe) return 'v';
    return 0;
}

// The compiler named in the constant table ("Microsoft (R) HLSL Shader Compiler ..."), or NULL. The table is a
// comment token (low word 0xfffe, length in dwords in the high word) whose data starts with "CTAB"; the creator is
// a string at the offset held in the table's second dword, counted from the table's start.
static char *shader_creator(const uint8_t *code, size_t size)
{
    size_t p = 4;
    while (p + 4 <= size) {
        uint32_t token = rd32(code + p);
        if ((token & 0xffff) != 0xfffe) break;
        size_t len = (size_t)((token >> 16) & 0x7fff) * 4;
        if (p + 4 + len > size) break;
        if (len >= 12 && !memcmp(code + p + 4, "CTAB", 4)) {
            const uint8_t *table = code + p + 8;
            size_t table_size = len - 4;
            uint32_t creator = rd32(table + 4);
            if (creator >= table_size) return NULL;
            const char *s = (const char *)table + creator;
            size_t n = strnlen(s, table_size - creator);
            return n < table_size - creator ? xstrndup(s, n) : NULL;
        }
        p += 4 + len;
    }
    return NULL;
}

// A pak name used as a file name: letters, digits, '_', '-' and '.', not starting with '.'. Anything else becomes
// '_' (the paks hold none; this keeps a damaged entry from naming a path outside the output folder).
static char *file_stem(const char *name, bool *changed)
{
    char *s = xstrdup(name);
    *changed = false;
    for (char *c = s; *c; c++) {
        bool ok = (*c >= 'a' && *c <= 'z') || (*c >= 'A' && *c <= 'Z') || (*c >= '0' && *c <= '9') || *c == '_' ||
                  *c == '-' || (*c == '.' && c != s);
        if (!ok) { *c = '_'; *changed = true; }
    }
    return s;
}

static bool contains_ci(const char *s, const char *text)
{
    size_t n = strlen(text);
    for (; *s; s++)
        if (!_strnicmp(s, text, n)) return true;
    return !n;
}

static pD3DDisassemble load_disassembler(void)
{
    HMODULE module = LoadLibraryA("d3dcompiler_47.dll");
    if (!module) return NULL;
    return (pD3DDisassemble)GetProcAddress(module, "D3DDisassemble");
}

// The disassembly text, or NULL (with the HRESULT) when D3DDisassemble refuses the bytecode.
static char *disassemble(pD3DDisassemble fn, const void *code, size_t size, HRESULT *result)
{
    ID3DBlob *blob = NULL;
    *result = fn(code, size, 0, NULL, &blob);
    if (FAILED(*result) || !blob) return NULL;
    size_t n = ID3D10Blob_GetBufferSize(blob);
    char *text = xmalloc(n + 1);
    memcpy(text, ID3D10Blob_GetBufferPointer(blob), n);
    while (n && !text[n - 1]) n--;
    text[n] = 0;
    ID3D10Blob_Release(blob);
    return text;
}

// The paks an argument names: the file itself, or the SHADERS*.PAK files under a folder.
static void add_paks(const char *arg, StrVec *paks)
{
    if (!dir_exists(arg)) {
        VEC_PUSH(*paks, xstrdup(arg));
        return;
    }
    static const char *const suffixes[] = {".pak"};
    StrVec files = {0};
    list_files(arg, suffixes, 1, &files);
    size_t found = 0;
    for (size_t i = 0; i < files.len; i++) {
        if (!_strnicmp(path_basename(files.data[i]), "SHADERS", 7)) { VEC_PUSH(*paks, files.data[i]); found++; }
        else free(files.data[i]);
    }
    VEC_FREE(files);
    if (!found) die("no SHADERS*.PAK under %s", arg);
}

static char *pak_stem(const char *path)
{
    char *stem = xstrdup(path_basename(path));
    char *dot = strrchr(stem, '.');
    if (dot) *dot = 0;
    for (char *c = stem; *c; c++)
        if (*c >= 'A' && *c <= 'Z') *c = (char)(*c - 'A' + 'a');
    return stem;
}

static int cmd_list(const Pak *pak, const char *match)
{
    int status = 0;
    printf("%s: %zu shaders\n", pak->path, pak->entries.len);
    for (size_t i = 0; i < pak->entries.len; i++) {
        const PakEntry *e = &pak->entries.data[i];
        if (match && !contains_ci(e->name, match)) continue;
        unsigned major = 0, minor = 0;
        char kind = shader_kind(pak->data + e->pos, e->size, &major, &minor);
        bool agrees = kind && (kind == 'v') == (e->type == SHADER_VERTEX);
        if (!agrees) status = 1;
        if (kind) printf("%5zu  %cs_%u_%u%s  %7u  %s\n", i, kind, major, minor, agrees ? " " : "!", e->size, e->name);
        else printf("%5zu  ?       !  %7u  %s\n", i, e->size, e->name);
    }
    return status;
}

typedef struct {
    char *text;
    size_t count;
} Tally;

typedef VEC(Tally) TallyVec;

static void tally_add(TallyVec *t, const char *text)
{
    for (size_t i = 0; i < t->len; i++)
        if (!strcmp(t->data[i].text, text)) { t->data[i].count++; return; }
    Tally row = {xstrdup(text), 1};
    VEC_PUSH(*t, row);
}

static int cmd_extract(const Project *p, const Pak *pak, const char *match, const char *out_root, bool raw,
                       pD3DDisassemble disasm)
{
    char *stem = pak_stem(pak->path);
    char *dir = out_root ? path_join(out_root, stem) : project_path(p, xsprintf("build\\shaders\\%s", stem));
    make_dirs(dir);
    VEC(char) index = {0};
    const char *header = "name\ttype\tmodel\tbytes\tpak_offset\tcompiler\n";
    for (const char *c = header; *c; c++) VEC_PUSH(index, *c);
    TallyVec models = {0};
    TallyVec creators = {0};
    size_t written = 0, disassembled = 0, failed = 0;
    for (size_t i = 0; i < pak->entries.len; i++) {
        const PakEntry *e = &pak->entries.data[i];
        if (match && !contains_ci(e->name, match)) continue;
        const uint8_t *code = pak->data + e->pos;
        unsigned major = 0, minor = 0;
        char kind = shader_kind(code, e->size, &major, &minor);
        if (!kind) {
            fprintf(stderr, "shaderpak: %s: %s is not D3D9 shader bytecode; skipped\n", pak->path, e->name);
            failed++;
            continue;
        }
        if ((kind == 'v') != (e->type == SHADER_VERTEX))
            fprintf(stderr, "shaderpak: %s: %s is a %cs but its entry says type %u\n", pak->path, e->name, kind, e->type);
        bool renamed;
        char *name = file_stem(e->name, &renamed);
        if (renamed) fprintf(stderr, "shaderpak: %s: entry %zu \"%s\" written as %s\n", pak->path, i, e->name, name);
        char *bin = path_join(dir, xsprintf("%s.%cso", name, kind == 'v' ? 'v' : 'p'));
        if (!write_file(bin, code, e->size)) die("cannot write %s", bin);
        written++;
        char *model = xsprintf("%cs_%u_%u", kind, major, minor);
        tally_add(&models, model);
        char *creator = shader_creator(code, e->size);
        tally_add(&creators, creator ? creator : "(no constant table)");
        char *row = xsprintf("%s\t%cs\t%s\t%u\t0x%x\t%s\n", e->name, kind, model, e->size, e->pos, creator ? creator : "");
        for (const char *c = row; *c; c++) VEC_PUSH(index, *c);
        if (!raw) {
            HRESULT result;
            char *text = disassemble(disasm, code, e->size, &result);
            if (text) {
                char *asm_path = path_join(dir, xsprintf("%s.asm", name));
                if (!write_file(asm_path, text, strlen(text))) die("cannot write %s", asm_path);
                disassembled++;
                free(asm_path);
                free(text);
            } else {
                fprintf(stderr, "shaderpak: %s: D3DDisassemble refused %s (0x%08lx)\n", pak->path, e->name, (unsigned long)result);
                failed++;
            }
        }
        free(row);
        free(creator);
        free(model);
        free(bin);
        free(name);
    }
    char *index_path = path_join(dir, "index.tsv");
    if (!write_file(index_path, index.data, index.len)) die("cannot write %s", index_path);
    printf("%s: %zu shaders written to %s", pak->path, written, dir);
    if (!raw) printf(", %zu disassembled", disassembled);
    printf("\n  models:");
    for (size_t i = 0; i < models.len; i++) printf(" %s %zu", models.data[i].text, models.data[i].count);
    printf("\n");
    for (size_t i = 0; i < creators.len; i++) printf("  compiler: %s (%zu)\n", creators.data[i].text, creators.data[i].count);
    return failed ? 1 : 0;
}

static int cmd_disasm(int argc, char **argv, pD3DDisassemble disasm)
{
    int status = 0;
    for (int i = 0; i < argc; i++) {
        size_t size;
        uint8_t *code = read_file(argv[i], &size);
        if (!code) die("cannot read %s", argv[i]);
        HRESULT result;
        char *text = disassemble(disasm, code, size, &result);
        if (argc > 1) printf("// %s\n", argv[i]);
        if (text) { fputs(text, stdout); fputc('\n', stdout); free(text); }
        else {
            fprintf(stderr, "shaderpak: D3DDisassemble refused %s (0x%08lx)\n", argv[i], (unsigned long)result);
            status = 1;
        }
        free(code);
    }
    return status;
}

// ---- match ----

// D3DX9's compile function and macro type, declared here because the DirectX SDK's d3dx9.h is not on the tools'
// include path. An ID3DXBuffer has an ID3DBlob's vtable (IUnknown, GetBufferPointer, GetBufferSize).
typedef struct {
    const char *Name;
    const char *Definition;
} D3DXMacro;
typedef HRESULT(WINAPI *D3DXCompileShaderFromFileFn)(const char *src_file, const D3DXMacro *defines, void *include,
                                                     const char *function, const char *profile, DWORD flags,
                                                     ID3DBlob **shader, ID3DBlob **errors, void **constant_table);

typedef struct {
    char *path;             // as given or found
    int line;
    bool stub;
    char *profile, *entry, *reason;
    char *pak_name;         // <file stem>_<entry>
} ShaderMarker;

typedef VEC(ShaderMarker) MarkerVec;

static char *next_token(char **s)
{
    while (**s == ' ' || **s == '\t') (*s)++;
    char *start = *s;
    while (**s && **s != ' ' && **s != '\t') (*s)++;
    return start == *s ? NULL : xstrndup(start, (size_t)(*s - start));
}

// "// SHADER: <profile> <entry>" and "// SHADER-STUB: <profile> <entry> [reason]", one per line.
static void scan_markers(const char *path, MarkerVec *out)
{
    size_t n;
    char *text = (char *)read_file(path, &n);
    if (!text) die("cannot read %s", path);
    char *stem = xstrdup(path_basename(path));
    char *dot = strrchr(stem, '.');
    if (dot) *dot = 0;
    int lineno = 0;
    for (char *line = text; line;) {
        char *nl = strchr(line, '\n');
        if (nl) *nl = 0;
        size_t len = strlen(line);
        if (len && line[len - 1] == '\r') line[len - 1] = 0; // a CRLF checkout: the entry point ends the line
        lineno++;
        char *tag = strstr(line, "// SHADER");
        if (tag && (starts_with(tag, "// SHADER:") || starts_with(tag, "// SHADER-STUB:"))) {
            ShaderMarker m = {0};
            m.path = xstrdup(path);
            m.line = lineno;
            m.stub = starts_with(tag, "// SHADER-STUB:");
            char *s = strchr(tag, ':') + 1;
            m.profile = next_token(&s);
            m.entry = next_token(&s);
            m.reason = xstrdup(trim(s));
            if (!m.profile || !m.entry) die("%s(%d): a marker needs a profile and an entry point", path, lineno);
            bool pixel = starts_with(m.profile, "ps_"), vertex = starts_with(m.profile, "vs_");
            if ((!pixel && !vertex) || (pixel && !starts_with(m.entry, "PS_")) || (vertex && !starts_with(m.entry, "VS_")))
                die("%s(%d): %s %s: a ps_ profile needs a PS_ entry point and a vs_ profile a VS_ one", path, lineno,
                    m.profile, m.entry);
            m.pak_name = xsprintf("%s_%s", stem, m.entry);
            VEC_PUSH(*out, m);
        }
        line = nl ? nl + 1 : NULL;
    }
    free(stem);
    free(text);
}

static const PakEntry *pak_find(const Pak *pak, const char *name)
{
    for (size_t i = 0; i < pak->entries.len; i++)
        if (!_stricmp(pak->entries.data[i].name, name)) return &pak->entries.data[i];
    return NULL;
}

static void pak_load_pinned(const Project *p, const char *rel, const char *sha256, Pak *pak)
{
    char *path = path_join(p->game_dir, rel);
    pak_load(path, pak);
    char *h = sha256_hex(pak->data, pak->size);
    if (strcmp(h, sha256)) die("%s: sha256 %s is not the contract's %s (config\\shaders.tsv)", path, h, sha256);
    free(h);
    free(path);
}

// "A=1;B" -> {{"A","1"}, {"B","1"}, {NULL,NULL}}; NULL for an empty list.
static D3DXMacro *parse_defines(const char *list)
{
    if (!*list) return NULL;
    VEC(D3DXMacro) defs = {0};
    char *copy = xstrdup(list);
    for (char *item = strtok(copy, ";"); item; item = strtok(NULL, ";")) {
        item = trim(item);
        if (!*item) continue;
        char *eq = strchr(item, '=');
        D3DXMacro m = {xstrdup(item), "1"};
        if (eq) { ((char *)m.Name)[eq - item] = 0; m.Definition = xstrdup(eq + 1); }
        VEC_PUSH(defs, m);
    }
    D3DXMacro end = {NULL, NULL};
    VEC_PUSH(defs, end);
    return defs.data;
}

typedef struct {
    uint8_t *code;
    size_t size;
    char *errors;           // the compiler's messages, or NULL
} Compiled;

static bool compile_entry(D3DXCompileShaderFromFileFn compile, const ShaderMarker *m, uint32_t flags,
                          const D3DXMacro *defines, Compiled *out)
{
    memset(out, 0, sizeof(*out));
    ID3DBlob *code = NULL, *errors = NULL;
    HRESULT hr = compile(m->path, defines, NULL, m->entry, m->profile, flags, &code, &errors, NULL);
    if (errors) {
        out->errors = xstrndup(ID3D10Blob_GetBufferPointer(errors), ID3D10Blob_GetBufferSize(errors));
        ID3D10Blob_Release(errors);
    }
    if (FAILED(hr) || !code) {
        if (!out->errors) out->errors = xsprintf("D3DXCompileShaderFromFileA failed (0x%08lx)", (unsigned long)hr);
        if (code) ID3D10Blob_Release(code);
        return false;
    }
    out->size = ID3D10Blob_GetBufferSize(code);
    out->code = xmalloc(out->size);
    memcpy(out->code, ID3D10Blob_GetBufferPointer(code), out->size);
    ID3D10Blob_Release(code);
    return true;
}

// "MATCH", "DIFF" (with where), or "MISSING" when the pak has no shader of that name.
static const char *compare_entry(const Pak *pak, const char *name, const Compiled *ours, char **detail)
{
    const PakEntry *e = pak_find(pak, name);
    if (!e) { *detail = xsprintf("%s has no shader %s", path_basename(pak->path), name); return "MISSING"; }
    const uint8_t *theirs = pak->data + e->pos;
    if (ours->size == e->size && !memcmp(ours->code, theirs, e->size)) {
        *detail = xsprintf("%zu bytes", ours->size);
        return "MATCH";
    }
    size_t n = ours->size < e->size ? ours->size : e->size, i = 0;
    while (i < n && ours->code[i] == theirs[i]) i++;
    *detail = xsprintf("ours %zu bytes, the pak's %u, first difference at byte %zu", ours->size, e->size, i);
    return "DIFF";
}

static char **split_lines(char *text, size_t *count)
{
    VEC(char *) lines = {0};
    for (char *line = text; line;) {
        char *nl = strchr(line, '\n');
        if (nl) *nl = 0;
        VEC_PUSH(lines, line);
        line = nl ? nl + 1 : NULL;
    }
    *count = lines.len;
    return lines.data;
}

// The two disassemblies, lines only in the pak's marked "-", lines only in ours "+".
static void print_disasm_diff(pD3DDisassemble disasm, const char *name, const Compiled *ours, const Pak *pak)
{
    const PakEntry *e = pak_find(pak, name);
    if (!e) return;
    HRESULT hr;
    char *a = disassemble(disasm, pak->data + e->pos, e->size, &hr), *b = disassemble(disasm, ours->code, ours->size, &hr);
    if (!a || !b) { fprintf(stderr, "shaderpak: D3DDisassemble refused %s\n", name); return; }
    bool *keep_a, *keep_b;
    size_t na, nb;
    if (!linediff_unchanged(a, b, &keep_a, &na) || !linediff_unchanged(b, a, &keep_b, &nb)) {
        fprintf(stderr, "shaderpak: the disassemblies of %s differ too much to compare\n", name);
        return;
    }
    size_t la, lb;
    char **lines_a = split_lines(a, &la), **lines_b = split_lines(b, &lb);
    printf("--- %s (%s)\n+++ ours\n", name, path_basename(pak->path));
    size_t i = 0, j = 0;
    while (i < la || j < lb) {
        if (i < la && i < na && !keep_a[i]) printf("- %s\n", lines_a[i++]);
        else if (j < lb && j < nb && !keep_b[j]) printf("+ %s\n", lines_b[j++]);
        else if (i < la && j < lb) { printf("  %s\n", lines_a[i++]); j++; }
        else if (i < la) printf("- %s\n", lines_a[i++]);
        else printf("+ %s\n", lines_b[j++]);
    }
    free(keep_a);
    free(keep_b);
    free(lines_a);
    free(lines_b);
    free(a);
    free(b);
}

// --out: <dir>\<name>.pso or .vso, and the low-quality build under <dir>\low.
static void write_compiled(const char *dir, const ShaderMarker *m, const Compiled *ours, const Compiled *ours_low)
{
    const char *ext = starts_with(m->profile, "vs_") ? "vso" : "pso";
    for (int low = 0; low < 2; low++) {
        const Compiled *code = low ? ours_low : ours;
        if (!code) continue;
        char *folder = low ? path_join(dir, "low") : xstrdup(dir);
        make_dirs(folder);
        char *name = xsprintf("%s.%s", m->pak_name, ext);
        char *path = path_join(folder, name);
        if (!write_file(path, code->code, code->size)) die("cannot write %s", path);
        free(path);
        free(name);
        free(folder);
    }
}

static int cmd_match(int argc, char **argv)
{
    bool summary = false;
    const char *diff = NULL;
    bool diff_low = false;
    const char *out_dir = NULL;
    StrVec files = {0};
    for (int i = 0; i < argc; i++) {
        if (!strcmp(argv[i], "--summary")) summary = true;
        else if (!strcmp(argv[i], "--diff") && i + 1 < argc) diff = argv[++i];
        else if (!strcmp(argv[i], "--low")) diff_low = true;
        else if (!strcmp(argv[i], "--out") && i + 1 < argc) out_dir = argv[++i];
        else if (!strncmp(argv[i], "--", 2)) die("match: unknown option %s", argv[i]);
        else VEC_PUSH(files, xstrdup(argv[i]));
    }
    Project p = {0};
    project_load(&p);
    ShaderContract c;
    if (!project_load_shaders(&p, &c)) die("no config\\shaders.tsv in %s", p.root);
    if (!*p.game_dir) die("no game_dir in config\\local.tsv: set it to an installed copy of the game (its Engine "
                          "folder holds the shader paks)");
    if (!files.len) {
        static const char *const suffixes[] = {".hlsl"};
        char *dir = project_path(&p, "shaders");
        if (dir_exists(dir)) list_files(dir, suffixes, 1, &files);
        free(dir);
    }
    MarkerVec markers = {0};
    if (diff_low && !diff) die("match: --low goes with --diff");
    for (size_t i = 0; i < files.len; i++) scan_markers(files.data[i], &markers);
    if (!markers.len) { printf("no shader markers under shaders\\\n"); return 0; }
    for (size_t i = 0; i < markers.len; i++)
        for (size_t j = i + 1; j < markers.len; j++)
            if (!_stricmp(markers.data[i].pak_name, markers.data[j].pak_name))
                die("%s(%d) and %s(%d) both mark %s", markers.data[i].path, markers.data[i].line, markers.data[j].path,
                    markers.data[j].line, markers.data[i].pak_name);

    HMODULE module = LoadLibraryA(c.compiler);
    D3DXCompileShaderFromFileFn compile =
        module ? (D3DXCompileShaderFromFileFn)GetProcAddress(module, "D3DXCompileShaderFromFileA") : NULL;
    if (!compile) die("%s with D3DXCompileShaderFromFileA not found: install it from the game's DirectX folder "
                      "(DXSETUP.exe) or the DirectX End-User Runtime", c.compiler);
    pD3DDisassemble disasm = diff ? load_disassembler() : NULL;
    if (diff && !disasm) die("D3DDisassemble not found (d3dcompiler_47.dll ships with Windows 10 and later)");
    Pak high, low;
    pak_load_pinned(&p, c.pak, c.pak_sha256, &high);
    pak_load_pinned(&p, c.pak_low, c.pak_low_sha256, &low);
    D3DXMacro *low_defines = parse_defines(c.low_defines);

    size_t claimed = 0, claimed_ok = 0, claimed_low_ok = 0, stubs = 0, stubs_ok = 0;
    bool diffed = false;
    for (size_t i = 0; i < markers.len; i++) {
        const ShaderMarker *m = &markers.data[i];
        if (m->stub) stubs++;
        else claimed++;
        Compiled ours, ours_low;
        if (!compile_entry(compile, m, c.flags, NULL, &ours)) {
            printf("ERROR %-5s %s\n", m->stub ? "stub" : "", m->pak_name);
            fprintf(stderr, "%s(%d): %s %s\n%s\n", m->path, m->line, m->profile, m->entry, ours.errors);
            continue;
        }
        char *creator = shader_creator(ours.code, ours.size);
        if (!creator || strcmp(creator, c.compiler_version))
            die("%s builds with \"%s\", not the contract's \"%s\"", c.compiler, creator ? creator : "(no constant table)",
                c.compiler_version);
        free(creator);
        bool low_ok = true;
        if (low_defines) low_ok = compile_entry(compile, m, c.flags, low_defines, &ours_low);
        else ours_low = ours;
        if (out_dir) write_compiled(out_dir, m, &ours, low_ok ? &ours_low : NULL);
        char *detail, *low_detail = NULL;
        const char *status = compare_entry(&high, m->pak_name, &ours, &detail);
        const char *low_status = low_ok ? compare_entry(&low, m->pak_name, &ours_low, &low_detail) : "ERROR";
        bool match = !strcmp(status, "MATCH");
        bool low_match = !strcmp(low_status, "MATCH");
        if (m->stub && match) stubs_ok++;
        if (!m->stub && match) claimed_ok++;
        if (!m->stub && low_match) claimed_low_ok++;
        // --summary: what needs attention, a claimed shader that does not match both paks (the low one only when
        // the contract knows the low-quality defines) or a parked one that now matches SHADERS.PAK.
        bool claimed_ok_here = match && (low_match || !low_defines);
        if (!summary || (m->stub ? match : !claimed_ok_here))
            printf("%-7s %-5s %s (%s; low %s)%s%s\n", status, m->stub ? "stub" : "", m->pak_name, detail, low_status,
                   m->stub && *m->reason ? " " : "", m->stub ? m->reason : "");
        if (diff && !diffed && contains_ci(m->pak_name, diff)) {
            if (diff_low && !low_ok)
                fprintf(stderr, "shaderpak: the low-quality build of %s did not compile\n", m->pak_name);
            else print_disasm_diff(disasm, m->pak_name, diff_low ? &ours_low : &ours, diff_low ? &low : &high);
            diffed = true;
        }
        free(detail);
        free(low_detail);
        if (low_defines && low_ok) free(ours_low.code);
        free(ours.code);
    }
    if (diff && !diffed) fprintf(stderr, "shaderpak: no marked shader's name contains \"%s\"\n", diff);
    printf("claimed %zu: %zu match %s, %zu match %s%s; parked %zu, %zu of them match\n", claimed, claimed_ok,
           path_basename(high.path), claimed_low_ok, path_basename(low.path),
           low_defines ? "" : " (low_defines unknown: built like the first)", stubs, stubs_ok);
    printf("%s: %zu of %zu shaders matched (%.1f%%)\n", path_basename(high.path), claimed_ok, high.entries.len,
           100.0 * (double)claimed_ok / (double)high.entries.len);
    return claimed_ok == claimed && (!low_defines || claimed_low_ok == claimed) ? 0 : 1;
}

static void usage(void)
{
    fprintf(stderr, "usage: shaderpak list <pak|game folder>... [--match <text>]\n"
                    "       shaderpak extract <pak|game folder>... [--match <text>] [--out <dir>] [--raw]\n"
                    "       shaderpak disasm <file>...\n"
                    "       shaderpak match [<file.hlsl>...] [--summary] [--diff <text> [--low]] [--out <dir>]\n");
    exit(2);
}

int main(int argc, char **argv)
{
    set_tool_name("shaderpak");
    if (argc >= 2 && !strcmp(argv[1], "match")) return cmd_match(argc - 2, argv + 2);
    if (argc < 3) usage();
    const char *cmd = argv[1];
    bool list = !strcmp(cmd, "list"), extract = !strcmp(cmd, "extract"), dis = !strcmp(cmd, "disasm");
    if (!list && !extract && !dis) usage();
    pD3DDisassemble disasm = NULL;
    if (dis) {
        disasm = load_disassembler();
        if (!disasm) die("D3DDisassemble not found (d3dcompiler_47.dll ships with Windows 10 and later)");
        return cmd_disasm(argc - 2, argv + 2, disasm);
    }
    const char *match = NULL, *out_root = NULL;
    bool raw = false;
    StrVec paks = {0};
    for (int i = 2; i < argc; i++) {
        if (!strcmp(argv[i], "--match") && i + 1 < argc) match = argv[++i];
        else if (!strcmp(argv[i], "--out") && i + 1 < argc && extract) out_root = argv[++i];
        else if (!strcmp(argv[i], "--raw") && extract) raw = true;
        else if (!strncmp(argv[i], "--", 2)) usage();
        else add_paks(argv[i], &paks);
    }
    if (!paks.len) usage();
    if (extract && !raw) {
        disasm = load_disassembler();
        if (!disasm) die("D3DDisassemble not found (d3dcompiler_47.dll ships with Windows 10 and later); --raw skips it");
    }
    Project p = {0};
    if (extract && !out_root) project_load(&p);
    int status = 0;
    for (size_t i = 0; i < paks.len; i++) {
        Pak pak;
        pak_load(paks.data[i], &pak);
        int s = list ? cmd_list(&pak, match) : cmd_extract(&p, &pak, match, out_root, raw, disasm);
        if (s > status) status = s;
        free(pak.data);
        VEC_FREE(pak.entries);
        free(pak.path);
    }
    return status;
}
