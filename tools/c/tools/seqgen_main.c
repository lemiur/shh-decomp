// seqgen -- a draft unit for a script-sequence object (SrcSilentHill\GScript_SilentHill\SHV_*_Seq*.obj), written
// with the SCRIPT_SEQUENCE macros of SrcCore\GScriptCore\Scripting.h and decoded from the retail code.
//   seqgen <X.obj> [--write]
// Run `skeleton <X.obj>` first: seqgen reads its evidence file (build\skeleton\<X>.evidence.txt) for the X360
// line records, and lays every sequence out on them.
// Per sequence it decodes:
//   the constructor   the owner class (the TTypeInfoPrim name), the index global and the sequence name;
//   Init              m_defaultCategory.Set(<category>), m_ScriptBinds.Add, and stores to the TSequence members it knows;
//   InitEvents        dummy, anim-event, frame-range, jump and length-mod events, in order;
//   the functors      an empty body; direct calls with constant, string or sequence-index arguments on the character
//                     or the sequence; stores of constants to the character's members (offsets probed in our header);
//   InternalTick      the macro's body, then statements read like the functors'.
// Whatever it cannot decode is written as a STUB with a "// seqgen:" note: an event whose functor it cannot read
// gets an empty body, and a sequence whose constructor or events it cannot read is left as marker lines only.
// Every function it decodes is marked STUB too: match the unit, then promote what matches.
// Output: build\seqgen\<X>.cpp; --write also copies it to src\SrcSilentHill\GScript_SilentHill\<X>.cpp (never
// over an existing file). It prints one line per sequence and what it left open.
#include "project.h"
#include "disasm.h"
#include "pdb.h"
#include "probe.h"

#include <windows.h>

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ---- the evidence file ------------------------------------------------------------------------------------------

typedef struct {
    uint32_t off;
    int line;
} Rec;

typedef struct {
    uint32_t va;
    char *name;
    Rec rec[64];
    int nrec;
} EvFn;

static VEC(EvFn) g_ev;
static StrMap g_inst_line; // "<sequence>" -> line of its instance (the dynamic initializer's definition)
static bool g_shv_category; // a category from SHV_SequenceCategories.h is used
static StrMap g_needs;       // decorated names of the methods the functors call
static StrMap g_indices;     // sequence indices the functors pass (declared in AutoGenCharSeq.h)

static void load_evidence(const char *path)
{
    size_t size;
    char *text = (char *)read_file(path, &size);
    if (!text) die("cannot read %s (run skeleton on the object first)", path);
    for (char *line = strtok(text, "\n"); line; line = strtok(NULL, "\n")) {
        char *l = line;
        size_t n = strlen(l);
        if (n && l[n - 1] == '\r') l[--n] = 0;
        if (starts_with(l, "0x")) {
            EvFn f = {0};
            char name[1024];
            if (sscanf(l, "0x%x %1023s", &f.va, name) == 2) {
                f.name = xstrdup(name);
                VEC_PUSH(g_ev, f);
            }
        } else if (starts_with(l, "    lines:") && g_ev.len) {
            EvFn *f = &g_ev.data[g_ev.len - 1];
            for (char *t = l + 10; *t;) {
                while (*t == ' ') t++;
                unsigned off;
                int ln, used;
                if (sscanf(t, "%x:%d%n", &off, &ln, &used) != 2) break;
                if (f->nrec < 64) { f->rec[f->nrec].off = off; f->rec[f->nrec].line = ln; f->nrec++; }
                t += used;
            }
        } else if (starts_with(l, "GENERATED ")) {
            // GENERATED seq_X_namespace::`dynamic initializer for 'seq_X_inst''  (X360 rva ...): lines 27-27 ...
            const char *q = strstr(l, "for '"), *ln = strstr(l, "lines ");
            if (q && ln) {
                q += 5;
                const char *e = strstr(q, "_inst'");
                if (e) {
                    char *seq = xstrndup(q, (size_t)(e - q));
                    strmap_put(&g_inst_line, seq, atoi(ln + 6));
                    free(seq);
                }
            }
        }
    }
    free(text);
}

static const EvFn *ev_at(uint32_t va)
{
    for (size_t i = 0; i < g_ev.len; i++)
        if (g_ev.data[i].va == va) return &g_ev.data[i];
    return NULL;
}

// ---- names from the headers -------------------------------------------------------------------------------------

static StrMap g_category; // "12" -> index into g_catname
static StrVec g_catname;

static void load_categories(const Project *p, const char *rel)
{
    char *path = project_path(p, rel);
    size_t size;
    char *text = (char *)read_file(path, &size);
    if (!text) die("cannot read %s", path);
    for (char *l = strtok(text, "\n"); l; l = strtok(NULL, "\n")) {
        char name[128];
        int v;
        if (sscanf(l, " %127[_A-Za-z0-9] = %d", name, &v) == 2 && starts_with(name, "_sqcat_") &&
            strcmp(name, "_SQCAT_SHV_MAX")) {
            char key[16];
            snprintf(key, sizeof(key), "%d", v);
            if (!strmap_get(&g_category, key, NULL)) {
                VEC_PUSH(g_catname, xstrdup(name));
                strmap_put(&g_category, key, (int64_t)g_catname.len - 1);
            }
        }
    }
    free(text);
    free(path);
}

static const char *category_name(int v)
{
    char key[16];
    int64_t i;
    snprintf(key, sizeof(key), "%d", v);
    return strmap_get(&g_category, key, &i) ? g_catname.data[i] : NULL;
}

// TSequence's members by offset (Scripting.h; the PC layout the matched sequences confirm).
static const char *sequence_member(uint32_t off)
{
    switch (off) {
    case 0x18: return "m_animName";
    case 0x1c: return "m_speed";
    case 0x20: return "m_startFrame";
    case 0x24: return "m_endFrame";
    case 0x28: return "m_boneGroup";
    case 0x2c: return "m_minFrame";
    case 0x30: return "m_maxFrame";
    case 0x34: return "m_style";
    case 0x3c: return "m_stylePoseCounts[0]";
    case 0x40: return "m_stylePoseCounts[1]";
    case 0x44: return "m_stylePoseCounts[2]";
    case 0x48: return "m_stylePoseCounts[3]";
    default: return NULL;
    }
}

// ---- the owner class's members (PC offsets, from our headers) ---------------------------------------------------
// The names and types come from the X360 PDB (the class, its bases, and one level into members of struct type);
// the offsets from a probe of our header (lib/probe.h), since the PC layout differs from the X360 one. The table is
// cached in build\seqgen\members_<class>.tsv.

typedef struct {
    uint32_t off;
    char kind;    // 'b' bool, 'i' an integer type, 'f' float
    char *name;   // "bSawMotorIsOn", "IV.PackTweenOut"
} Member;

static VEC(Member) g_members;
static const Project *g_project;
static char *g_members_cls; // the class the member table is for

static char scalar_kind(const char *type)
{
    if (!strcmp(type, "bool")) return 'b';
    if (!strcmp(type, "float")) return 'f';
    static const char *const ints[] = {"int", "unsigned int", "short", "unsigned short", "long", "unsigned long",
                                       "char", "unsigned char", "signed char"};
    for (size_t k = 0; k < sizeof(ints) / sizeof(ints[0]); k++)
        if (!strcmp(type, ints[k])) return 'i';
    return 0;
}

