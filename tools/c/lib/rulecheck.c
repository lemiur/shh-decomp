// rulecheck.c -- see rulecheck.h.
#include "rulecheck.h"
#include "linediff.h"

#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static void add(RuleCheck *rc, const char *file, int line, const char *rule, bool match_tier, const char *msg)
{
    RuleFinding f = {xstrdup(file), line, rule, match_tier, xstrdup(msg)};
    VEC_PUSH(rc->findings, f);
}

// Copy without whitespace, for pattern checks that ignore spacing.
static char *squash(const char *s)
{
    char *o = xmalloc(strlen(s) + 1), *q = o;
    for (; *s; s++)
        if (!isspace((unsigned char)*s)) *q++ = *s;
    *q = 0;
    return o;
}

static bool ident_char(char c) { return isalnum((unsigned char)c) || c == '_'; }

// True when word occurs in s as a whole identifier.
static bool has_word(const char *s, const char *word)
{
    size_t n = strlen(word);
    for (const char *p = strstr(s, word); p; p = strstr(p + 1, word))
        if ((p == s || !ident_char(p[-1])) && !ident_char(p[n])) return true;
    return false;
}

// Strips // comments and string/char literals (keeps the line length meaningful enough for checks).
static void strip_code(const char *in, char *out, bool *in_block)
{
    char *q = out;
    for (const char *p = in; *p;) {
        if (*in_block) {
            if (p[0] == '*' && p[1] == '/') { *in_block = false; p += 2; }
            else p++;
            continue;
        }
        if (p[0] == '/' && p[1] == '*') { *in_block = true; p += 2; continue; }
        if (p[0] == '/' && p[1] == '/') break;
        if (*p == '"' || *p == '\'') {
            char qch = *p++;
            *q++ = qch;
            while (*p && *p != qch) { if (*p == '\\' && p[1]) p++; p++; }
            if (*p) p++;
            *q++ = qch;
            continue;
        }
        *q++ = *p++;
    }
    *q = 0;
}

// ---- vendored files: only the lines that differ from upstream are ours to answer for ----

static void vendored_read(RuleCheck *rc, const Project *p)
{
    rc->vendored_read = true;
    char *path = project_path(p, "config\\vendored.tsv");
    char *text = (char *)read_file(path, NULL);
    free(path);
    if (!text) return;
    for (char *line = text; line;) {
        char *nl = strchr(line, '\n');
        if (nl) *nl = 0;
        char *tab = strchr(line, '\t');
        char *s = trim(line);
        if (*s && *s != '#' && tab && !starts_with(s, "src_path")) { // not blank, a comment or the column row
            *tab = 0;
            RuleVendored v = {path_norm(trim(line)), xstrdup(trim(tab + 1))};
            if (*v.src && *v.reference) VEC_PUSH(rc->vendored, v);
        }
        line = nl ? nl + 1 : NULL;
    }
    free(text);
}

// The upstream text of a reference, or NULL with *why set.
static char *vendored_text(const Project *p, const char *reference, const char **why)
{
    if (!starts_with(reference, "git:")) {
        char *path = path_join(p->main_root, reference);
        char *text = (char *)read_file(path, NULL);
        free(path);
        if (!text) *why = "cannot be read";
        return text;
    }
    // "git:<repository below the main checkout>@<revision>:<path in the repository>"
    const char *repo = reference + 4, *at = strchr(repo, '@'), *colon = at ? strchr(at, ':') : NULL;
    if (!at || !colon || at == repo || colon == at + 1 || !colon[1]) {
        *why = "is not git:<repository>@<revision>:<path>";
        return NULL;
    }
    char *dir = xstrndup(repo, (size_t)(at - repo)), *abs = path_join(p->main_root, dir);
    char *object = xstrdup(at + 1); // "<revision>:<path>", the path with forward slashes
    for (char *c = object; *c; c++)
        if (*c == '\\') *c = '/';
    char *text = NULL;
    if (strchr(object, '"') || !dir_exists(abs))
        *why = "names a repository that does not exist";
    else {
        char *cmd = xsprintf("git -C \"%s\" show \"%s\"", abs, object);
        int code = -1;
        text = run_capture(cmd, NULL, &code);
        free(cmd);
        if (code != 0 || !text || !*text) {
            free(text);
            text = NULL;
            *why = "cannot be read with git show";
        }
    }
    free(dir);
    free(abs);
    free(object);
    return text;
}

