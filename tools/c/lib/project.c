// project.c -- see project.h.
#include "project.h"

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static char *find_root(void)
{
    const char *env = getenv("SHH_ROOT");
    if (env && *env) return path_norm(env);
    char cwd[MAX_PATH];
    GetCurrentDirectoryA(MAX_PATH, cwd);
    char *d = xstrdup(cwd);
    for (;;) {
        char *probe = path_join(d, "config\\target.tsv");
        bool ok = file_exists(probe);
        free(probe);
        if (ok) return d;
        char *up = path_dirname(d);
        if (!strcmp(up, d) || strlen(up) <= 3) { free(up); break; }
        free(d);
        d = up;
    }
    die("not inside the checkout (no config\\target.tsv above %s); set SHH_ROOT", cwd);
    return NULL;
}

// key<TAB>value lines; '#' comments. Returns false when the file is missing.
static bool read_kv(const char *path, StrMap *keys, StrVec *vals)
{
    size_t n;
    char *text = (char *)read_file(path, &n);
    if (!text) return false;
    for (char *line = strtok(text, "\r\n"); line; line = strtok(NULL, "\r\n")) {
        if (line[0] == '#') continue;
        char *tab = strchr(line, '\t');
        if (!tab) continue;
        *tab = 0;
        char *k = trim(line), *v = trim(tab + 1);
        VEC_PUSH(*vals, xstrdup(v));
        strmap_put(keys, k, (int64_t)vals->len - 1);
    }
    free(text);
    return true;
}

static char *kv(const StrMap *keys, const StrVec *vals, const char *k, const char *def)
{
    int64_t i;
    if (strmap_get(keys, k, &i)) return xstrdup(vals->data[i]);
    if (!def) die("config: missing key '%s'", k);
    return xstrdup(def);
}

// A machine path: local.tsv's value, else the environment's (env_name, when the caller found one), else the default.
static char *local_or(const StrMap *keys, const StrVec *vals, const char *k, const char *env_name, const char *def,
                      const char **from)
{
    int64_t i;
    if (strmap_get(keys, k, &i)) { *from = "local.tsv"; return xstrdup(vals->data[i]); }
    *from = env_name ? env_name : "default";
    return xstrdup(def);
}

// The directory an environment variable names, without its trailing separator and `up` components; NULL when
// the variable is unset or empty.
static char *env_dir(const char *name, int up)
{
    const char *env = getenv(name);
    if (!env || !*env) return NULL;
    char *d = path_norm(env);
    size_t n = strlen(d);
    while (n > 3 && d[n - 1] == '\\') d[--n] = 0;
    for (; up > 0; up--) {
        char *parent = path_dirname(d);
        free(d);
        d = parent;
    }
    return d;
}

static char *main_checkout(const char *root)
{
    char *cmd = xsprintf("git -C \"%s\" rev-parse --path-format=absolute --git-common-dir", root);
    int code;
    char *out = run_capture(cmd, NULL, &code);
    free(cmd);
    char *t = trim(out);
    char *res = NULL;
    if (code == 0 && *t) {
        char *norm = path_norm(t);
        res = path_dirname(norm); // <main>\.git -> <main>
        free(norm);
    }
    free(out);
    return res ? res : xstrdup(root);
}

