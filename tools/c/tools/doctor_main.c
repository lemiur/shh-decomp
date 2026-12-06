// doctor -- is this machine ready to build and gate the project? Checks every input and program the tools need,
// one line each, and says how to fix what is missing. Nothing is changed.
//   doctor               every check; exit status 1 when a required one fails
//   doctor --get <key>   print one resolved path and nothing else (for scripts): root, main_root, local_tsv,
//                        retail_dir, retail_binary, retail_map, x360_dir, x360_pdb, x360_map, vc8_dir,
//                        include_extra, orig_root, game_dir
#include "project.h"

#include <windows.h>
#include <stdlib.h>
#include <string.h>

static int g_failed;

static void line(const char *status, const char *what, const char *detail)
{
    printf("%-8s %-22s %s\n", status, what, detail);
}

static void fail(const char *what, const char *detail)
{
    line("MISSING", what, detail);
    g_failed++;
}

// A file the contract pins by hash. An empty sha256 checks existence only.
static void check_file(const char *what, const char *path, const char *sha256, const char *fix)
{
    if (!file_exists(path)) {
        char *d = xsprintf("%s not found. %s", path, fix);
        fail(what, d);
        free(d);
        return;
    }
    if (!*sha256) { line("ok", what, path); return; }
    size_t n;
    uint8_t *data = read_file(path, &n);
    char *h = data ? sha256_hex(data, n) : xstrdup("(unreadable)");
    free(data);
    if (strcmp(h, sha256)) {
        char *d = xsprintf("%s has sha256 %s, not the contract's %s: a different release or a damaged copy", path,
                           h, sha256);
        line("WRONG", what, d);
        g_failed++;
        free(d);
    } else {
        char *d = xsprintf("%s (sha256 ok)", path);
        line("ok", what, d);
        free(d);
    }
    free(h);
}

static char *from_note(const char *path, const char *from)
{
    return xsprintf("%s (%s)", path, from);
}

static void check_vc8(const Project *p)
{
    char *cl = xsprintf("%s\\VC\\bin\\cl.exe", p->vc8_dir);
    if (!file_exists(cl)) {
        char *d = xsprintf("%s not found. Install Visual C++ 2005 with SP1 (14.00.50727.762), or set vc8_dir in "
                           "config\\local.tsv", cl);
        fail("VC8 compiler", d);
        free(d);
        free(cl);
        return;
    }
    // cl prints its banner to stderr and needs mspdb80.dll from Common7\IDE.
    char *path = xsprintf("%s\\VC\\bin;%s\\Common7\\IDE;C:\\Windows\\System32", p->vc8_dir, p->vc8_dir);
    char tmpdir[MAX_PATH], tmp[MAX_PATH];
    GetTempPathA(MAX_PATH, tmpdir);
    GetTempFileNameA(tmpdir, "shh", 0, tmp);
    char *cmd = xsprintf("\"%s\"", cl);
    run_process(cmd, NULL, tmp, NULL, path, NULL, NULL);
    char *out = (char *)read_file(tmp, NULL);
    DeleteFileA(tmp);
    if (!out) out = xstrdup("");
    char *nl = strpbrk(out, "\r\n");
    if (nl) *nl = 0;
    if (strstr(out, "14.00.50727.762")) {
        char *d = xsprintf("%s, 14.00.50727.762 (%s)", cl, p->vc8_dir_from);
        line("ok", "VC8 compiler", d);
        free(d);
    } else {
        char *d = xsprintf("%s says \"%s\"; the contract is VS 2005 SP1, 14.00.50727.762", cl, trim(out));
        line("WRONG", "VC8 compiler", d);
        g_failed++;
        free(d);
    }
    free(out);
    free(cmd);
    free(path);
    free(cl);
    char *inc = xsprintf("%s\\VC\\include\\stdio.h", p->vc8_dir);
    char *psdk = xsprintf("%s\\VC\\PlatformSDK\\Include\\windows.h", p->vc8_dir);
    if (file_exists(inc) && file_exists(psdk)) line("ok", "VC8 headers", "VC\\include, VC\\PlatformSDK\\Include");
    else {
        char *d = xsprintf("%s or %s not found: install VS 2005's C++ and Platform SDK components",
                           file_exists(inc) ? psdk : inc, file_exists(inc) ? "VC\\PlatformSDK" : "VC\\include");
        fail("VC8 headers", d);
        free(d);
    }
    free(inc);
    free(psdk);
}