// Moves the findings of one vendored file (rc->findings from `first` on) that sit on lines unchanged from the
// file's upstream reference to rc->upstream. `text` is the file as read.
static void vendored_filter(RuleCheck *rc, const Project *p, const char *rel, const char *text, size_t first)
{
    const RuleVendored *v = NULL;
    for (size_t i = 0; i < rc->vendored.len && !v; i++)
        if (!_stricmp(rc->vendored.data[i].src, rel)) v = &rc->vendored.data[i];
    if (!v) return;
    const char *why = NULL;
    char *up = vendored_text(p, v->reference, &why);
    bool *unchanged = NULL;
    size_t nlines = 0;
    if (up && !linediff_unchanged(text, up, &unchanged, &nlines)) why = "differs too much to compare";
    free(up);
    if (!unchanged) {
        // Fail safe: nothing is suppressed, and the file is named.
        VEC_PUSH(rc->warnings, xsprintf("%s: its upstream reference %s %s; every line is checked", rel, v->reference, why));
        return;
    }
    size_t keep = first;
    for (size_t i = first; i < rc->findings.len; i++) {
        RuleFinding f = rc->findings.data[i];
        if (f.line >= 1 && (size_t)f.line <= nlines && unchanged[f.line - 1]) VEC_PUSH(rc->upstream, f);
        else rc->findings.data[keep++] = f;
    }
    rc->findings.len = keep;
    free(unchanged);
}