// "/* +0x12AA */ bool bSawMotorIsOn;" -> type and name; false for arrays, functions and anything else.
static bool member_line(const char *l, char *type, size_t tcap, char *name, size_t ncap)
{
    const char *c = strstr(l, "/* +0x");
    if (!c || !(c = strstr(c, "*/ "))) return false;
    c += 3;
    const char *semi = strchr(c, ';');
    if (!semi || memchr(c, '(', (size_t)(semi - c)) || memchr(c, '[', (size_t)(semi - c)) ||
        memchr(c, ':', (size_t)(semi - c)))
        return false;
    const char *sp = semi;
    while (sp > c && sp[-1] != ' ') sp--;
    if (sp == c) return false;
    snprintf(name, ncap, "%.*s", (int)(semi - sp), sp);
    snprintf(type, tcap, "%.*s", (int)(sp - 1 - c), c);
    return true;
}

static void collect_members(pdb_file *pdb, const char *cls, const char *prefix, int depth, StrVec *names, StrVec *kinds)
{
    uint32_t ti = pdb_udt_by_name(pdb, cls);
    if (!ti) return;
    sb out = {0};
    pdb_print_udt(pdb, ti, &out);
    char *text = xstrdup(sb_str(&out));
    sb_free(&out);
    char *ctx = NULL; // strtok_s: the struct-typed members recurse
    for (char *l = strtok_s(text, "\n", &ctx); l; l = strtok_s(NULL, "\n", &ctx)) {
        char type[256], name[128];
        if (starts_with(l, "struct ")) continue;
        if (!member_line(l, type, sizeof(type), name, sizeof(name))) continue;
        char kind = scalar_kind(type);
        char *full = xsprintf("%s%s", prefix, name);
        if (kind) { VEC_PUSH(*names, full); VEC_PUSH(*kinds, xsprintf("%c", kind)); }
        else if (depth < 1 && !strpbrk(type, "*&<") && pdb_udt_by_name(pdb, type)) {
            char *pre = xsprintf("%s.", full);
            // One level into a struct-typed member: its fields, through the member's name.
            StrVec n2 = {0}, k2 = {0};
            collect_members(pdb, type, pre, depth + 1, &n2, &k2);
            for (size_t q = 0; q < n2.len; q++) { VEC_PUSH(*names, n2.data[q]); VEC_PUSH(*kinds, k2.data[q]); }
            VEC_FREE(n2);
            VEC_FREE(k2);
            free(pre);
            free(full);
        } else
            free(full);
    }
    free(text);
}

// The base classes of cls, nearest first, as the PDB names them.
static void base_chain(pdb_file *pdb, const char *cls, StrVec *out)
{
    char cur[256];
    snprintf(cur, sizeof(cur), "%s", cls);
    for (int guard = 0; guard < 16; guard++) {
        uint32_t ti = pdb_udt_by_name(pdb, cur);
        if (!ti) return;
        sb o = {0};
        pdb_print_udt(pdb, ti, &o);
        const char *t = sb_str(&o), *pub = strstr(t, " : public ");
        char base[256] = "";
        if (pub && sscanf(pub + 10, "%255s", base) == 1) {
            VEC_PUSH(*out, xstrdup(base));
            snprintf(cur, sizeof(cur), "%s", base);
        }
        sb_free(&o);
        if (!*base) return;
    }
}

static void load_members(const char *cls, const char *header_rel)
{
    char *rel = xsprintf("build\\seqgen\\members_%s.tsv", cls);
    char *path = project_path(g_project, rel);
    size_t size;
    char *text = (char *)read_file(path, &size);
    if (!text) {
        char *xpdb = path_join(g_project->x360_dir, "Slayer_r.pdb");
        wchar_t w[MAX_PATH];
        MultiByteToWideChar(CP_ACP, 0, xpdb, -1, w, MAX_PATH);
        pdb_file pdb;
        char err[512];
        if (pdb_open(&pdb, w, err, sizeof(err))) die("%s: %s", xpdb, err);
        StrVec names = {0}, kinds = {0}, chain = {0};
        collect_members(&pdb, cls, "", 0, &names, &kinds);
        base_chain(&pdb, cls, &chain);
        for (size_t q = 0; q < chain.len; q++) collect_members(&pdb, chain.data[q], "", 0, &names, &kinds);
        pdb_close(&pdb);
        Probe pr = {0};
        char *hdr = project_path(g_project, header_rel);
        probe_add_header(&pr, hdr);
        int t = probe_add_type(&pr, cls);
        VEC(int) item = {0};
        for (size_t q = 0; q < names.len; q++) VEC_PUSH(item, probe_add_offset(&pr, t, -1, names.data[q]));
        char *bdir = project_path(g_project, "build\\seqgen");
        make_dirs(bdir);
        char *pname = xsprintf("members_%s", cls);
        bool built = probe_run(&pr, g_project, run_dir(bdir), pname, NULL);
        probe_publish(&pr, bdir);
        sb o = {0};
        if (built)
            for (size_t q = 0; q < names.len; q++) {
                const ProbeItem *it = &pr.items.data[item.data[q]];
                if (it->status == PROBE_OK) sb_printf(&o, "%x\t%s\t%s\n", it->value, kinds.data[q], names.data[q]);
            }
        else
            printf("warning: the member probe of %s does not compile (log %s); member stores stay open\n", cls,
                   pr.log_path);
        write_file(path, sb_str(&o), strlen(sb_str(&o)));
        text = xstrdup(sb_str(&o));
        sb_free(&o);
        probe_free(&pr);
    }
    for (char *l = strtok(text, "\n"); l; l = strtok(NULL, "\n")) {
        Member m = {0};
        char kind, name[256];
        if (sscanf(l, "%x\t%c\t%255s", &m.off, &kind, name) == 3) {
            m.kind = kind;
            m.name = xstrdup(name);
            VEC_PUSH(g_members, m);
        }
    }
    free(text);
}

// The member at a PC offset with the store's width (1 byte: bool or char; 4 bytes: int-like or float).
static const Member *member_at(uint32_t off, int width)
{
    const Member *best = NULL;
    for (size_t k = 0; k < g_members.len; k++) {
        const Member *m = &g_members.data[k];
        if (m->off != off) continue;
        if (width == 1 && m->kind == 'b') return m;
        if (width == 4 && (m->kind == 'i' || m->kind == 'f')) best = m;
    }
    return best;
}

// ---- reading the code -------------------------------------------------------------------------------------------

static const PeImage *g_pe;
static const MapFile *g_map;

static void code_of(uint32_t va, InsnVec *out)
{
    int64_t i = map_find_va(g_map, va);
    if (i < 0) die("0x%08x is not in the map", va);
    uint32_t n = map_func_extent(g_map, g_pe, (size_t)i);
    int64_t off = pe_va_to_off(g_pe, va);
    out->len = 0;
    disasm_x86(g_pe->data + off, n, va, g_map, out);
}

// The full map name of the address the instruction's comment names (the last address before "; "), through an
// incremental-linking thunk; "" when there is none. The printed comment itself is cut at 160 characters.
static const char *sym_of(const Insn *in)
{
    const char *s = strstr(in->text, "; ");
    if (!s) return "";
    const char *h = NULL;
    for (const char *q = in->text; q < s; q++)
        if (q[0] == '0' && q[1] == 'x') h = q;
    if (!h) return s + 2;
    uint32_t va = (uint32_t)strtoul(h, NULL, 16), t = pe_thunk_target(g_pe, va);
    if (t) va = t;
    int64_t i = map_find_va(g_map, va);
    return i >= 0 ? g_map->sym[i].name : s + 2;
}

static bool op_is(const Insn *in, const char *mnemonic)
{
    size_t n = strlen(mnemonic);
    return !strncmp(in->text, mnemonic, n) && (in->text[n] == ' ' || !in->text[n]);
}