static void check_dx(const Project *p)
{
    if (!*p->include_extra) {
        fail("DirectX headers", "no include_extra and no DXSDK_DIR: install the DirectX SDK (June 2010), or set "
                                "include_extra in config\\local.tsv to a folder holding d3d9.h");
        return;
    }
    char *h = path_join(p->include_extra, "d3d9.h");
    if (file_exists(h)) {
        char *d = from_note(p->include_extra, p->include_extra_from);
        line("ok", "DirectX headers", d);
        free(d);
    } else {
        char *d = xsprintf("%s not found (include_extra from %s)", h, p->include_extra_from);
        fail("DirectX headers", d);
        free(d);
    }
    free(h);
}

// The shader lane's inputs (config\shaders.tsv): the game's shader paks and the compiler. They are optional: the
// C++ gate needs neither, so a missing one is reported but does not make the machine "not ready".
static void check_shader_file(const char *what, const char *path, const char *sha256)
{
    size_t n;
    uint8_t *data = read_file(path, &n);
    if (!data) {
        char *d = xsprintf("%s not found (optional, for shaderpak match)", path);
        line("absent", what, d);
        free(d);
        return;
    }
    char *h = sha256_hex(data, n);
    free(data);
    char *d = strcmp(h, sha256) ? xsprintf("%s has sha256 %s, not the contract's %s", path, h, sha256)
                                : xsprintf("%s (sha256 ok)", path);
    line(strcmp(h, sha256) ? "WRONG" : "ok", what, d);
    free(d);
    free(h);
}

static void check_shaders(const Project *p)
{
    ShaderContract c;
    if (!project_load_shaders(p, &c)) return;
    if (!*p->game_dir) {
        line("absent", "game folder", "no game_dir in config\\local.tsv (optional: the shader paks, for shaderpak "
                                      "match)");
    } else {
        char *pak = path_join(p->game_dir, c.pak), *low = path_join(p->game_dir, c.pak_low);
        check_shader_file("shader pak", pak, c.pak_sha256);
        check_shader_file("shader pak (low)", low, c.pak_low_sha256);
        free(pak);
        free(low);
    }
    HMODULE compiler = LoadLibraryA(c.compiler);
    if (compiler) {
        line("ok", "shader compiler", c.compiler);
        FreeLibrary(compiler);
    } else {
        char *d = xsprintf("%s not found (optional, for shaderpak match): install it from the game's DirectX folder "
                           "(DXSETUP.exe) or the DirectX End-User Runtime", c.compiler);
        line("absent", "shader compiler", d);
        free(d);
    }
}

static void check_junction(const Project *p)
{
    if (!*p->orig_root) { line("ok", "original build path", "none (the contract compiles from the checkout)"); return; }
    DWORD a = GetFileAttributesA(p->orig_root);
    if (a == INVALID_FILE_ATTRIBUTES) {
        char *parent = path_dirname(p->orig_root);
        DWORD pa = GetFileAttributesA(parent);
        char *d;
        if (pa != INVALID_FILE_ATTRIBUTES && !(pa & FILE_ATTRIBUTE_DIRECTORY)) {
            d = xsprintf("%s is a file: the tools need it as a folder for the junction %s", parent, p->orig_root);
            line("WRONG", "original build path", d);
            g_failed++;
        } else {
            d = xsprintf("%s: the first gate run creates the junction (in %s)", p->orig_root, parent);
            line("ok", "original build path", d);
        }
        free(d);
        free(parent);
        return;
    }
    if (!(a & FILE_ATTRIBUTE_REPARSE_POINT)) {
        char *d = xsprintf("%s exists and is not a junction: the tools will not replace it; move it away", p->orig_root);
        line("WRONG", "original build path", d);
        g_failed++;
        free(d);
        return;
    }
    char *d = xsprintf("%s is a junction (a gate run points it at its own checkout)", p->orig_root);
    line("ok", "original build path", d);
    free(d);
}

static void check_tools(const Project *p)
{
    static const char *const tools[] = {"match", "gate", "rules", "report", "index", "disasm", "vtables", "sweep",
                                        "pdb", "skeleton", "layout", "doctor"};
    char *missing = xstrdup("");
    for (size_t i = 0; i < sizeof(tools) / sizeof(tools[0]); i++) {
        char *rel = xsprintf("build\\tools\\%s.exe", tools[i]);
        char *path = project_path(p, rel);
        if (!file_exists(path)) {
            char *t = xsprintf("%s%s%s", missing, *missing ? ", " : "", tools[i]);
            free(missing);
            missing = t;
        }
        free(path);
        free(rel);
    }
    if (*missing) {
        char *d = xsprintf("not built in this checkout: %s. Run tools\\build-tools.cmd", missing);
        fail("tools", d);
        free(d);
    } else line("ok", "tools", "build\\tools\\*.exe");
    free(missing);
}