void project_load(Project *p)
{
    memset(p, 0, sizeof(*p));
    p->root = find_root();
    p->main_root = main_checkout(p->root);
    StrMap k = {0};
    StrVec v = {0};
    char *tp = path_join(p->root, "config\\target.tsv");
    if (!read_kv(tp, &k, &v)) die("cannot read %s", tp);
    free(tp);
    p->module = kv(&k, &v, "module", NULL);
    p->binary = kv(&k, &v, "binary", NULL);
    p->binary_sha256 = kv(&k, &v, "binary_sha256", NULL);
    p->map_name = kv(&k, &v, "map", NULL);
    p->map_sha256 = kv(&k, &v, "map_sha256", NULL);
    p->cflags = kv(&k, &v, "cflags", NULL);
    p->orig_root = kv(&k, &v, "orig_root", "");
    p->include_dirs = kv(&k, &v, "include_dirs", "");
    char *ib = kv(&k, &v, "image_base", NULL);
    if (!parse_hex_u32(ib, &p->image_base)) die("config: bad image_base");
    free(ib);
    p->x360_pdb_sha256 = kv(&k, &v, "x360_pdb_sha256", "");
    p->x360_map_sha256 = kv(&k, &v, "x360_map_sha256", "");
    strmap_free(&k);
    // local.tsv: this checkout's, else the main checkout's; else the environment, else defaults.
    StrMap lk = {0};
    StrVec lv = {0};
    char *lp = path_join(p->root, "config\\local.tsv");
    if (!read_kv(lp, &lk, &lv)) {
        free(lp);
        lp = path_join(p->main_root, "config\\local.tsv");
        if (!read_kv(lp, &lk, &lv)) { free(lp); lp = NULL; }
    }
    p->local_path = lp;
    char *def_retail = path_join(p->main_root, "_extracted\\WIN");
    p->retail_dir = local_or(&lk, &lv, "retail_dir", NULL, def_retail, &p->retail_dir_from);
    // VS80COMNTOOLS, set by the VS 2005 installer, is "<vc8_dir>\Common7\Tools\".
    char *def_vc8 = env_dir("VS80COMNTOOLS", 2);
    p->vc8_dir = local_or(&lk, &lv, "vc8_dir", def_vc8 ? "VS80COMNTOOLS" : NULL,
                          def_vc8 ? def_vc8 : "C:\\Program Files (x86)\\Microsoft Visual Studio 8", &p->vc8_dir_from);
    // DXSDK_DIR, set by the DirectX SDK installer, is the SDK's root.
    char *dx = env_dir("DXSDK_DIR", 0), *def_dx = dx ? path_join(dx, "Include") : NULL;
    p->include_extra = local_or(&lk, &lv, "include_extra", def_dx ? "DXSDK_DIR" : NULL, def_dx ? def_dx : "",
                                &p->include_extra_from);
    char *def_x360 = path_join(p->main_root, "_extracted\\X360");
    p->x360_dir = local_or(&lk, &lv, "x360_dir", NULL, def_x360, &p->x360_dir_from);
    free(def_x360);
    free(def_retail);
    free(def_vc8);
    free(dx);
    free(def_dx);
    strmap_free(&lk);
}

char *project_path(const Project *p, const char *rel) { return path_join(p->root, rel); }
char *project_retail_binary(const Project *p) { return path_join(p->retail_dir, p->binary); }
char *project_retail_map(const Project *p) { return path_join(p->retail_dir, p->map_name); }

void project_load_retail(const Project *p, PeImage *pe, MapFile *map)
{
    char *bp = project_retail_binary(p), *mp = project_retail_map(p);
    pe_load(pe, bp);
    char *h = sha256_hex(pe->data, pe->size);
    if (strcmp(h, p->binary_sha256)) die("%s: sha256 %s is not the contract's %s", bp, h, p->binary_sha256);
    free(h);
    size_t n;
    uint8_t *md = read_file(mp, &n);
    if (!md) die("cannot read %s", mp);
    h = sha256_hex(md, n);
    if (strcmp(h, p->map_sha256)) die("%s: sha256 %s is not the contract's %s", mp, h, p->map_sha256);
    free(h);
    free(md);
    map_load(map, mp);
    if (map->timestamp != pe->timestamp) die("map timestamp %08x != image timestamp %08x", map->timestamp, pe->timestamp);
    free(bp);
    free(mp);
}

static char *rel_path(const Project *p, const char *path)
{
    size_t n = strlen(p->root);
    if (!_strnicmp(path, p->root, n) && (path[n] == '\\' || path[n] == '/')) return xstrdup(path + n + 1);
    return xstrdup(path);
}