// The C string at va, escaped for a string literal; NULL when it is not a plain string.
static char *string_at(uint32_t va)
{
    int64_t off = pe_va_to_off(g_pe, va);
    if (off < 0) return NULL;
    char buf[1024];
    size_t k = 0;
    for (size_t i = (size_t)off; i < g_pe->size && g_pe->data[i] && k < sizeof(buf) - 4; i++) {
        unsigned char c = g_pe->data[i];
        if (c == '"' || c == '\\') { buf[k++] = '\\'; buf[k++] = (char)c; }
        else if (c >= 0x20 && c < 0x7f) buf[k++] = (char)c;
        else return NULL;
    }
    buf[k] = 0;
    return xstrdup(buf);
}

// "0.5f" for __real@3f000000: the shortest spelling that reads back as the same float.
static char *float_text(uint32_t bits)
{
    float f;
    memcpy(&f, &bits, 4);
    char buf[64];
    // Fixed notation as written (180.0f, 0.5f), with the fewest decimals that read back; %g for the rest.
    bool fixed = false;
    for (int dec = 1; dec <= 9 && !fixed; dec++) {
        snprintf(buf, sizeof(buf), "%.*f", dec, (double)f);
        fixed = (float)strtod(buf, NULL) == f && strlen(buf) < 24;
    }
    for (int prec = 1; prec <= 9 && !fixed; prec++) {
        snprintf(buf, sizeof(buf), "%.*g", prec, (double)f);
        if ((float)strtod(buf, NULL) == f) break;
    }
    if (!strpbrk(buf, ".eEn")) strcat(buf, ".0");
    strcat(buf, "f");
    return xstrdup(buf);
}

static bool parse_imm(const char *s, long long *v)
{
    char *end;
    while (*s == ' ') s++;
    if (*s == '-') { *v = -strtoll(s + 1, &end, 0); return end != s + 1; }
    *v = strtoll(s, &end, 0);
    return end != s;
}

// "dword ptr [ebp - 0x3c], 0" -> -0x3c and the value
static bool parse_store(const char *text, const char *width, int *disp, long long *val)
{
    char pat[64];
    snprintf(pat, sizeof(pat), "mov    %s ptr [ebp - ", width);
    if (!starts_with(text, pat)) return false;
    const char *p = text + strlen(pat);
    char *end;
    long d = strtol(p, &end, 0);
    if (strncmp(end, "], ", 3)) return false;
    *disp = -(int)d;
    if (!parse_imm(end + 3, val)) return false;
    if (width[0] == 'd') *val = (int32_t)(uint32_t)*val; // 0xffffffff is -1
    return true;
}

// "dword ptr [eax + 0x18], 0x116d00ac" (any base register) -> 0x18 and the value
static bool parse_member_store(const char *text, const char *width, uint32_t *off, long long *val)
{
    char pat[64];
    snprintf(pat, sizeof(pat), "mov    %s ptr [e", width);
    if (!starts_with(text, pat)) return false;
    const char *p = strstr(text, " + ");
    if (!p) return false;
    char *end;
    *off = (uint32_t)strtoul(p + 3, &end, 0);
    if (strncmp(end, "], ", 3)) return false;
    if (!parse_imm(end + 3, val)) return false;
    if (width[0] == 'd' && *val > 0x7fffffffLL) *val = (int32_t)(uint32_t)*val; // string VAs stay below

    return true;
}

// ---- the decorated name of a method -----------------------------------------------------------------------------

// ?Item_EquipSelected@char_script_Human@@QAEX_N@Z -> name, class and the parameter codes ("_N").
static bool split_method(const char *dec, char *name, char *cls, char *params)
{
    if (dec[0] != '?' || dec[1] == '?' || dec[1] == '$') return false;
    const char *a = strchr(dec + 1, '@');
    if (!a) return false;
    const char *b = strstr(a + 1, "@@");
    if (!b) return false;
    snprintf(name, 128, "%.*s", (int)(a - dec - 1), dec + 1);
    snprintf(cls, 256, "%.*s", (int)(b - a - 1), a + 1);
    const char *q = b + 2;
    // Access and this-qualification ("QAE", "QBE"), then the return type.
    if (!strchr("ABCDEFIJKLMNQRSTUV", q[0]) || !q[1] || !q[2]) return false;
    q += 3;
    if (*q == 'X') q++;
    else if (*q == '_' && q[1] == 'N') q += 2;
    else if (strchr("DEFGHIJKMN", *q)) q++;
    else return false;
    const char *z = strstr(q, "@Z");
    if (!z) {
        if (!strcmp(q, "XZ")) { params[0] = 0; return true; }
        return false;
    }
    snprintf(params, 64, "%.*s", (int)(z - q), q);
    if (!strcmp(params, "X")) params[0] = 0;
    return true;
}

static bool has_back(char back[][4], int n, const char *t)
{
    for (int k = 0; k < n; k++)
        if (!strcmp(back[k], t)) return true;
    return false;
}

// The parameter codes one at a time: H I F G D E M N _N, and PBD (const char*); a digit repeats an earlier
// multi-character type, as the decoration does. Anything else stops.
static int param_list(const char *codes, char out[][4], int max)
{
    int n = 0;
    char back[10][4];
    int nback = 0;
    for (const char *c = codes; *c && n < max;) {
        if (c[0] == '_' && c[1] == 'N') {
            strcpy(out[n++], "_N");
            if (nback < 10 && !has_back(back, nback, "_N")) strcpy(back[nback++], "_N");
            c += 2;
        }
        else if (!strncmp(c, "PBD", 3)) {
            strcpy(out[n++], "PBD");
            if (nback < 10 && !has_back(back, nback, "PBD")) strcpy(back[nback++], "PBD");
            c += 3;
        } else if (*c >= '0' && *c <= '9') {
            if (*c - '0' >= nback) return -1;
            strcpy(out[n++], back[*c - '0']);
            c++;
        } else if (strchr("HIFGDEMN", *c)) { out[n][0] = *c; out[n][1] = 0; n++; c++; }
        else return -1;
    }
    return n;
}

// ---- one functor ------------------------------------------------------------------------------------------------

typedef struct {
    StrVec stmt;      // "c.Item_EquipSelected(false);"
    char *why;        // why it could not be read, or NULL
} Body;