static void check_git(const Project *p)
{
    int code;
    char *out = run_capture("git --version", NULL, &code);
    if (code) { fail("git", "git is not on PATH"); free(out); return; }
    char *v = xstrdup(trim(out));
    free(out);
    char *cmd = xsprintf("git -C \"%s\" config --get core.autocrlf", p->root);
    out = run_capture(cmd, NULL, &code);
    free(cmd);
    char *d = xsprintf("%s; core.autocrlf %s", v, code ? "unset" : trim(out));
    line("ok", "git", d);
    free(d);
    free(out);
    free(v);
}

static int get_key(const Project *p, const char *key)
{
    char *v = NULL;
    if (!strcmp(key, "root")) v = xstrdup(p->root);
    else if (!strcmp(key, "main_root")) v = xstrdup(p->main_root);
    else if (!strcmp(key, "local_tsv")) v = xstrdup(p->local_path ? p->local_path : "");
    else if (!strcmp(key, "retail_dir")) v = xstrdup(p->retail_dir);
    else if (!strcmp(key, "retail_binary")) v = project_retail_binary(p);
    else if (!strcmp(key, "retail_map")) v = project_retail_map(p);
    else if (!strcmp(key, "x360_dir")) v = xstrdup(p->x360_dir);
    else if (!strcmp(key, "x360_pdb")) v = path_join(p->x360_dir, "Slayer_r.pdb");
    else if (!strcmp(key, "x360_map")) v = path_join(p->x360_dir, "Slayer_r.map");
    else if (!strcmp(key, "vc8_dir")) v = xstrdup(p->vc8_dir);
    else if (!strcmp(key, "include_extra")) v = xstrdup(p->include_extra);
    else if (!strcmp(key, "orig_root")) v = xstrdup(p->orig_root);
    else if (!strcmp(key, "game_dir")) v = xstrdup(p->game_dir);
    if (!v) { fprintf(stderr, "doctor: unknown key '%s'\n", key); return 2; }
    printf("%s\n", v);
    free(v);
    return 0;
}

int main(int argc, char **argv)
{
    set_tool_name("doctor");
    Project p;
    if (argc == 3 && !strcmp(argv[1], "--get")) {
        project_load(&p);
        return get_key(&p, argv[2]);
    }
    if (argc != 1) {
        fprintf(stderr, "usage: doctor [--get <key>]\n");
        return 2;
    }
    project_load(&p);
    line("", "checkout", p.root);
    if (_stricmp(p.root, p.main_root)) line("", "main checkout", p.main_root);
    line("", "machine config", p.local_path ? p.local_path : "no config\\local.tsv (environment and defaults)");
    printf("\n");

    check_tools(&p);
    check_git(&p);
    char *bin = project_retail_binary(&p), *map = project_retail_map(&p);
    const char *retail_fix = "Extract it from your own copy of the PC release (tools\\setup.cmd), or set retail_dir "
                             "in config\\local.tsv";
    check_file("retail DLL", bin, p.binary_sha256, retail_fix);
    check_file("retail map", map, p.map_sha256, retail_fix);
    char *pdb = path_join(p.x360_dir, "Slayer_r.pdb"), *xmap = path_join(p.x360_dir, "Slayer_r.map");
    const char *x360_fix = "Extract it from the Xbox 360 June 2008 build (tools\\setup.cmd), or set x360_dir in "
                           "config\\local.tsv";
    check_file("X360 PDB", pdb, p.x360_pdb_sha256, x360_fix);
    check_file("X360 map", xmap, p.x360_map_sha256, x360_fix);
    check_vc8(&p);
    check_dx(&p);
    check_junction(&p);
    check_shaders(&p);
    free(bin);
    free(map);
    free(pdb);
    free(xmap);

    printf("\n%s\n", g_failed ? "Not ready: fix the lines above, then run doctor again." :
                                "Ready: build\\tools\\match.exe --all --summary, then build\\tools\\gate.exe.");
    return g_failed ? 1 : 0;
}