void rulecheck_file(RuleCheck *rc, const Project *p, const char *rel, bool advisory)
{
    char *abs = project_path(p, rel);
    size_t n;
    char *text = (char *)read_file(abs, &n);
    free(abs);
    if (!text) die("cannot read %s", rel);
    if (!rc->vendored_read) vendored_read(rc, p);
    size_t first_finding = rc->findings.len;
    char *as_read = rc->vendored.len ? xstrdup(text) : NULL; // the loop below cuts `text` into lines
    bool is_unit = ends_with_ci(rel, ".cpp") || ends_with_ci(rel, ".c");
    bool in_block = false;
    int lineno = 0;
    char *code = xmalloc(n + 1);
    // R1 is about types at file or namespace scope. A type nested in a class, or local to a function (the original's
    // recurring `struct TInline` helpers, TString::FromHexDump::__l2::TInline), belongs to its enclosing scope, so
    // two of them may share a name. Braces are counted outside preprocessor lines: a macro may open a brace that its
    // invocation's body closes.
    // A type is keyed by its namespace path (xml::TSaxParser is not ::TSaxParser). An anonymous namespace is private
    // to its translation unit, so it is keyed by the file.
    enum { MAX_SCOPE = 256, NS_NAME = 96 };
    bool ns_scope[MAX_SCOPE];
    char ns_name[MAX_SCOPE][NS_NAME];
    char pending_name[NS_NAME] = "";
    int depth = 0;
    bool pending_ns = false, in_macro = false;
    // R18 does not apply inside a function the original wrote in assembly: a "// ORIGINAL-ASM: <evidence>" note on
    // its marker line or on a banner line above it opens the exemption, which ends when that function's body closes
    // (owner ruling 2026-12-12: evidenced ORIGINAL-ASM functions count as matched).
    int asm_ok_depth = -1;
    bool asm_ok_open = false;
    for (char *line = text; line;) {
        char *nl = strchr(line, '\n');
        if (nl) *nl = 0;
        lineno++;
        strip_code(line, code, &in_block);
        char *sq = squash(code);
        const char *lead = line;
        while (isspace((unsigned char)*lead)) lead++;
        bool pp = in_macro || *lead == '#';
        size_t ll = strlen(line);
        while (ll && isspace((unsigned char)line[ll - 1])) ll--;
        in_macro = pp && ll && line[ll - 1] == '\\';
        bool file_scope = true;
        for (int s = 0; s < depth && s < MAX_SCOPE; s++)
            if (!ns_scope[s]) file_scope = false;
        {
            const char *oa = strstr(line, "ORIGINAL-ASM:");
            if (oa) {
                oa += 13;
                while (isspace((unsigned char)*oa)) oa++;
                if (*oa) { asm_ok_depth = depth; asm_ok_open = false; }
            }
        }
        if (asm_ok_depth < 0 && (has_word(code, "__asm") || has_word(code, "_asm") || has_word(code, "_emit") || has_word(code, "__emit")))
            add(rc, rel, lineno, "R18", true, "assembly in source");
        // A GCC asm statement ("asm volatile(", "__asm__ __volatile__") cannot compile under VC8, so a line holding one
        // sits in an inactive preprocessor branch (vendored upstream code for other targets): dead code, not fake code.
        bool gcc_asm = has_word(code, "__asm__") || (has_word(code, "asm") && (strstr(sq, "asmvolatile(") || strstr(sq, "asm(")));
        // A genuine volatile says why on its line: "// hardware" for device access, "// volatile: <evidence>" for a
        // member the original declared volatile (the X360 PDB records the modifier).
        if (has_word(code, "volatile") && !strstr(line, "// hardware") && !strstr(line, "// volatile:") && !gcc_asm)
            add(rc, rel, lineno, "R17", true,
                "volatile (mark genuine hardware access with // hardware, a PDB-recorded one with // volatile: <evidence>)");
        if (strstr(sq, "#pragmaoptimize")) add(rc, rel, lineno, "R17", true, "#pragma optimize");
        static const char *const bytep[] = {"char*", "unsignedchar*", "BYTE*", "uint8_t*", "int*", "DWORD*", "void*"};
        for (size_t k = 0; k < sizeof(bytep) / sizeof(*bytep); k++) {
            char a[64], b[64], c[64];
            snprintf(a, sizeof(a), "(%s)this+", bytep[k]);
            snprintf(b, sizeof(b), "*)((%s)", bytep[k]);
            snprintf(c, sizeof(c), "reinterpret_cast<%s>(this)", bytep[k]);
            if (strstr(sq, a) || strstr(sq, c)) add(rc, rel, lineno, "R4", true, "offset arithmetic on this");
            else if (strstr(sq, b) && strchr(strstr(sq, b), '+')) add(rc, rel, lineno, "R4", true, "fixed-offset cast");
        }
        // R1: "class X {", "struct X : Base {", "enum X {" (a definition, not a declaration)
        const char *kw[] = {"class", "struct", "union", "enum"};
        char *t = trim(code);
        for (int k = 0; k < 4; k++) {
            size_t kl = strlen(kw[k]);
            if (strncmp(t, kw[k], kl) || !isspace((unsigned char)t[kl])) continue;
            const char *s = t + kl;
            while (isspace((unsigned char)*s)) s++;
            if (!strncmp(s, "__declspec", 10)) { const char *r = strchr(s, ')'); s = r ? r + 1 : s; while (isspace((unsigned char)*s)) s++; }
            char name[128];
            int ni = 0;
            while (ident_char(*s) && ni < 127) name[ni++] = *s++;
            // An out-of-class definition of a nested type ("struct TRndFont::TUnicodeMap {") is named in full.
            while (s[0] == ':' && s[1] == ':' && ident_char(s[2]) && ni < 120) {
                name[ni++] = *s++;
                name[ni++] = *s++;
                while (ident_char(*s) && ni < 127) name[ni++] = *s++;
            }
            name[ni] = 0;
            if (!ni || strchr(t, ';') || strchr(t, '(') || !file_scope) break;
            char key[512] = "";
            for (int sc = 0; sc < depth && sc < MAX_SCOPE; sc++) {
                if (ns_name[sc][0] == '\x01') continue;
                if (ns_name[sc][0]) snprintf(key + strlen(key), sizeof(key) - strlen(key), "%s::", ns_name[sc]);
                else snprintf(key + strlen(key), sizeof(key) - strlen(key), "`anonymous namespace in %s'::", rel);
            }
            snprintf(key + strlen(key), sizeof(key) - strlen(key), "%s", name);
            int64_t w;
            if (strmap_get(&rc->types, key, &w)) {
                if (_stricmp(rc->where.data[w].file, rel)) {
                    char m[700];
                    snprintf(m, sizeof(m), "type %s is also defined at %s:%d", key, rc->where.data[w].file,
                             rc->where.data[w].line);
                    add(rc, rel, lineno, "R1", true, m);
                }
            } else {
                RuleWhere wh = {xstrdup(rel), lineno};
                VEC_PUSH(rc->where, wh);
                strmap_put(&rc->types, key, (int64_t)rc->where.len - 1);
            }
            break;
        }
        // R2: extern variable declarations
        if (starts_with(t, "extern") && isspace((unsigned char)t[6]) && !strstr(line, "\"C\"") && !strchr(t, '(')) { // literals are stripped from t: test the raw line
            if (is_unit) add(rc, rel, lineno, "R2", true, "extern declaration in a unit: declare it once in its header");
            else {
                char *semi = strchr(t, ';');
                const char *e = semi ? semi : t + strlen(t);
                const char *b = e;
                while (b > t && !ident_char(b[-1])) b--;
                while (b > t && ident_char(b[-1])) b--;
                char name[128];
                snprintf(name, sizeof(name), "%.*s", (int)(e - b), b);
                int64_t w;
                if (*name && strmap_get(&rc->externs, name, &w) && _stricmp(rc->where.data[w].file, rel)) {
                    char m[256];
                    snprintf(m, sizeof(m), "%s is also declared at %s:%d", name, rc->where.data[w].file,
                             rc->where.data[w].line);
                    add(rc, rel, lineno, "R2", true, m);
                } else if (*name) {
                    RuleWhere wh = {xstrdup(rel), lineno};
                    VEC_PUSH(rc->where, wh);
                    strmap_put(&rc->externs, name, (int64_t)rc->where.len - 1);
                }
            }
        }
        if (advisory) {
            static const char *const ph[] = {"unk", "field_", "sub_", "FUN_", "local_", "var_", "param_", "DAT_"};
            for (size_t k = 0; k < sizeof(ph) / sizeof(*ph); k++) {
                for (const char *q = strstr(code, ph[k]); q; q = strstr(q + 1, ph[k]))
                    if (q == code || !ident_char(q[-1])) {
                        char m[96];
                        snprintf(m, sizeof(m), "placeholder name (%s...)", ph[k]);
                        add(rc, rel, lineno, "R7", false, m);
                        break;
                    }
            }
        }
        if (!pp) {
            if (starts_with(t, "namespace") && (!t[9] || isspace((unsigned char)t[9]) || t[9] == '{')) {
                pending_ns = true;
                const char *q = t + 9;
                while (isspace((unsigned char)*q)) q++;
                int qi = 0;
                while (ident_char(*q) && qi < NS_NAME - 1) pending_name[qi++] = *q++;
                pending_name[qi] = 0; // empty: an anonymous namespace
            } else if (strstr(line, "extern \"C\"")) {
                pending_ns = true;
                strcpy(pending_name, "\x01"); // a linkage block adds no name
            }
            for (const char *c = t; *c; c++) {
                if (*c == '{') {
                    if (depth < MAX_SCOPE) {
                        ns_scope[depth] = pending_ns;
                        strcpy(ns_name[depth], pending_ns ? pending_name : "\x01");
                    }
                    depth++;
                    if (asm_ok_depth >= 0 && depth > asm_ok_depth) asm_ok_open = true;
                    pending_ns = false;
                    pending_name[0] = 0;
                } else if (*c == '}') {
                    if (depth > 0) depth--;
                    if (asm_ok_depth >= 0 && asm_ok_open && depth <= asm_ok_depth) { asm_ok_depth = -1; asm_ok_open = false; }
                } else if (*c == ';') pending_ns = false;
            }
        }
        free(sq);
        line = nl ? nl + 1 : NULL;
    }
    // A reference is read only when a finding hangs on it, unless the caller asked for every one to be checked.
    if (as_read && (rc->findings.len > first_finding || rc->check_references))
        vendored_filter(rc, p, rel, as_read, first_finding);
    free(as_read);
    free(code);
    free(text);
}