// The statements of a functor (c in [ebp - 8], the sequence in [ebp - 4]) or of a tick (tick != 0: c in [ebp - 4],
// the sequence is this, in [ebp - 8]), after the store that starts them.
static void functor_body(uint32_t va, Body *b, bool tick, bool members)
{
    InsnVec v = {0};
    code_of(va, &v);
    memset(b, 0, sizeof(*b));
    // push ebp; mov ebp, esp; sub esp, 8; mov eax, [ebp+8]; mov [ebp-4], eax; mov ecx, [ebp+0xc]; mov [ebp-8], ecx
    size_t i = 0;
    const char *start = tick ? "dword ptr [ebp - 4], ecx" : "dword ptr [ebp - 8], ecx";
    while (i < v.len && !strstr(v.data[i].text, start)) i++;
    if (i == v.len) { b->why = "unexpected prologue"; return; }
    i++;
    // Arguments pushed since the last call, last argument first.
    char args[16][64];
    int nargs = 0;
    const char *self = NULL;
    // Open ifs: a bool call's result tested and jumped over (je: if (call), jne: if (!call)); each closes at its
    // jump target, folding the statements since it opened into one.
    struct { uint32_t end; size_t from; char *cond; } ifs[4];
    int nif = 0;
    bool last_bool = false;
    for (; i < v.len; i++) {
        const Insn *in = &v.data[i];
        long long imm;
        while (nif && in->va == ifs[nif - 1].end) {
            if (nargs || self || b->stmt.len == ifs[nif - 1].from) { b->why = "statement"; goto done; }
            size_t from = ifs[nif - 1].from;
            char *body = xstrdup("");
            for (size_t k = from; k < b->stmt.len; k++) {
                char *t = xsprintf("%s%s%s", body, *body ? " " : "", b->stmt.data[k]);
                free(body);
                free(b->stmt.data[k]);
                body = t;
            }
            b->stmt.len = from;
            bool one = !strchr(body, ';') || strchr(body, ';') == body + strlen(body) - 1;
            VEC_PUSH(b->stmt, one ? xsprintf("if (%s) %s", ifs[nif - 1].cond, body)
                                  : xsprintf("if (%s) { %s }", ifs[nif - 1].cond, body));
            free(body);
            free(ifs[--nif].cond);
            last_bool = false;
        }
        if (op_is(in, "mov") && strstr(in->text, "esp, ebp")) break;
        // movzx e?x, al; test e?x, e?x; je/jne <forward target>, after a call returning bool.
        if (starts_with(in->text, "movzx  e") && strstr(in->text, ", al") && last_bool && b->stmt.len && i + 2 < v.len &&
            starts_with(v.data[i + 1].text, "test   e") && (op_is(&v.data[i + 2], "je") || op_is(&v.data[i + 2], "jne"))) {
            uint32_t target = (uint32_t)strtoul(v.data[i + 2].text + 7, NULL, 16);
            if (nif == 4 || target <= v.data[i + 2].va || target > v.data[v.len - 1].va) { b->why = "statement"; goto done; }
            char *call = b->stmt.data[--b->stmt.len];
            call[strlen(call) - 1] = 0; // the ';'
            ifs[nif].end = target;
            ifs[nif].from = b->stmt.len;
            ifs[nif].cond = op_is(&v.data[i + 2], "je") ? xstrdup(call) : xsprintf("!%s", call);
            nif++;
            free(call);
            last_bool = false;
            i += 2;
            continue;
        }
        last_bool = false;
        if (op_is(in, "push") && starts_with(sym_of(in), "??_C@")) {
            char *str = string_at((uint32_t)strtoul(in->text + 7, NULL, 16));
            if (!str || strlen(str) > 60) { free(str); b->why = "string argument"; goto done; }
            if (nargs < 16) snprintf(args[nargs++], 64, "S%s", str);
            free(str);
            continue;
        }
        if (op_is(in, "push") && parse_imm(in->text + 4, &imm) && !strstr(in->text, "; ")) {
            if (nargs < 16) snprintf(args[nargs++], 64, "%lld", imm);
            continue;
        }
        if (op_is(in, "push") && (strstr(in->text, "ecx") || strstr(in->text, "eax")) && i + 2 < v.len &&
            !strncmp(v.data[i + 2].text, "fstp   dword ptr [esp]", 22)) {
            const Insn *ld = &v.data[i + 1];
            char *ft = NULL;
            if (starts_with(ld->text, "fldz")) ft = xstrdup("0.0f");
            else if (starts_with(ld->text, "fld1")) ft = xstrdup("1.0f");
            else if (starts_with(ld->text, "fld    dword ptr [0x") && strstr(ld->text, "__real@"))
                ft = float_text((uint32_t)strtoul(strstr(ld->text, "__real@") + 7, NULL, 16));
            if (!ft) { b->why = "float argument"; goto done; }
            if (nargs < 16) snprintf(args[nargs++], 64, "F%s", ft);
            free(ft);
            i += 2;
            continue;
        }
        // A sequence index passed by value: mov dx, word ptr [0x...] ; ?sq_idx_<name>@@3FA, then push edx.
        if (starts_with(in->text, "mov    ") && strstr(in->text, ", word ptr [0x") && starts_with(sym_of(in), "?sq_idx_") &&
            i + 1 < v.len && op_is(&v.data[i + 1], "push")) {
            const char *sym = sym_of(in), *e = strstr(sym, "@@");
            if (e && nargs < 16) {
                snprintf(args[nargs++], 64, "I%.*s", (int)(e - sym - 1), sym + 1);
                strmap_put(&g_indices, args[nargs - 1] + 1, 1);
            }
            i++;
            continue;
        }
        // A store of a constant to one of c's members: mov e?x, [c]; mov byte/dword ptr [e?x + off], imm (or a float
        // through movss). The names come from the owner class's member table.
        {
            const char *cslot = tick ? "dword ptr [ebp - 4]" : "dword ptr [ebp - 8]";
            if (members && starts_with(in->text, "mov    e") && in->text[9] == 'x' && strstr(in->text, cslot) &&
                in->text[8] != 'c' && i + 1 < v.len) {
                char reg[4];
                snprintf(reg, sizeof(reg), "%.3s", in->text + 7);
                const Insn *nx = &v.data[i + 1];
                char pb[48], pd[48];
                snprintf(pb, sizeof(pb), "mov    byte ptr [%s + ", reg);
                snprintf(pd, sizeof(pd), "mov    dword ptr [%s + ", reg);
                uint32_t off;
                long long val;
                // A member passed by value: mov e?x, [c]; mov e?x, dword ptr [e?x + off]; push e?x.
                char pl[48];
                snprintf(pl, sizeof(pl), ", dword ptr [%s + ", reg);
                if (starts_with(nx->text, "mov    e") && strstr(nx->text, pl) && i + 2 < v.len &&
                    op_is(&v.data[i + 2], "push") && !strncmp(v.data[i + 2].text + 7, nx->text + 7, 3)) {
                    const Member *m = member_at((uint32_t)strtoul(strstr(nx->text, pl) + strlen(pl), NULL, 0), 4);
                    if (!m) { b->why = "member argument"; goto done; }
                    if (nargs < 16) snprintf(args[nargs++], 64, "Mc.%s", m->name);
                    i += 2;
                    continue;
                }
                if ((starts_with(nx->text, pb) && parse_member_store(nx->text, "byte", &off, &val)) ||
                    (starts_with(nx->text, pd) && parse_member_store(nx->text, "dword", &off, &val))) {
                    int width = starts_with(nx->text, pb) ? 1 : 4;
                    const Member *m = member_at(off, width);
                    if (!m || nargs || (m->kind == 'b' && val != 0 && val != 1) || m->kind == 'f') {
                        b->why = "member store";
                        goto done;
                    }
                    VEC_PUSH(b->stmt, m->kind == 'b' ? xsprintf("c.%s = %s;", m->name, val ? "true" : "false")
                                                    : xsprintf("c.%s = %lld;", m->name, val));
                    i++;
                    continue;
                }
                // mov e?x, [c]; movss xmm0, [__real@...]; movss dword ptr [e?x + off], xmm0
                if (i + 2 < v.len && starts_with(nx->text, "movss  xmm0, dword ptr [0x") && strstr(nx->text, "__real@")) {
                    const Insn *st = &v.data[i + 2];
                    char ps[48];
                    snprintf(ps, sizeof(ps), "movss  dword ptr [%s + ", reg);
                    if (starts_with(st->text, ps) && strstr(st->text, "], xmm0")) {
                        uint32_t foff = (uint32_t)strtoul(st->text + strlen(ps), NULL, 0);
                        const Member *m = member_at(foff, 4);
                        if (!m || m->kind != 'f' || nargs) { b->why = "member store"; goto done; }
                        char *ft = float_text((uint32_t)strtoul(strstr(nx->text, "__real@") + 7, NULL, 16));
                        VEC_PUSH(b->stmt, xsprintf("c.%s = %s;", m->name, ft));
                        free(ft);
                        i += 2;
                        continue;
                    }
                }
            }
        }
        // A virtual call on c: mov R1, [c]; mov R2, [R1]; mov ecx, [c]; mov R3, [R2 + slot]; call R3. The slot's method
        // is read from the owner class's retail vtable (??_7<class>@@6B@).
        const char *vcall = NULL;
        {
            const char *cslot = tick ? "dword ptr [ebp - 4]" : "dword ptr [ebp - 8]";
            char cload[64];
            snprintf(cload, sizeof(cload), "mov    ecx, %s", cslot);
            if (members && starts_with(in->text, "mov    e") && strstr(in->text, cslot) && i + 4 < v.len &&
                starts_with(v.data[i + 1].text, "mov    e") && !strcmp(v.data[i + 2].text, cload) &&
                starts_with(v.data[i + 3].text, "mov    e") && starts_with(v.data[i + 4].text, "call   e")) {
                char r1[4], r2[4], p1[40], p2[40];
                snprintf(r1, sizeof(r1), "%.3s", in->text + 7);
                snprintf(r2, sizeof(r2), "%.3s", v.data[i + 1].text + 7);
                snprintf(p1, sizeof(p1), ", dword ptr [%s]", r1);
                snprintf(p2, sizeof(p2), ", dword ptr [%s", r2);
                const char *t3 = v.data[i + 3].text, *s3 = strstr(t3, p2);
                if (strstr(v.data[i + 1].text, p1) && s3 && !strncmp(v.data[i + 4].text + 7, t3 + 7, 3)) {
                    uint32_t slot = 0;
                    if (s3[strlen(p2)] == ' ') slot = (uint32_t)strtoul(s3 + strlen(p2) + 3, NULL, 0); // "[edx + 0x40]"
                    char vtname[300];
                    snprintf(vtname, sizeof(vtname), "??_7%s@@6B@", g_members_cls);
                    const MapSym *vt = map_find_name(g_map, vtname);
                    int64_t off = vt ? pe_va_to_off(g_pe, vt->va + slot) : -1;
                    if (off >= 0) {
                        uint32_t fn = *(const uint32_t *)(g_pe->data + off), t = pe_thunk_target(g_pe, fn);
                        int64_t mi = map_find_va(g_map, t ? t : fn);
                        if (mi >= 0) vcall = g_map->sym[mi].name;
                    }
                    if (!vcall) { b->why = "virtual call"; goto done; }
                    self = "c.";
                    i += 4;
                    in = &v.data[i];
                }
            }
        }
        if (!vcall && !strcmp(in->text, "mov    ecx, dword ptr [ebp - 8]")) { self = tick ? "" : "c."; continue; }
        if (!vcall && !strcmp(in->text, "mov    ecx, dword ptr [ebp - 4]")) { self = tick ? "c." : "s."; continue; }
        if (op_is(in, "call") && (vcall || *sym_of(in))) {
            char name[128], cls[256], params[64], plist[16][4];
            const char *callee = vcall ? vcall : sym_of(in);
            if (!self || !split_method(callee, name, cls, params)) { b->why = "call"; goto done; }
            int np = param_list(params, plist, 16);
            if (np < 0 || np != nargs) { b->why = "call arguments"; goto done; }
            char text[512];
            snprintf(text, sizeof(text), "%s%s(", self, name);
            for (int k = 0; k < np; k++) {
                const char *a = args[nargs - 1 - k], *code = plist[k];
                char one[80];
                if (a[0] == 'S') {
                    if (strcmp(code, "PBD")) { b->why = "string argument"; goto done; }
                    snprintf(one, sizeof(one), "\"%s\"", a + 1);
                } else if (a[0] == 'I') {
                    if (strcmp(code, "F")) { b->why = "index argument"; goto done; }
                    snprintf(one, sizeof(one), "%s", a + 1);
                } else if (a[0] == 'M') {
                    // A member of c, for an int or unsigned int parameter only (the decoration cannot tell an
                    // enum member from an int one, and an enum parameter would not take an int).
                    if (strcmp(code, "H") && strcmp(code, "I")) { b->why = "member argument"; goto done; }
                    snprintf(one, sizeof(one), "%s", a + 1);
                } else if (!strcmp(code, "_N")) snprintf(one, sizeof(one), "%s", strcmp(a, "0") ? "true" : "false");
                else if (!strcmp(code, "M")) {
                    if (a[0] != 'F') { b->why = "float argument"; goto done; }
                    snprintf(one, sizeof(one), "%s", a + 1);
                } else {
                    if (a[0] == 'F') { b->why = "argument type"; goto done; }
                    snprintf(one, sizeof(one), "%s", a);
                }
                strcat(text, k ? ", " : "");
                strcat(text, one);
            }
            strcat(text, ");");
            strmap_put(&g_needs, callee, 1);
            VEC_PUSH(b->stmt, xstrdup(text));
            {
                const char *at = strstr(callee, "@@");
                last_bool = at && strlen(at) > 6 && !strncmp(at + 5, "_N", 2); // "@@QAE_N..." returns bool
            }
            nargs = 0;
            self = NULL;
            continue;
        }
        b->why = "statement";
        goto done;
    }
    if (nargs || self || nif) b->why = "statement";
done:
    VEC_FREE(v);
}

