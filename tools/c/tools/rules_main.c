// rules -- the rule checker (decomp-code-rules). [match] findings make the function they fall in MATCH-PENDING:
//   R1  a type defined in more than one file
//   R2  an extern variable declared in a unit (.cpp), or in more than one header
//   R4  offset casts: (char*)this + N, *(T*)((char*)p + N), reinterpret_cast<char*>(this)
//   R17 fake code: volatile (unless the line says "// hardware"), #pragma optimize
//   R18 assembly bodies: __asm, _asm, _emit
// Advisory (open work, not a failed match): R7 placeholder names (unk, field_, sub_, FUN_, local_, var_, param_, DAT_).
// R13 (real vtables) is not checked mechanically yet.
//   rules [files...] [--advisory]       default: every unit and header
// Exit 1 when any [match] finding exists.
#include "project.h"

#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *file;
    int line;
    const char *rule;
    bool match_tier;
    char *msg;
} Finding;

static VEC(Finding) g_find;

static void add(const char *file, int line, const char *rule, bool match_tier, const char *msg)
{
    Finding f = {xstrdup(file), line, rule, match_tier, xstrdup(msg)};
    VEC_PUSH(g_find, f);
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

typedef struct { char *file; int line; } Where;

static StrMap g_types, g_externs;
static VEC(Where) g_where;

static void check_file(const Project *p, const char *rel, bool advisory)
{
    char *abs = project_path(p, rel);
    size_t n;
    char *text = (char *)read_file(abs, &n);
    free(abs);
    if (!text) die("cannot read %s", rel);
    bool is_unit = ends_with_ci(rel, ".cpp") || ends_with_ci(rel, ".c");
    bool in_block = false;
    int lineno = 0;
    char *code = xmalloc(n + 1);
    for (char *line = text; line;) {
        char *nl = strchr(line, '\n');
        if (nl) *nl = 0;
        lineno++;
        strip_code(line, code, &in_block);
        char *sq = squash(code);
        if (has_word(code, "__asm") || has_word(code, "_asm") || has_word(code, "_emit") || has_word(code, "__emit"))
            add(rel, lineno, "R18", true, "assembly in source");
        if (has_word(code, "volatile") && !strstr(line, "// hardware"))
            add(rel, lineno, "R17", true, "volatile (mark genuine hardware access with // hardware)");
        if (strstr(sq, "#pragmaoptimize")) add(rel, lineno, "R17", true, "#pragma optimize");
        static const char *const bytep[] = {"char*", "unsignedchar*", "BYTE*", "uint8_t*", "int*", "DWORD*", "void*"};
        for (size_t k = 0; k < sizeof(bytep) / sizeof(*bytep); k++) {
            char a[64], b[64], c[64];
            snprintf(a, sizeof(a), "(%s)this+", bytep[k]);
            snprintf(b, sizeof(b), "*)((%s)", bytep[k]);
            snprintf(c, sizeof(c), "reinterpret_cast<%s>(this)", bytep[k]);
            if (strstr(sq, a) || strstr(sq, c)) add(rel, lineno, "R4", true, "offset arithmetic on this");
            else if (strstr(sq, b) && strchr(strstr(sq, b), '+')) add(rel, lineno, "R4", true, "fixed-offset cast");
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
            name[ni] = 0;
            if (!ni || strchr(t, ';') || strchr(t, '(')) break;
            int64_t w;
            if (strmap_get(&g_types, name, &w)) {
                if (_stricmp(g_where.data[w].file, rel)) {
                    char m[256];
                    snprintf(m, sizeof(m), "type %s is also defined at %s:%d", name, g_where.data[w].file, g_where.data[w].line);
                    add(rel, lineno, "R1", true, m);
                }
            } else {
                Where wh = {xstrdup(rel), lineno};
                VEC_PUSH(g_where, wh);
                strmap_put(&g_types, name, (int64_t)g_where.len - 1);
            }
            break;
        }
        // R2: extern variable declarations
        if (starts_with(t, "extern") && isspace((unsigned char)t[6]) && !strstr(t, "\"C\"") && !strchr(t, '(')) {
            if (is_unit) add(rel, lineno, "R2", true, "extern declaration in a unit: declare it once in its header");
            else {
                char *semi = strchr(t, ';');
                const char *e = semi ? semi : t + strlen(t);
                const char *b = e;
                while (b > t && !ident_char(b[-1])) b--;
                while (b > t && ident_char(b[-1])) b--;
                char name[128];
                snprintf(name, sizeof(name), "%.*s", (int)(e - b), b);
                int64_t w;
                if (*name && strmap_get(&g_externs, name, &w) && _stricmp(g_where.data[w].file, rel)) {
                    char m[256];
                    snprintf(m, sizeof(m), "%s is also declared at %s:%d", name, g_where.data[w].file, g_where.data[w].line);
                    add(rel, lineno, "R2", true, m);
                } else if (*name) {
                    Where wh = {xstrdup(rel), lineno};
                    VEC_PUSH(g_where, wh);
                    strmap_put(&g_externs, name, (int64_t)g_where.len - 1);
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
                        add(rel, lineno, "R7", false, m);
                        break;
                    }
            }
        }
        free(sq);
        line = nl ? nl + 1 : NULL;
    }
    free(code);
    free(text);
}

int main(int argc, char **argv)
{
    set_tool_name("rules");
    bool advisory = false;
    StrVec files = {0};
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--advisory")) advisory = true;
        else VEC_PUSH(files, path_norm(argv[i]));
    }
    Project p;
    project_load(&p);
    StrVec all = {0};
    project_headers(&p, &all);
    project_units(&p, &all);
    // Duplicate checks need every file; findings are printed only for the requested ones.
    for (size_t i = 0; i < all.len; i++) check_file(&p, all.data[i], advisory);
    AnnVec anns = {0};
    for (size_t i = 0; i < all.len; i++) {
        char *abs = project_path(&p, all.data[i]);
        annotations_scan(&p, abs, &anns);
        free(abs);
    }
    int match_findings = 0, adv = 0;
    StrMap pending = {0};
    for (size_t i = 0; i < g_find.len; i++) {
        Finding *f = &g_find.data[i];
        bool wanted = !files.len;
        for (size_t k = 0; k < files.len && !wanted; k++) wanted = !_stricmp(files.data[k], f->file);
        if (!wanted) continue;
        // The function the finding falls in: the last marker at or above it in the same file.
        const Annotation *in = NULL;
        for (size_t k = 0; k < anns.len; k++)
            if (!_stricmp(anns.data[k].file, f->file) && anns.data[k].line <= f->line && anns.data[k].kind != ANN_GLOBAL &&
                (!in || anns.data[k].line > in->line))
                in = &anns.data[k];
        char where[32] = "file scope";
        if (in) {
            snprintf(where, sizeof(where), "0x%08x", in->va);
            if (f->match_tier && in->kind == ANN_FUNCTION) strmap_put(&pending, where, 1);
        }
        printf("%s:%d: %s %s %s (%s)\n", f->file, f->line, f->rule, f->match_tier ? "[match]" : "[advisory]", f->msg, where);
        match_findings += f->match_tier;
        adv += !f->match_tier;
    }
    int claimed = 0, marked = 0;
    for (size_t k = 0; k < anns.len; k++) {
        if (anns.data[k].kind != ANN_FUNCTION) continue;
        claimed++;
        if (anns.data[k].pending) {
            char key[32];
            snprintf(key, sizeof(key), "0x%08x", anns.data[k].va);
            if (!strmap_get(&pending, key, NULL)) marked++;
            strmap_put(&pending, key, 1);
        }
    }
    printf("rules: %d [match] finding(s), %d advisory; claimed functions %d, MATCH-PENDING %zu (%d by marker), "
           "rule-clean %d\n",
           match_findings, adv, claimed, pending.len, marked, claimed - (int)pending.len);
    return match_findings ? 1 : 0;
}
