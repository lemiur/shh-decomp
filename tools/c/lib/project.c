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
    p->game_dir = local_or(&lk, &lv, "game_dir", NULL, "", &p->game_dir_from);
    free(def_x360);
    free(def_retail);
    free(def_vc8);
    free(dx);
    free(def_dx);
    strmap_free(&lk);
}

bool project_load_shaders(const Project *p, ShaderContract *c)
{
    memset(c, 0, sizeof(*c));
    StrMap k = {0};
    StrVec v = {0};
    char *path = path_join(p->root, "config\\shaders.tsv");
    bool found = read_kv(path, &k, &v);
    free(path);
    if (!found) return false;
    c->compiler = kv(&k, &v, "compiler", NULL);
    c->compiler_version = kv(&k, &v, "compiler_version", NULL);
    char *flags = kv(&k, &v, "flags", "0");
    if (!parse_hex_u32(flags, &c->flags)) die("config\\shaders.tsv: bad flags '%s'", flags);
    free(flags);
    c->pak = kv(&k, &v, "pak", NULL);
    c->pak_sha256 = kv(&k, &v, "pak_sha256", NULL);
    c->pak_low = kv(&k, &v, "pak_low", NULL);
    c->pak_low_sha256 = kv(&k, &v, "pak_low_sha256", NULL);
    c->low_defines = kv(&k, &v, "low_defines", "");
    strmap_free(&k);
    return true;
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

// The contract flags followed by the unit's "// flags:". A unit flag "-/<option>" drops that token from the contract
// instead (a unit the original built without /arch:SSE2, which no later cl option switches off). The contract's
// spelling is kept untouched when the unit drops nothing.
static char *combine_flags(const char *cflags, const char *uf)
{
    if (!uf || !strstr(uf, "-/")) return xsprintf("%s %s", cflags, uf ? uf : "");
    char *out = xstrdup("");
    char *list = xstrdup(cflags), *next = NULL;
    for (char *t = strtok_s(list, " \t", &next); t; t = strtok_s(NULL, " \t", &next)) {
        bool drop = false;
        char *u = xstrdup(uf), *unext = NULL;
        for (char *r = strtok_s(u, " \t", &unext); r && !drop; r = strtok_s(NULL, " \t", &unext))
            drop = r[0] == '-' && r[1] == '/' && !strcmp(r + 1, t);
        free(u);
        if (drop) continue;
        char *s = xsprintf("%s%s%s", out, *out ? " " : "", t);
        free(out);
        out = s;
    }
    free(list);
    char *u = xstrdup(uf), *unext = NULL;
    for (char *r = strtok_s(u, " \t", &unext); r; r = strtok_s(NULL, " \t", &unext)) {
        if (r[0] == '-' && r[1] == '/') continue;
        char *s = xsprintf("%s %s", out, r);
        free(out);
        out = s;
    }
    free(u);
    return out;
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
// StdFileName.cpp"). Two ways reproduce it without source changes:
// - At the original root (lock_orig_root, the gate): a junction there (orig_root, "c:\slayer\PC") points at this
//   checkout's src. It serves one checkout at a time: a process takes an exclusive lock file beside it before
//   (re)pointing it and keeps the lock until it exits.
// - Through the checkout's own junction, "c:\slayer\w\<id>\PC", which is made once and never repointed, so it needs no
//   lock. cl is given every original path with "w\<id>\" inserted and only preprocesses; the insertion is removed from
//   the text, in __FILE__ literals and #line directives, and cl compiles that text.

static INIT_ONCE g_orig_once = INIT_ONCE_STATIC_INIT;
static char *g_checkout_id; // the <id> of the checkout's own junction; NULL when compiling at orig_root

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

static void make_junction(const char *link, const char *target)
{
    char *cmd = xsprintf("cmd.exe /c mklink /J \"%s\" \"%s\"", link, target);
    free(run_capture(cmd, NULL, NULL));
    free(cmd);
}

// Points the junction at orig_root at `src`, whose resolved path is `want`, and keeps the lock on it.
static void lock_orig_root(const Project *p, const char *parent, const char *src, const char *want)
{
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
    char *have = resolved_path(p->orig_root);
    if (!have || _stricmp(have, want)) {
        DWORD a = GetFileAttributesA(p->orig_root);
        if (a != INVALID_FILE_ATTRIBUTES) {
            if (!(a & FILE_ATTRIBUTE_REPARSE_POINT))
                die("%s exists and is not a junction: refusing to touch it", p->orig_root);
            if (!RemoveDirectoryA(p->orig_root)) die("cannot remove the old junction %s", p->orig_root);
        }
        make_junction(p->orig_root, src);
        free(have);
        have = resolved_path(p->orig_root);
        if (!have || _stricmp(have, want)) die("cannot point %s at %s", p->orig_root, src);
    }
    free(have);
    free(lock);
}

static uint64_t path_id(const char *path)
{
    uint64_t h = 1469598103934665603ull;
    for (; *path; path++) h = (h ^ (uint8_t)tolower((unsigned char)*path)) * 1099511628211ull;
    return h;
}

// Makes the checkout's own junction, named after the path it leads to. Runs may race to make it: each makes one under
// a name of its own, and the first to rename it wins.
static void open_checkout_junction(const Project *p, const char *parent, const char *src, const char *want)
{
    g_checkout_id = xsprintf("%012llx", (unsigned long long)(path_id(want) >> 16));
    char *dir = xsprintf("%s\\w\\%s", parent, g_checkout_id), *link = path_join(dir, path_basename(p->orig_root));
    char *have = resolved_path(link);
    if (!have) {
        make_dirs(dir);
        char *mine = xsprintf("%s\\new-%lu", dir, (unsigned long)GetCurrentProcessId());
        RemoveDirectoryA(mine);
        make_junction(mine, src);
        if (!MoveFileA(mine, link)) RemoveDirectoryA(mine);
        free(mine);
        have = resolved_path(link);
    }
    if (!have || _stricmp(have, want)) die("%s does not lead to %s", link, src);
    free(have);
    free(link);
    free(dir);
}

static BOOL CALLBACK orig_setup(PINIT_ONCE once, PVOID param, PVOID *ctx)
{
    (void)once;
    (void)ctx;
    const Project *p = param;
    char *parent = path_dirname(p->orig_root), *src = project_path(p, "src"), *want = resolved_path(src);
    if (!want) die("cannot resolve %s", src);
    make_dirs(parent);
    if (p->lock_orig_root) lock_orig_root(p, parent, src, want);
    else open_checkout_junction(p, parent, src, want);
    free(want);
    free(src);
    free(parent);
    return TRUE;
}

static bool is_sep(char c) { return c == '\\' || c == '/'; }

void strip_checkout_id(char *text, size_t *size, const char *id)
{
    size_t n = strlen(id), kept = 0;
    const char *end = text + *size;
    for (const char *s = text; s < end;) {
        text[kept++] = *s++;
        if (!is_sep(s[-1]) || s == end || tolower((unsigned char)*s) != 'w') continue;
        const char *q = s + 1;
        while (q < end && is_sep(*q)) q++;
        if (q == s + 1 || (size_t)(end - q) <= n || _strnicmp(q, id, n) || !is_sep(q[n])) continue;
        for (q += n; q < end && is_sep(*q); q++) {}
        s = q;
    }
    text[kept] = 0;
    *size = kept;
}

// Copies text, putting `to` in place of characters [from_keep, from_skip) of every `from`, a path (matched without case)
// that a separator, a quote, white space or the end follows. The rest of `from` keeps its spelling.
static char *replace_path(const char *text, const char *from, size_t from_keep, size_t from_skip, const char *to)
{
    size_t n = strlen(from), tn = strlen(to), cap = strlen(text) + 1, at = 0;
    char *out = xmalloc(cap);
    for (const char *s = text; *s;) {
        if (_strnicmp(s, from, n) || (s[n] && !is_sep(s[n]) && s[n] != '"' && !isspace((unsigned char)s[n]))) {
            out[at++] = *s++;
            continue;
        }
        out = xrealloc(out, cap += tn);
        memcpy(out + at, s, from_keep);
        memcpy(out + at + from_keep, to, tn);
        at += from_keep + tn;
        s += from_skip;
    }
    out[at] = 0;
    return out;
}

// The path cl should be given for a file under this checkout's src: "<orig_root>\<path below src>", with the unit's
// original case when specified. Returns NULL when the project has no orig_root or the file is outside src.
static char *orig_spelling(const Project *p, const char *path, const char *unit_path)
{
    char *src = project_path(p, "src");
    size_t n = strlen(src);
    char *res = NULL;
    if (*p->orig_root && !_strnicmp(path, src, n) && is_sep(path[n])) {
        const char *rel = path + n + 1;
        if (unit_path && (!*unit_path || _stricmp(unit_path, rel) || strchr(unit_path, '"')))
            die("%s: // path: must give the same path below src with the original case (%s)", path, rel);
        res = path_join(p->orig_root, unit_path ? unit_path : rel);
    } else if (unit_path) die("%s: // path: requires a unit under src and an orig_root", path);
    free(src);
    return res;
}

static int run_cl(const Project *p, const char *args, const char *out_path, const char *err_path)
{
    char *cmd = xsprintf("\"%s\\VC\\bin\\cl.exe\" %s", p->vc8_dir, args);
    char *path = xsprintf("%s\\VC\\bin;%s\\Common7\\IDE;C:\\Windows\\System32", p->vc8_dir, p->vc8_dir);
    char *include = xsprintf("%s\\VC\\include;%s\\VC\\PlatformSDK\\Include%s%s", p->vc8_dir, p->vc8_dir,
                             *p->include_extra ? ";" : "", p->include_extra);
    int code = run_process(cmd, NULL, out_path, err_path, path, include, "");
    free(cmd);
    free(path);
    free(include);
    return code;
}

// VC8 names an object's anonymous namespace "?A0x<hash>": a CRC-32 over the computer's name, then over the source's full
// path in lowercase with its NUL.
uint32_t anonymous_hash(const char *computer, const char *path)
{
    uint32_t h = 0xffffffffu;
    size_t n = strlen(computer), total = n + strlen(path) + 1;
    for (size_t i = 0; i < total; i++) {
        h ^= (uint8_t)(i < n ? computer[i] : tolower((unsigned char)path[i - n]));
        for (int bit = 0; bit < 8; bit++) h = h & 1 ? h >> 1 ^ 0xedb88320u : h >> 1;
    }
    return h;
}

char *path_hashed_like(const char *stem, const char *computer, const char *path)
{
    // 32 digits that are 0 or 1 reach every hash: a CRC is linear, so the digits to set are the solution of 32 linear
    // equations. A digit's column is what setting it changes in the hash.
    char *out = xsprintf("%s%032d.i", stem, 0), *digit = out + strlen(stem);
    uint32_t base = anonymous_hash(computer, out), need = base ^ anonymous_hash(computer, path);
    uint32_t row[32] = {0}, used[32] = {0}, set = 0;
    for (int k = 0; k < 32; k++) {
        digit[k] = '1';
        uint32_t v = anonymous_hash(computer, out) ^ base, u = 1u << k;
        digit[k] = '0';
        for (int b = 31; b >= 0; b--) {
            if (!(v >> b & 1)) continue;
            if (!row[b]) { row[b] = v; used[b] = u; break; }
            v ^= row[b];
            u ^= used[b];
        }
    }
    for (int b = 31; b >= 0; b--)
        if (need >> b & 1) { need ^= row[b]; set ^= used[b]; }
    for (int k = 0; k < 32; k++)
        if (set >> k & 1) digit[k] = '1';
    return out;
}

// Where the preprocessed text of cl_src goes: beside its object, under a name that keeps the anonymous namespace's hash.
static char *text_path_for(const char *obj_path, const char *cl_src)
{
    char computer[MAX_COMPUTERNAME_LENGTH + 1], full_obj[1024], full_src[1024];
    DWORD n = sizeof(computer);
    if (!GetComputerNameA(computer, &n)) computer[0] = 0;
    if (!GetFullPathNameA(obj_path, sizeof(full_obj), full_obj, NULL) ||
        !GetFullPathNameA(cl_src, sizeof(full_src), full_src, NULL))
        die("cannot resolve %s", obj_path);
    char *dir = path_dirname(full_obj), *stem = xsprintf("%s\\%08x-", dir, (uint32_t)path_id(full_src));
    char *res = path_hashed_like(stem, computer, full_src);
    free(stem);
    free(dir);
    return res;
}

// Compiles through the checkout's own junction. `args` are the options at the original paths; `flags` are those without
// the include directories, for the preprocessed text.
static int compile_preprocessed(const Project *p, const char *flags, const char *args, const char *cl_src,
                                const char *obj_path, const char *log_path)
{
    char *parent = path_dirname(p->orig_root), *insert = xsprintf("w\\%s\\", g_checkout_id);
    char *text_path = text_path_for(obj_path, cl_src), *out_path = xsprintf("%s.out", obj_path);
    char *plain = xsprintf("%s /Fo\"%s\" /E \"%s\"", args, obj_path, cl_src); // /Fo: #import writes there
    size_t keep = strlen(parent) + 1, size;
    char *cmd = replace_path(plain, p->orig_root, keep, keep, insert);
    int code = run_cl(p, cmd, text_path, log_path);
    free(cmd);
    free(plain);
    if (code == 0) {
        char *text = (char *)read_file(text_path, &size);
        if (!text) die("cannot read %s", text_path);
        strip_checkout_id(text, &size, g_checkout_id);
        if (!write_file(text_path, text, size)) die("cannot write %s", text_path);
        free(text);
        cmd = xsprintf("%s /Fo\"%s\" /T%c\"%s\"", flags, obj_path, ends_with_ci(cl_src, ".c") ? 'c' : 'p', text_path);
        code = run_cl(p, cmd, out_path, NULL);
        free(cmd);
        // The log is the preprocessor's output, then the compiler's after the line where it names text_path: the
        // command-line warnings above that line are in the first part already.
        char *log = (char *)read_file(log_path, NULL), *out = (char *)read_file(out_path, NULL);
        char *name = out ? strstr(out, path_basename(text_path)) : NULL, *name_end = name ? strchr(name, '\n') : NULL;
        char *both = xsprintf("%s%s", log ? log : "", name_end ? name_end + 1 : out ? out : "");
        write_file(log_path, both, strlen(both));
        free(both);
        free(log);
        free(out);
        DeleteFileA(out_path);
    }
    DeleteFileA(text_path);
    free(text_path);
    free(out_path);
    free(insert);
    free(parent);
    return code;
}

// Gives the files a log names their paths in the checkout.
static void log_real_paths(const Project *p, const char *log_path)
{
    size_t size;
    char *log = (char *)read_file(log_path, &size);
    if (!log) return;
    if (g_checkout_id) strip_checkout_id(log, &size, g_checkout_id);
    char *src = project_path(p, "src"), *real = replace_path(log, p->orig_root, 0, strlen(p->orig_root), src);
    write_file(log_path, real, strlen(real));
    free(real);
    free(src);
    free(log);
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
    if (*p->orig_root) InitOnceExecuteOnce(&g_orig_once, orig_setup, (PVOID)p, NULL);
    // Original include directories, as the original project spelled them (they reach __FILE__ in headers). They
    // lead through the junction, so a file outside src (a layout probe) gets them too.
    char *incdirs = xstrdup(*p->orig_root && unit_inc ? unit_inc : "");
    if (*p->orig_root && *p->include_dirs) {
        char *list = xstrdup(p->include_dirs), *next = NULL;
        for (char *d = strtok_s(list, ";", &next); d; d = strtok_s(NULL, ";", &next)) {
            char *t = xsprintf("%s /I\"%s\"", incdirs, trim(d));
            free(incdirs);
            incdirs = t;
        }
        free(list);
    }
    // The original directories come before the unit's own folder: an angle include of a header that sits in one
    // of them (<TProperty.h> from Slayer\Standard) was found through it, and its spelling reaches __FILE__.
    char *base = combine_flags(p->cflags, uf);
    char *flags = xsprintf("%s %s", base, extra_flags ? extra_flags : "");
    free(base);
    char *args = xsprintf("%s /I\"%s\"%s /I\"%s\"", flags, inc, incdirs, srcdir);
    DeleteFileA(obj_path);
    int code;
    if (g_checkout_id) code = compile_preprocessed(p, flags, args, cl_src, obj_path, log_path);
    else {
        char *cmd = xsprintf("%s /Fo\"%s\" \"%s\"", args, obj_path, cl_src);
        code = run_cl(p, cmd, log_path, NULL);
        free(cmd);
    }
    if (*p->orig_root) log_real_paths(p, log_path);
    if (code == 0 && !file_exists(obj_path)) code = 1;
    free(args);
    free(flags);
    free(incdirs);
    free(unit_inc);
    free(orig);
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