// ---- one sequence -----------------------------------------------------------------------------------------------

typedef struct {
    char kind;        // 'D' dummy, 'A' anim event, 'F' frame range
    long long a, b, c; // A: the event; F: start, end, duration
    uint32_t functor;
} Event;

typedef struct {
    char *name;       // seq_BareHands_Equip
    uint32_t ctor, init, events, tick;
    VEC(uint32_t) functors;
    // decoded
    char *owner, *index, *seqname;
    StrVec init_stmt;
    char *init_why, *events_why, *ctor_why;
    VEC(Event) ev;
} Seq;

static void decode_ctor(Seq *s)
{
    InsnVec v = {0};
    code_of(s->ctor, &v);
    for (size_t i = 0; i < v.len; i++) {
        const Insn *in = &v.data[i];
        const char *sym = sym_of(in);
        uint32_t off;
        long long val;
        if (op_is(in, "push") && starts_with(sym, "??_C@") && !s->owner)
            s->owner = string_at((uint32_t)strtoul(in->text + 7, NULL, 16));
        else if (op_is(in, "push") && starts_with(sym, "?sq_idx_")) {
            const char *e = strstr(sym, "@@");
            if (e) s->index = xstrndup(sym + 1, (size_t)(e - sym - 1));
        } else if (parse_member_store(in->text, "dword", &off, &val) && off == 0x14)
            s->seqname = string_at((uint32_t)val);
    }
    if (!s->owner || !s->index || !s->seqname || !starts_with(s->owner, "char_script_"))
        s->ctor_why = "constructor";
    VEC_FREE(v);
}