void annotations_scan(const Project *p, const char *path, AnnVec *out)
{
    size_t n;
    char *text = (char *)read_file(path, &n);
    if (!text) die("cannot read %s", path);
    char *rel = rel_path(p, path);
    char *tags[3];
    tags[0] = xsprintf("// FUNCTION: %s ", p->module);
    tags[1] = xsprintf("// STUB: %s ", p->module);
    tags[2] = xsprintf("// GLOBAL: %s ", p->module);
    int lineno = 0;
    int64_t open = -1;          // marker awaiting its definition line (a marker on a line of its own)
    int64_t pend = -1;          // marker a "// MATCH-PENDING:" line directly below may apply to
    for (char *line = text; line;) {
        char *nl = strchr(line, '\n');
        if (nl) *nl = 0;
        lineno++;
        char *l = trim(line);
        // A marker is a line of its own, or a trailing comment on the definition line
        // ("unsigned int TGO::GetSceneVersion() // FUNCTION: SHH 0x102115c0"), which keeps line-faithful layouts
        // intact. One line may carry several markers: a macro invocation that defines several functions.
        bool marker = false;
        char *code_end = NULL;
        size_t first_new = out->len;
        char *marker_at[64];
        int nmarker = 0;
        for (char *pos = l;;) {
            char *at = NULL;
            int kind = -1;
            for (int k = 0; k < 3; k++) {
                char *h = strstr(pos, tags[k]);
                if (h && (!at || h < at)) { at = h; kind = k; }
            }
            if (!at) break;
            if (!code_end) code_end = at;
            Annotation a = {0};
            a.kind = (AnnKind)kind;
            char *addr = at + strlen(tags[kind]);
            char *end = addr;
            while (*end && !isspace((unsigned char)*end)) end++;
            char saved = *end;
            *end = 0;
            if (!parse_hex_u32(addr, &a.va)) die("%s:%d: bad address in marker", rel, lineno);
            *end = saved;
            // "0x<VA> static <name>": a file-static function, found in the object by name.
            char *word = end;
            while (*word == ' ' || *word == '\t') word++;
            if (kind != ANN_GLOBAL && starts_with(word, "static") && (word[6] == ' ' || word[6] == '\t')) {
                char *name = word + 6;
                while (*name == ' ' || *name == '\t') name++;
                char *name_end = name;
                while (*name_end && !isspace((unsigned char)*name_end)) name_end++;
                if (name_end == name || starts_with(name, "//"))
                    die("%s:%d: a static marker names its function (\"0x%08x static <name>\")", rel, lineno, a.va);
                a.static_name = xstrndup(name, (size_t)(name_end - name));
                end = name_end;
            }
            a.file = xstrdup(rel);
            a.line = lineno;
            VEC_PUSH(*out, a);
            if (nmarker < 64) marker_at[nmarker++] = at;
            marker = true;
            pos = end;
        }
        if (marker) {
            // A trailing "// MATCH-PENDING: <rule>, <reason>" applies to the marker just before it on the line
            // ("... // FUNCTION: SHH 0x... // MATCH-PENDING: R4, ..."); it runs to the next marker or the end.
            for (char *q = strstr(l, "// MATCH-PENDING:"); q; q = strstr(q + 1, "// MATCH-PENDING:")) {
                int owner = -1;
                for (int k = 0; k < nmarker; k++)
                    if (marker_at[k] < q) owner = k;
                if (owner < 0) continue;
                char *text_end = q + strlen(q);
                for (int k = owner + 1; k < nmarker; k++)
                    if (marker_at[k] > q) { text_end = marker_at[k]; break; }
                char *t = xstrndup(q + 17, (size_t)(text_end - q - 17));
                out->data[first_new + (size_t)owner].pending = xstrdup(trim(t));
                free(t);
            }
            char *sig = NULL;
            if (code_end != l) {
                *code_end = 0;
                sig = trim(l);
            }
            for (size_t k = first_new; k < out->len; k++) out->data[k].signature = sig ? xstrdup(sig) : NULL;
            open = (!sig && out->len == first_new + 1) ? (int64_t)out->len - 1 : -1;
            pend = out->len == first_new + 1 ? (int64_t)out->len - 1 : -1;
        } else {
            // A "// MATCH-PENDING:" line directly below a single marker (own-line or trailing) applies to it.
            if (pend >= 0 && starts_with(l, "// MATCH-PENDING:") && !out->data[pend].pending)
                out->data[pend].pending = xstrdup(trim(l + 17));
            if (open >= 0 && *l && !starts_with(l, "//")) { out->data[open].signature = xstrdup(l); open = -1; }
            if (!starts_with(l, "// MATCH-PENDING:")) pend = -1;
        }
        line = nl ? nl + 1 : NULL;
    }
    for (int k = 0; k < 3; k++) free(tags[k]);
    free(rel);
    free(text);
}

void project_units(const Project *p, StrVec *out)
{
    static const char *const suf[] = {".cpp", ".c"};
    char *src = project_path(p, "src");
    StrVec abs = {0};
    list_files(src, suf, 2, &abs);
    for (size_t i = 0; i < abs.len; i++) { VEC_PUSH(*out, rel_path(p, abs.data[i])); free(abs.data[i]); }
    VEC_FREE(abs);
    free(src);
}

