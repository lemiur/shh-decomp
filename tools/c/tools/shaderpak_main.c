// shaderpak -- the game's shader paks (Engine\pak\pc\SHADERS.PAK and SHADERSL.PAK): list, unpack, disassemble.
//   shaderpak list <pak|game folder>... [--match <text>]
//       one row per shader: index, type, shader model, bytes, name
//   shaderpak extract <pak|game folder>... [--match <text>] [--out <dir>] [--raw]
//       writes each shader as <name>.pso or <name>.vso (the names the engine reads in loose-file mode) and, unless
//       --raw, its disassembly as <name>.asm, plus an index.tsv, into <dir>\<pak name> (default:
//       build\shaders\<pak name> in the checkout)
//   shaderpak disasm <file>...
//       prints the disassembly of compiled shader files (a .pso/.vso from a pak, or one fxc wrote)
// A game folder stands for the SHADERS*.PAK files under it. --match keeps the shaders whose name contains the text
// (case ignored). Exit status: 0, 1 when a shader is malformed or did not disassemble, 2 on a usage or input error.
//
// The format is the one TRndShaderPak::Open reads: a 16-byte header {"PAK_", version 1, entry count, 0}, then one
// 76-byte entry per shader {name[64], file position, size, type: 0 pixel, 1 vertex}, then the shaders. The name is
// the HLSL file and the entry point, joined by "_" (TRndShaderLib::LoadPixelShaderIntoSlot). A shader is Direct3D 9
// bytecode as the HLSL compiler wrote it. The disassembler is D3DDisassemble from d3dcompiler_47.dll (Windows 10
// and later), loaded at run time; it reads shader model 3.0 and prints each shader's constant table.
#include "project.h"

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

static void usage(void)
{
    fprintf(stderr, "usage: shaderpak list <pak|game folder>... [--match <text>]\n"
                    "       shaderpak extract <pak|game folder>... [--match <text>] [--out <dir>] [--raw]\n"
                    "       shaderpak disasm <file>...\n");
    exit(2);
}

int main(int argc, char **argv)
{
    set_tool_name("shaderpak");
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