static void decode_init(Seq *s)
{
    InsnVec v = {0};
    code_of(s->init, &v);
    // `this` is stored to its slot once the frame is set up: [ebp - 4], or lower under an exception frame.
    size_t i = 0;
    while (i < v.len && !(starts_with(v.data[i].text, "mov    dword ptr [ebp - ") && strstr(v.data[i].text, "], ecx")))
        i++;
    if (i == v.len) { s->init_why = "prologue"; VEC_FREE(v); return; }
    char self[64];
    snprintf(self, sizeof(self), "%.*s", (int)(strstr(v.data[i].text, "], ecx") - (v.data[i].text + 7) + 1),
             v.data[i].text + 7); // "dword ptr [ebp - 0x14]"
    long long pushed = -1;
    char *bind = NULL; // the string of a TString temporary under construction
    for (i++; i < v.len; i++) {
        const Insn *in = &v.data[i];
        const char *t = in->text, *sym = sym_of(in);
        uint32_t off;
        long long val;
        // Frame and register traffic: this loads, temporaries, the exception state and the epilogue.
        if (op_is(in, "pop") || op_is(in, "ret") || strstr(t, "esp, ebp") || strstr(t, "fs:[0]") ||
            (starts_with(t, "mov    e") && strstr(t, self)) || !strcmp(t, "add    ecx, 0x50") ||
            !strcmp(t, "add    ecx, 0x5c") || !strcmp(t, "mov    ecx, dword ptr [ebp - 0xc]") ||
            (strcmp(self, "dword ptr [ebp - 4]") && (starts_with(t, "mov    dword ptr [ebp - 4], ") || starts_with(t, "mov    byte ptr [ebp - 4], "))) ||
            (starts_with(t, "mov    dword ptr [ebp - ") && (strstr(t, "], eax") || strstr(t, "], ecx") || strstr(t, "], edx"))) ||
            (starts_with(t, "mov    e") && strstr(t, ", dword ptr [ebp - ")) || starts_with(t, "lea    ecx, [ebp - ") ||
            !strcmp(t, "push   eax") || !strcmp(t, "push   ecx") || !strcmp(t, "push   edx"))
            continue;
        if (op_is(in, "push") && starts_with(sym, "??_C@")) {
            free(bind);
            bind = string_at((uint32_t)strtoul(t + 7, NULL, 16));
            if (!bind) { s->init_why = "string"; break; }
            continue;
        }
        if (op_is(in, "push") && parse_imm(t + 4, &val)) { pushed = val; continue; }
        if (op_is(in, "call") && !strcmp(sym, "??0TString@@QAE@PBD@Z") && bind) continue;
        if (op_is(in, "call") && !strcmp(sym, "??1TString@@QAE@XZ")) continue;
        if (op_is(in, "call") && !strcmp(sym, "?Add@?$TArray@UTString@@@@QAEHABUTString@@@Z") && bind) {
            VEC_PUSH(s->init_stmt, xsprintf("m_ScriptBinds.Add(TString(\"%s\"));", bind));
            free(bind);
            bind = NULL;
            continue;
        }
        if (op_is(in, "call") && starts_with(sym, "?Set@?$TBitField@")) {
            const char *n = category_name((int)pushed);
            if (!n) { s->init_why = "category"; break; }
            if (pushed >= 46) g_shv_category = true;
            VEC_PUSH(s->init_stmt, xsprintf("m_defaultCategory.Set(%s);", n));
            pushed = -1;
            continue;
        }
        if (parse_member_store(t, "dword", &off, &val) && sequence_member(off)) {
            if (off == 0x18) {
                char *str = string_at((uint32_t)val);
                if (!str) { s->init_why = "animation name"; break; }
                VEC_PUSH(s->init_stmt, xsprintf("m_animName = \"%s\";", str));
                free(str);
            } else
                VEC_PUSH(s->init_stmt, xsprintf("%s = %lld;", sequence_member(off), val));
            continue;
        }
        // movss xmm0, dword ptr [0x...] ; __real@xxxxxxxx  then  movss dword ptr [e?x + off], xmm0
        if (starts_with(t, "movss  xmm0, dword ptr [0x") && strstr(t, "__real@") && i + 1 < v.len) {
            uint32_t bits = (uint32_t)strtoul(strstr(t, "__real@") + 7, NULL, 16);
            size_t j = i + 1;
            if (starts_with(v.data[j].text, "mov    e") && strstr(v.data[j].text, self) && j + 1 < v.len) j++;
            const Insn *st = &v.data[j];
            const char *p = strstr(st->text, " + ");
            if (!starts_with(st->text, "movss  dword ptr [e") || !p) { s->init_why = "float store"; break; }
            off = (uint32_t)strtoul(p + 3, NULL, 0);
            if (!sequence_member(off)) { s->init_why = "member"; break; }
            char *ft = float_text(bits);
            VEC_PUSH(s->init_stmt, xsprintf("%s = %s;", sequence_member(off), ft));
            free(ft);
            i = j;
            continue;
        }
        s->init_why = xsprintf("statement %.40s", t);
        break;
    }
    free(bind);
    VEC_FREE(v);
}

static void decode_events(Seq *s)
{
    InsnVec v = {0};
    code_of(s->events, &v);
    struct { int disp; long long val; char w; } st[64];
    int nst = 0, base = 0;
    uint32_t functor = 0;
    size_t i = 0;
    // The macro's opening: if (m_eventsInitialized) return; m_eventsInitialized = true; int curSeqFrame = 0;
    while (i < v.len && strcmp(v.data[i].text, "mov    dword ptr [ebp - 4], 0")) i++;
    if (i == v.len) { s->events_why = "opening"; goto done; }
    for (i++; i < v.len; i++) {
        const Insn *in = &v.data[i];
        int disp;
        long long val;
        if (parse_store(in->text, "dword", &disp, &val) || parse_store(in->text, "byte", &disp, &val)) {
            if (nst < 64) { st[nst].disp = disp; st[nst].val = val; st[nst].w = in->text[7]; nst++; }
            continue;
        }
        if (starts_with(in->text, "lea    esi, [ebp - ")) { base = -(int)strtol(in->text + 19, NULL, 0); continue; }
        if (op_is(in, "push") && starts_with(sym_of(in), "?func@functor@")) {
            const MapSym *m = map_find_name(g_map, sym_of(in));
            functor = m ? m->va : 0;
            continue;
        }
        if (op_is(in, "call") && starts_with(sym_of(in), "?AddEvent@TSequence@scripting@@")) {
            const char *sym = sym_of(in);
            Event e = {0};
            e.functor = functor;
            if (!functor) { s->events_why = "functor"; goto done; }
            if (strstr(sym, "UTDummyCondition@")) {
                if (nst) { s->events_why = "dummy condition"; goto done; }
                e.kind = 'D';
            } else if (strstr(sym, "UTAnimEventCondition@")) {
                if (nst != 1 || st[0].val < 0 || st[0].val > 3) { s->events_why = "anim event"; goto done; }
                e.kind = 'A';
                e.a = st[0].val;
            } else if (strstr(sym, "UTJumpCondition@") || strstr(sym, "UTLengthModCondition@")) {
                if (nst != 1 || st[0].w != 'd') { s->events_why = "jump or length condition"; goto done; }
                e.kind = strstr(sym, "UTJumpCondition@") ? 'J' : 'L';
                e.a = st[0].val;
            } else if (strstr(sym, "UTFrameRangeCondition@")) {
                bool have[3] = {0};
                for (int k = 0; k < nst; k++) {
                    int rel = st[k].disp - base;
                    if (rel == 0 && st[k].w == 'd') { e.c = st[k].val; have[0] = true; }
                    else if (rel == 0x18 && st[k].w == 'd') { e.a = st[k].val; have[1] = true; }
                    else if (rel == 0x1c && st[k].w == 'd') { e.b = st[k].val; have[2] = true; }
                    else if ((rel == 0x2c || rel == 0x2d) && st[k].w == 'b' && st[k].val == 0) {}
                    else { s->events_why = "frame range condition"; goto done; }
                }
                if (!have[0] || !have[1] || !have[2]) { s->events_why = "frame range condition"; goto done; }
                e.kind = 'F';
            } else {
                s->events_why = "condition type";
                goto done;
            }
            VEC_PUSH(s->ev, e);
            nst = 0;
            base = 0;
            functor = 0;
            continue;
        }
    }
done:
    VEC_FREE(v);
}

// ---- the unit's lines -------------------------------------------------------------------------------------------

typedef struct {
    char **text, **marks; // a line's code, and the markers that go at its end
    size_t n;
} Lines;