void project_headers(const Project *p, StrVec *out)
{
    static const char *const suf[] = {".h", ".hpp", ".inl"};
    const char *dirs[] = {"include", "src"};
    for (int d = 0; d < 2; d++) {
        char *dir = project_path(p, dirs[d]);
        StrVec abs = {0};
        list_files(dir, suf, 3, &abs);
        for (size_t i = 0; i < abs.len; i++) { VEC_PUSH(*out, rel_path(p, abs.data[i])); free(abs.data[i]); }
        VEC_FREE(abs);
        free(dir);
    }
}

// The unit's directives in its first 40 lines: "// flags:", "// path:" and any number of "// include:" (an original
// include directory of the unit's own project, spelled as that project spelled it; searched before include_dirs).
static void unit_options(const char *src_path, bool use_flags, char **flags, char **path, char **includes)
{
    char *text = (char *)read_file(src_path, NULL);
    char *line = text;
    for (int lineno = 1; line && lineno <= 40; lineno++) {
        char *nl = strchr(line, '\n');
        if (nl) *nl = '\0';
        char *l = trim(line);
        if (use_flags && !*flags && starts_with(l, "// flags:")) *flags = xstrdup(trim(l + 9));
        if (starts_with(l, "// path:")) {
            if (*path) die("%s:%d: duplicate // path: directive", src_path, lineno);
            *path = xstrdup(trim(l + 8));
        }
        if (starts_with(l, "// include:")) {
            char *t = xsprintf("%s /I\"%s\"", *includes ? *includes : "", trim(l + 11));
            free(*includes);
            *includes = t;
        }
        line = nl ? nl + 1 : NULL;
    }
    free(text);
}

// ---- original build paths ------------------------------------------------------------------------------------------
// The game's asserts embed __FILE__, which is the path the original build gave cl ("c:\slayer\PC\Slayer\Standard\
// StdFileName.cpp"). To reproduce it without source changes, the driver compiles units through a junction at the
// original root (orig_root, "c:\slayer\PC") that points at this checkout's src folder. One junction serves one
// checkout at a time: a process takes an exclusive lock file beside it before (re)pointing it and keeps the lock until
// it exits, so tool runs from different checkouts wait for each other.

static INIT_ONCE g_orig_once = INIT_ONCE_STATIC_INIT;
static bool g_orig_ok;

static char *resolved_path(const char *path)
{
    HANDLE h = CreateFileA(path, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING,
                           FILE_FLAG_BACKUP_SEMANTICS, NULL);
    if (h == INVALID_HANDLE_VALUE) return NULL;
    char buf[1024];
    DWORD n = GetFinalPathNameByHandleA(h, buf, sizeof(buf), FILE_NAME_NORMALIZED);
    CloseHandle(h);
    return (n && n < sizeof(buf)) ? xstrdup(buf) : NULL;
}

static BOOL CALLBACK orig_setup(PINIT_ONCE once, PVOID param, PVOID *ctx)
{
    (void)once;
    (void)ctx;
    const Project *p = param;
    char *parent = path_dirname(p->orig_root);
    make_dirs(parent);
    char *lock = path_join(parent, ".shh-junction.lock");
    bool said = false;
    HANDLE h;
    // The first to ask after a release gets the lock, so a process asks more often the longer it has waited.
    ULONGLONG since = GetTickCount64();
    while ((h = CreateFileA(lock, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL)) ==
           INVALID_HANDLE_VALUE) {
        if (!said) { fprintf(stderr, "waiting for %s (another tool run is compiling through it)\n", p->orig_root); said = true; }
        Sleep((DWORD)(5 + 245 / (1 + (GetTickCount64() - since) / 30000)));
    }
    // h stays open for the life of the process: that is the lock.
    char *src = project_path(p, "src");
    char *want = resolved_path(src), *have = resolved_path(p->orig_root);
    if (!want) die("cannot resolve %s", src);
    if (!have || _stricmp(have, want)) {
        DWORD a = GetFileAttributesA(p->orig_root);
        if (a != INVALID_FILE_ATTRIBUTES) {
            if (!(a & FILE_ATTRIBUTE_REPARSE_POINT))
                die("%s exists and is not a junction: refusing to touch it", p->orig_root);
            if (!RemoveDirectoryA(p->orig_root)) die("cannot remove the old junction %s", p->orig_root);
        }
        char *cmd = xsprintf("cmd.exe /c mklink /J \"%s\" \"%s\"", p->orig_root, src);
        int code;
        char *out = run_capture(cmd, NULL, &code);
        free(out);
        free(cmd);
        free(have);
        have = resolved_path(p->orig_root);
        if (code || !have || _stricmp(have, want)) die("cannot point %s at %s", p->orig_root, src);
    }
    free(have);
    free(want);
    free(src);
    free(lock);
    free(parent);
    g_orig_ok = true;
    return TRUE;
}

