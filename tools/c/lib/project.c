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
    char *ib = kv(&k, &v, "image_base", NULL);
    if (!parse_hex_u32(ib, &p->image_base)) die("config: bad image_base");
    free(ib);
    strmap_free(&k);
    // local.tsv: this checkout's, else the main checkout's; else defaults.
    StrMap lk = {0};
    StrVec lv = {0};
    char *lp = path_join(p->root, "config\\local.tsv");
    if (!read_kv(lp, &lk, &lv)) {
        free(lp);
        lp = path_join(p->main_root, "config\\local.tsv");
        read_kv(lp, &lk, &lv);
    }
    free(lp);
    char *def_retail = path_join(p->main_root, "_extracted\\WIN");
    p->retail_dir = kv(&lk, &lv, "retail_dir", def_retail);
    p->vc8_dir = kv(&lk, &lv, "vc8_dir", "C:\\Program Files (x86)\\Microsoft Visual Studio 8");
    p->include_extra = kv(&lk, &lv, "include_extra", "");
    char *def_x360 = path_join(p->main_root, "_extracted\\X360");
    p->x360_dir = kv(&lk, &lv, "x360_dir", def_x360);
    free(def_x360);
    free(def_retail);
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

char *unit_flags(const char *src_path)
{
    size_t n;
    char *text = (char *)read_file(src_path, &n);
    if (!text) return xstrdup("");
    char *res = NULL;
    int lineno = 0;
    for (char *line = strtok(text, "\r\n"); line && lineno < 40 && !res; line = strtok(NULL, "\r\n"), lineno++) {
        char *l = trim(line);
        if (starts_with(l, "// flags:")) res = xstrdup(trim(l + 9));
    }
    free(text);
    return res ? res : xstrdup("");
}

int compile_unit(const Project *p, const char *src_path, const char *obj_path, const char *log_path,
                 const char *extra_flags, bool use_unit_flags)
{
    char *uf = use_unit_flags ? unit_flags(src_path) : xstrdup("");
    char *inc = project_path(p, "include");
    char *srcdir = path_dirname(src_path);
    char *cmd = xsprintf("\"%s\\VC\\bin\\cl.exe\" %s %s %s /I\"%s\" /I\"%s\" /Fo\"%s\" \"%s\"", p->vc8_dir, p->cflags,
                         uf, extra_flags ? extra_flags : "", inc, srcdir, obj_path, src_path);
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