static void put(Lines *L, int line, const char *s)
{
    if (line < 1) line = 1;
    if ((size_t)line > L->n) {
        L->text = xrealloc(L->text, (size_t)line * sizeof(char *));
        L->marks = xrealloc(L->marks, (size_t)line * sizeof(char *));
        for (size_t k = L->n; k < (size_t)line; k++) L->text[k] = L->marks[k] = NULL;
        L->n = (size_t)line;
    }
    char **t = &L->text[line - 1];
    if (!*t || !**t) { free(*t); *t = xstrdup(s); }
    else if (*s) {
        // A second thing on one line (the X360 build puts some sequences' events all on one line).
        const char *q = s;
        while (*q == '	') q++;
        char *joined = xsprintf("%s %s", *t, q);
        free(*t);
        *t = joined;
    }
}

static void mark(Lines *L, int line, uint32_t va, bool claim, const char *why)
{
    char *m = why ? xsprintf(" // STUB: SHH 0x%08x // seqgen: %s", va, why) : xsprintf(" // %s: SHH 0x%08x",
                                                                                    claim ? "FUNCTION" : "STUB", va);
    char **t = &L->marks[line - 1];
    char *joined = xsprintf("%s%s", *t ? *t : "", m);
    free(*t);
    *t = joined;
    free(m);
}

// The first empty line in [from, to], else `to + 1` would collide: then `from` (joined, which a directive cannot be).
static int free_line(const Lines *L, int from, int to)
{
    for (int l = from; l <= to; l++)
        if ((size_t)l > L->n || ((!L->text[l - 1] || !*L->text[l - 1]) && !L->marks[l - 1])) return l;
    return from;
}

static int first_line(uint32_t va) { const EvFn *f = ev_at(va); return f && f->nrec ? f->rec[0].line : 0; }

static const char *anim_event_name(long long v)
{
    static const char *const n[] = {"None", "Enter", "Exit", "AnimEnd"};
    return n[v];
}