// The path cl should be given for a file under this checkout's src: "<orig_root>\<path below src>", with the unit's
// original case when specified. Returns NULL when the project has no orig_root or the file is outside src.
static char *orig_spelling(const Project *p, const char *path, const char *unit_path)
{
    char *src = project_path(p, "src");
    size_t n = strlen(src);
    char *res = NULL;
    if (*p->orig_root && !_strnicmp(path, src, n) && (path[n] == '\\' || path[n] == '/')) {
        const char *rel = path + n + 1;
        if (unit_path && (!*unit_path || _stricmp(unit_path, rel) || strchr(unit_path, '"')))
            die("%s: // path: must give the same path below src with the original case (%s)", path, rel);
        InitOnceExecuteOnce(&g_orig_once, orig_setup, (PVOID)p, NULL);
        if (g_orig_ok) res = path_join(p->orig_root, unit_path ? unit_path : rel);
    } else if (unit_path) die("%s: // path: requires a unit under src and an orig_root", path);
    free(src);
    return res;
}

int compile_unit(const Project *p, const char *src_path, const char *obj_path, const char *log_path,
                 const char *extra_flags, bool use_unit_flags)
{
    char *uf = NULL, *unit_path = NULL, *unit_inc = NULL;
    unit_options(src_path, use_unit_flags, &uf, &unit_path, &unit_inc);
    char *inc = project_path(p, "include");
    char *orig = orig_spelling(p, src_path, unit_path);
    const char *cl_src = orig ? orig : src_path;
    char *srcdir = path_dirname(cl_src);
    // Original include directories, as the original project spelled them (they reach __FILE__ in headers). They
    // lead through the junction, so a file outside src (a layout probe) gets them too once the junction is set up.
    bool junction = orig != NULL;
    if (!junction && *p->orig_root && *p->include_dirs) {
        InitOnceExecuteOnce(&g_orig_once, orig_setup, (PVOID)p, NULL);
        junction = g_orig_ok;
    }
    char *incdirs = xstrdup(junction && unit_inc ? unit_inc : "");
    if (junction && *p->include_dirs) {
        char *list = xstrdup(p->include_dirs);
        for (char *d = strtok(list, ";"); d; d = strtok(NULL, ";")) {
            char *t = xsprintf("%s /I\"%s\"", incdirs, trim(d));
            free(incdirs);
            incdirs = t;
        }
        free(list);
    }
    // The original directories come before the unit's own folder: an angle include of a header that sits in one
    // of them (<TProperty.h> from Slayer\Standard) was found through it, and its spelling reaches __FILE__.
    char *cmd = xsprintf("\"%s\\VC\\bin\\cl.exe\" %s %s %s /I\"%s\"%s /I\"%s\" /Fo\"%s\" \"%s\"", p->vc8_dir, p->cflags,
                         uf ? uf : "", extra_flags ? extra_flags : "", inc, incdirs, srcdir, obj_path, cl_src);
    free(incdirs);
    free(unit_inc);
    free(orig);
    char *path = xsprintf("%s\\VC\\bin;%s\\Common7\\IDE;C:\\Windows\\System32", p->vc8_dir, p->vc8_dir);
    char *include = xsprintf("%s\\VC\\include;%s\\VC\\PlatformSDK\\Include%s%s", p->vc8_dir, p->vc8_dir,
                             *p->include_extra ? ";" : "", p->include_extra);
    DeleteFileA(obj_path);
    int code = run_process(cmd, NULL, log_path, path, include, "");
    if (code == 0 && !file_exists(obj_path)) code = 1;
    free(cmd);
    free(path);
    free(include);
    free(uf);
    free(unit_path);
    free(inc);
    free(srcdir);
    return code;
}

char *project_head_rev(const Project *p)
{
    char *cmd = xsprintf("git -C \"%s\" rev-parse HEAD", p->root);
    int code;
    char *out = run_capture(cmd, NULL, &code);
    free(cmd);
    char *rev = xstrdup(code == 0 ? trim(out) : "");
    free(out);
    return rev;
}

bool project_is_dirty(const Project *p, const char *paths)
{
    char *cmd = xsprintf("git -C \"%s\" status --porcelain -- %s", p->root, paths);
    int code;
    char *out = run_capture(cmd, NULL, &code);
    free(cmd);
    bool dirty = code != 0 || *trim(out);
    free(out);
    return dirty;
}