void rulecheck_project(RuleCheck *rc, const Project *p, bool advisory)
{
    StrVec all = {0};
    project_headers(p, &all);
    project_units(p, &all);
    // The duplicate checks (R1, R2) need every file.
    for (size_t i = 0; i < all.len; i++) rulecheck_file(rc, p, all.data[i], advisory);
    for (size_t i = 0; i < all.len; i++) {
        char *abs = project_path(p, all.data[i]);
        annotations_scan(p, abs, &rc->anns);
        free(abs);
        free(all.data[i]);
    }
    VEC_FREE(all);
}

const Annotation *rulecheck_function(const RuleCheck *rc, const RuleFinding *f)
{
    const Annotation *in = NULL;
    for (size_t k = 0; k < rc->anns.len; k++) {
        const Annotation *a = &rc->anns.data[k];
        if (!_stricmp(a->file, f->file) && a->line <= f->line && a->kind != ANN_GLOBAL && (!in || a->line > in->line))
            in = a;
    }
    return in;
}

void rulecheck_flagged(const RuleCheck *rc, StrMap *out)
{
    for (size_t i = 0; i < rc->findings.len; i++) {
        const RuleFinding *f = &rc->findings.data[i];
        if (!f->match_tier) continue;
        const Annotation *in = rulecheck_function(rc, f);
        if (!in || in->kind != ANN_FUNCTION) continue;
        char key[32];
        snprintf(key, sizeof(key), "0x%08x", in->va);
        strmap_put(out, key, 1);
    }
}