int main(int argc, char **argv)
{
    set_tool_name("seqgen");
    const char *obj = NULL;
    bool write = false;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--write")) write = true;
        else if (!obj) obj = argv[i];
        else obj = NULL;
    }
    if (!obj || !ends_with_ci(obj, ".obj")) { fprintf(stderr, "usage: seqgen <X.obj> [--write]\n"); return 2; }
    Project p;
    project_load(&p);
    PeImage pe;
    MapFile map;
    project_load_retail(&p, &pe, &map);
    disasm_set_image(&pe);
    g_pe = &pe;
    g_project = &p;
    g_map = &map;
    char *base = xstrndup(obj, strlen(obj) - 4);
    char *evrel = xsprintf("build\\skeleton\\%s.evidence.txt", base);
    char *evpath = project_path(&p, evrel);
    load_evidence(evpath);
    load_categories(&p, "src\\SrcCore\\GScriptCore\\Scripting.h");
    load_categories(&p, "src\\SrcSilentHill\\GScript_SilentHill\\SHV_SequenceCategories.h");

    // The object's functions, grouped into sequences by their namespace.
    VEC(Seq) seqs = {0};
    for (size_t i = 0; i < map.nsym; i++) {
        const MapSym *m = &map.sym[i];
        if (!m->is_func || _stricmp(m->owner, obj) || (i && map.sym[i - 1].va == m->va)) continue;
        const char *ns = strstr(m->name, "_namespace@@");
        if (!ns) continue;
        const char *st = ns;
        while (st > m->name && st[-1] != '@') st--;
        char *name = xstrndup(st, (size_t)(ns - st));
        size_t k = 0;
        while (k < seqs.len && strcmp(seqs.data[k].name, name)) k++;
        if (k == seqs.len) { Seq s = {0}; s.name = name; VEC_PUSH(seqs, s); }
        else free(name);
        Seq *s = &seqs.data[k];
        if (starts_with(m->name, "??0")) s->ctor = m->va;
        else if (starts_with(m->name, "?InitEvents@")) s->events = m->va;
        else if (starts_with(m->name, "?Init@")) s->init = m->va;
        else if (starts_with(m->name, "?InternalTick@")) s->tick = m->va;
        else if (starts_with(m->name, "?func@functor@")) VEC_PUSH(s->functors, m->va);
    }
    if (!seqs.len) die("%s has no script sequences", obj);

    Lines L = {0};
    char *owner_header = NULL;
    int open = 0, generated = 0;
    // Sequences with X360 lines first, then those without (appended after the last line, so they collide with none).
    for (int pass = 0; pass < 2; pass++)
    for (size_t k = 0; k < seqs.len; k++) {
        Seq *s = &seqs.data[k];
        if (!s->ctor || !s->init || !s->events || !s->tick) die("%s: %s lacks a member function", obj, s->name);
        bool has_lines = first_line(s->ctor) && first_line(s->init) && first_line(s->events) && first_line(s->tick);
        if (has_lines == (pass == 1)) continue;
        decode_ctor(s);
        decode_init(s);
        decode_events(s);
        if (!s->events_why && s->ev.len != s->functors.len) s->events_why = "event count";
        bool whole = !s->ctor_why && !s->events_why;
        if (s->owner && !owner_header && starts_with(s->owner, "char_script_"))
            owner_header = xsprintf("SHV_%sCharacter.h", s->owner + 12);
        if (s->owner && owner_header && !g_members_cls) {
            char *rel = xsprintf("src\\SrcSilentHill\\GScript_SilentHill\\%s", owner_header);
            char *abs = project_path(&p, rel);
            if (file_exists(abs)) {
                load_members(s->owner, rel);
                g_members_cls = xstrdup(s->owner);
            }
            free(abs);
            free(rel);
        }
        bool mem = g_members_cls && s->owner && !strcmp(s->owner, g_members_cls);
        int lc = first_line(s->ctor), li = first_line(s->init), le = first_line(s->events),
            lt = first_line(s->tick);
        bool appended = !lc || !li || !le || !lt;
        if (appended) {
            // No X360 lines (the sequence is PC-only or its lines were lost): appended after the last line.
            lc = (int)L.n + 3;
            li = lc + 2;
            le = li + 1 + (int)s->init_stmt.len;
            lt = le + 1 + (int)s->functors.len;
        }
        int64_t inst = 0;
        if (appended || !strmap_get(&g_inst_line, s->name, &inst)) inst = lt + 2;
        printf("%s: %zu events%s", s->name, s->ev.len, appended ? ", no X360 lines (appended)" : "");
        if (!whole) {
            // Marker lines only: the constructor, Init, InitEvents and the functors stay open.
            printf(", left as markers (%s)\n", s->ctor_why ? s->ctor_why : s->events_why);
            uint32_t all[3] = {s->ctor, s->init, s->events};
            int lines[3] = {lc, li, le};
            for (int q = 0; q < 3; q++) { put(&L, lines[q], ""); mark(&L, lines[q], all[q], false, NULL); }
            for (size_t f = 0; f < s->functors.len; f++) {
                int ln = le + 1 + (int)f;
                put(&L, ln, "");
                mark(&L, ln, s->functors.data[f], false, NULL);
            }
            put(&L, lt, "");
            mark(&L, lt, s->tick, false, NULL);
            open += 4 + (int)s->functors.len;
            continue;
        }
        put(&L, lc > 3 ? lc - 1 : 3, xsprintf("short %s;", s->index)); // the index, just above its sequence
        char *seqdef = xsprintf("SCRIPT_SEQUENCE(%s, %s, \"%s\", %s)", s->name, s->owner, s->seqname, s->index);
        put(&L, lc, seqdef);
        mark(&L, lc, s->ctor, false, NULL);
        put(&L, li, xsprintf("SCRIPT_SEQUENCE_INIT(%s)", s->name));
        mark(&L, li, s->init, false, s->init_why);
        // Categories on the lines after Init's; the member stores end on Init's second line record.
        const EvFn *fi = ev_at(s->init);
        int last = fi && fi->nrec > 1 && !appended ? fi->rec[1].line : li + 1, ncat = 0;
        for (size_t q = 0; q < s->init_stmt.len; q++) ncat += starts_with(s->init_stmt.data[q], "m_defaultCategory");
        int nmem = (int)s->init_stmt.len - ncat, line = li + 1;
        for (size_t q = 0; q < s->init_stmt.len; q++) {
            if (q == (size_t)ncat && last - nmem + 1 > line) line = last - nmem + 1;
            if (line > le) line = le;
            if (line < li) line = li;
            put(&L, line++, xsprintf("\t%s", s->init_stmt.data[q]));
        }
        put(&L, le, xsprintf("SCRIPT_SEQUENCE_EVENTS(%s)", s->name));
        mark(&L, le, s->events, false, NULL);
        for (size_t q = 0; q < s->ev.len; q++) {
            const Event *e = &s->ev.data[q];
            char cond[160];
            if (e->kind == 'D') snprintf(cond, sizeof(cond), "TDummyCondition condition");
            else if (e->kind == 'A')
                snprintf(cond, sizeof(cond), "TAnimEventCondition condition(TAnimEventCondition::%s)",
                         anim_event_name(e->a));
            else if (e->kind == 'J') snprintf(cond, sizeof(cond), "TJumpCondition condition(%lld)", e->a);
            else if (e->kind == 'L') snprintf(cond, sizeof(cond), "TLengthModCondition condition(%lld)", e->a);
            else snprintf(cond, sizeof(cond), "TFrameRangeCondition condition(%lld, %lld, %lld)", e->a, e->b, e->c);
            Body b;
            functor_body(e->functor, &b, false, mem);
            // The event's lines: its functor's records after the first; statements at those with an offset.
            const EvFn *ff = ev_at(e->functor);
            int lopen = le + 1 + (int)q, stl[16], nstl = 0;
            if (ff && ff->nrec) {
                lopen = ff->nrec > 1 && ff->rec[1].off == 0 ? ff->rec[1].line : ff->rec[0].line + 1;
                if (ff->nrec == 1) lopen = ff->rec[0].line;
                for (int r = 1; r < ff->nrec && nstl < 16; r++)
                    if (ff->rec[r].off && ff->rec[r].line > lopen && (!nstl || ff->rec[r].line > stl[nstl - 1]))
                        stl[nstl++] = ff->rec[r].line;
            }
            if (lopen >= lt) lopen = lt > le ? lt - 1 : lt;
            if (lopen < le) lopen = le;
            char *head = xsprintf("\tSCRIPT_SEQUENCE_EVENT(%s, %s, %s,", s->name, s->owner, cond);
            bool multi = nstl > 0 && stl[nstl - 1] < lt && stl[0] > lopen;
            if (b.why || !b.stmt.len) {
                char *one = xsprintf("%s )", head);
                put(&L, lopen, one);
                mark(&L, lopen, e->functor, false, b.why ? xsprintf("functor %s", b.why) : NULL);
                free(one);
            } else if (!multi) {
                char *one = xsprintf("%s", head);
                for (size_t q2 = 0; q2 < b.stmt.len; q2++) {
                    char *t = xsprintf("%s %s", one, b.stmt.data[q2]);
                    free(one);
                    one = t;
                }
                char *t = xsprintf("%s)", one);
                put(&L, lopen, t);
                mark(&L, lopen, e->functor, false, NULL);
                free(one);
                free(t);
            } else {
                // Multi-line: the head on its line, a statement on each recorded line (the rest on the last).
                put(&L, lopen, head);
                int ln = 0;
                for (size_t q2 = 0; q2 < b.stmt.len; q2++) {
                    int at = q2 < (size_t)nstl ? stl[q2] : stl[nstl - 1];
                    bool lastst = q2 + 1 == b.stmt.len;
                    char *t = xsprintf("\t\t%s%s", b.stmt.data[q2], lastst ? ")" : "");
                    put(&L, at, t);
                    free(t);
                    ln = at;
                }
                mark(&L, ln, e->functor, false, NULL);
            }
            if (b.why) open++;
            free(head);
        }
        // The tick: the macro's body, then its own statements (between SCRIPT_SEQUENCE_TICK and
        // SCRIPT_SEQUENCE_INSTANCE), each on a later line record of the tick when there is one.
        Body tb;
        functor_body(s->tick, &tb, true, mem);
        put(&L, lt, xsprintf("SCRIPT_SEQUENCE_TICK(%s, %s)", s->name, s->owner));
        mark(&L, lt, s->tick, false, tb.why ? xsprintf("tick %s", tb.why) : NULL);
        if (tb.why) { printf(", tick open (%s)", tb.why); open++; }
        else {
            const EvFn *ft = ev_at(s->tick);
            int at = lt;
            for (size_t q2 = 0; q2 < tb.stmt.len; q2++) {
                int r = (int)q2 + 1;
                if (ft && !appended && r < ft->nrec && ft->rec[r].line > at && ft->rec[r].line < inst) at = ft->rec[r].line;
                put(&L, at, xsprintf("\t%s", tb.stmt.data[q2]));
            }
        }
        put(&L, (int)inst, xsprintf("SCRIPT_SEQUENCE_INSTANCE(%s)", s->name));
        generated++;
        if (s->init_why) { printf(", Init open (%s)", s->init_why); open++; }
        printf("\n");
        free(seqdef);
    }
    put(&L, 1, xsprintf("// %s.cpp", base));
    put(&L, 2, xsprintf("#include \"%s\"", owner_header ? owner_header : "Scripting.h"));
    int top = first_line(seqs.data[0].ctor) > 4 ? first_line(seqs.data[0].ctor) - 2 : 3;
    if (g_shv_category) put(&L, free_line(&L, 3, top), "#include \"SHV_SequenceCategories.h\"");
    if (g_indices.len) {
        put(&L, free_line(&L, 3, top), "#include \"AutoGenCharSeq.h\"");
        for (size_t k = 0; k < g_indices.cap; k++)
            if (g_indices.keys[k]) printf("index: %s\n", g_indices.keys[k]);
    }
    for (size_t k = 0; k < g_needs.cap; k++)
        if (g_needs.keys[k]) printf("needs: %s\n", g_needs.keys[k]);

    char *outdir = project_path(&p, "build\\seqgen");
    make_dirs(outdir);
    char *outfile = xsprintf("%s\\%s.cpp", outdir, base);
    FILE *f = fopen(outfile, "wb");
    if (!f) die("cannot write %s", outfile);
    for (size_t k = 0; k < L.n; k++) {
        const char *t = L.text[k] ? L.text[k] : "", *m = L.marks[k] ? L.marks[k] : "";
        fprintf(f, "%s%s\r\n", t, *t ? m : m + (*m == ' '));
    }
    fclose(f);
    printf("%s: %d sequence(s) written, %d left as markers; %d function(s) open; wrote %s\n", obj, generated,
           (int)seqs.len - generated, open, outfile);
    if (write) {
        char *rel = xsprintf("src\\SrcSilentHill\\GScript_SilentHill\\%s.cpp", base);
        char *dst = project_path(&p, rel);
        if (file_exists(dst)) die("%s exists; not overwritten", dst);
        if (!publish_file(outfile, dst)) die("cannot write %s", dst);
        printf("wrote %s\n", dst);
    }
    return 0;
}
