/* C++98 (VC8) class declarations for reconstruction: the type printer's facts, plus parameter
 * names from the implementing procedures, dependencies, template-instance layouts and a home file. */
#include "pdb.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { MP_VANILLA = 0, MP_VIRTUAL = 1, MP_STATIC = 2, MP_FRIEND = 3, MP_INTRO = 4, MP_PURE = 5, MP_PUREINTRO = 6 };

static void *xrealloc(void *v, size_t n)
{
    void *r = realloc(v, n ? n : 1);
    if (!r) {
        fputs("pdb: out of memory\n", stderr);
        exit(2);
    }
    return r;
}

static char *xstrdup(const char *s)
{
    size_t n = strlen(s) + 1;
    char *d = (char *)xrealloc(NULL, n);
    memcpy(d, s, n);
    return d;
}

static uint32_t str_hash(const char *s)
{
    uint32_t h = 2166136261u;
    for (; *s; s++) h = (h ^ (uint8_t)*s) * 16777619u;
    return h;
}

/* ---- fields of one field list, flattened (LF_INDEX followed, LF_METHOD expanded) ---- */

typedef struct hfield {
    uint16_t kind;   /* LF_BCLASS, LF_VBCLASS, LF_IVBCLASS, LF_VFUNCTAB, LF_MEMBER, LF_STMEMBER, LF_ONEMETHOD,
                        LF_NESTTYPE, LF_ENUMERATE, LF_FRIENDCLS, LF_FRIENDFCN; other kinds end the list */
    uint16_t attr;
    uint32_t type;
    uint64_t off;    /* member or base offset, enumerator value, vbptr offset */
    uint64_t aux;    /* vbtable index */
    uint32_t vboff;
    int has_vbo, sg;
    uint32_t overloads; /* a method of an overload group: how many of the group introduce a vtable slot */
    int by_slot;        /* its group was ordered by slot, against the method list's order */
    char *name;
} hfield;

typedef struct hfields {
    hfield *v;
    uint32_t n, cap;
    uint16_t stop_kind; /* an unhandled kind, 0 when none */
} hfields;

static hfield *hf_push(hfields *f, uint16_t kind)
{
    if (f->n == f->cap) {
        f->cap = f->cap ? f->cap * 2 : 32;
        f->v = (hfield *)xrealloc(f->v, f->cap * sizeof *f->v);
    }
    hfield *x = &f->v[f->n++];
    memset(x, 0, sizeof *x);
    x->kind = kind;
    return x;
}

static void hf_free(hfields *f)
{
    for (uint32_t i = 0; i < f->n; i++) free(f->v[i].name);
    free(f->v);
    memset(f, 0, sizeof *f);
}

/* Puts the overloads of one LF_METHOD record, f->v[first..], in declaration order.
 * The record's method list is in reverse declaration order: TFileName::Set is listed (const TFileName&),
 * (const TString&), (const char*), and their bodies are at lines 444, 417 and 271 of the unit. VC8 also lays an
 * overload group out in the vtable in reverse declaration order (AGENTS.md, "Overloaded virtuals"), so the slots of
 * a group ascend in list order (TArchive::operator<<). Reversing the list therefore gives the order to declare the
 * overloads in: it compiles to the recorded slots. Should a list ever disagree with its slots, the slots win: the
 * overloads that introduce a slot are put in descending slot order, and marked. */
static void order_overloads(hfields *f, uint32_t first)
{
    uint32_t n = f->n - first;
    if (n < 2) return;
    hfield *v = f->v + first;
    for (uint32_t a = 0, b = n - 1; a < b; a++, b--) {
        hfield t = v[a];
        v[a] = v[b];
        v[b] = t;
    }
    uint32_t slots = 0;
    int sorted = 1;
    for (uint32_t i = 0, prev = 0; i < n; i++) {
        if (!v[i].has_vbo) continue;
        if (slots++ && v[i].vboff > prev) sorted = 0;
        prev = v[i].vboff;
    }
    for (uint32_t i = 0; i < n; i++) v[i].overloads = slots;
    if (sorted) return;
    for (uint32_t i = 0; i < n; i++) /* a selection sort over the slot-introducing entries, in their own positions */
        for (uint32_t j = i + 1; j < n; j++)
            if (v[i].has_vbo && v[j].has_vbo && v[j].vboff > v[i].vboff) {
                hfield t = v[i];
                v[i] = v[j];
                v[j] = t;
            }
    for (uint32_t i = 0; i < n; i++) v[i].by_slot = 1;
}

static int st_field(uint16_t k)
{
    return k == LF_MEMBER_ST || k == LF_STMEMBER_ST || k == LF_METHOD_ST || k == LF_NESTTYPE_ST ||
           k == LF_ONEMETHOD_ST || k == LF_NESTTYPEEX_ST || k == LF_ENUMERATE_ST || k == LF_FRIENDFCN_ST;
}

static void collect(pdb_file *p, uint32_t fl, hfields *f, int depth)
{
    pdb_type t;
    if (depth > 64 || !pdb_type_get(p, fl, &t) || t.kind != LF_FIELDLIST) return;
    pdb_cur c = {t.data, t.data + t.len, 0};
    sb tmp = {0};
    while (c.p < c.end && !c.bad && !f->stop_kind) {
        while (c.p < c.end && *c.p >= 0xF0) c.p++;
        if (c.p + 2 > c.end) break;
        uint16_t k = cur_u16(&c);
        int st = st_field(k);
        hfield *x;
        switch (k) {
        case LF_BCLASS:
            x = hf_push(f, k);
            x->attr = cur_u16(&c);
            x->type = cur_u32(&c);
            x->off = cur_numeric(&c, NULL);
            break;
        case LF_VBCLASS: case LF_IVBCLASS:
            x = hf_push(f, k);
            x->attr = cur_u16(&c);
            x->type = cur_u32(&c);
            cur_u32(&c);
            x->off = cur_numeric(&c, NULL);
            x->aux = cur_numeric(&c, NULL);
            break;
        case LF_INDEX:
            cur_u16(&c);
            collect(p, cur_u32(&c), f, depth + 1);
            break;
        case LF_VFUNCTAB:
            x = hf_push(f, k);
            cur_u16(&c);
            x->type = cur_u32(&c);
            break;
        case LF_VFUNCOFF:
            x = hf_push(f, LF_VFUNCTAB);
            cur_u16(&c);
            x->type = cur_u32(&c);
            x->off = cur_u32(&c);
            break;
        case LF_MEMBER: case LF_MEMBER_ST:
            x = hf_push(f, LF_MEMBER);
            x->attr = cur_u16(&c);
            x->type = cur_u32(&c);
            x->off = cur_numeric(&c, NULL);
            x->name = xstrdup(cur_name(&c, st, &tmp));
            break;
        case LF_STMEMBER: case LF_STMEMBER_ST:
            x = hf_push(f, LF_STMEMBER);
            x->attr = cur_u16(&c);
            x->type = cur_u32(&c);
            x->name = xstrdup(cur_name(&c, st, &tmp));
            break;
        case LF_ONEMETHOD: case LF_ONEMETHOD_ST: {
            x = hf_push(f, LF_ONEMETHOD);
            x->attr = cur_u16(&c);
            x->type = cur_u32(&c);
            unsigned mp = (x->attr >> 2) & 7;
            if (mp == MP_INTRO || mp == MP_PUREINTRO) {
                x->vboff = cur_u32(&c);
                x->has_vbo = 1;
            }
            x->name = xstrdup(cur_name(&c, st, &tmp));
            break;
        }
        case LF_METHOD: case LF_METHOD_ST: {
            uint16_t count = cur_u16(&c);
            uint32_t ml = cur_u32(&c);
            char *name = xstrdup(cur_name(&c, st, &tmp));
            pdb_type lt;
            uint32_t first = f->n;
            if (pdb_type_get(p, ml, &lt) && lt.kind == LF_METHODLIST) {
                pdb_cur mc = {lt.data, lt.data + lt.len, 0};
                for (unsigned i = 0; i < count && mc.p < mc.end && !mc.bad; i++) {
                    x = hf_push(f, LF_ONEMETHOD);
                    x->attr = cur_u16(&mc);
                    cur_u16(&mc);
                    x->type = cur_u32(&mc);
                    unsigned mp = (x->attr >> 2) & 7;
                    if (mp == MP_INTRO || mp == MP_PUREINTRO) {
                        x->vboff = cur_u32(&mc);
                        x->has_vbo = 1;
                    }
                    x->name = xstrdup(name);
                }
            }
            free(name);
            order_overloads(f, first);
            break;
        }
        case LF_NESTTYPE: case LF_NESTTYPE_ST: case LF_NESTTYPEEX: case LF_NESTTYPEEX_ST:
            x = hf_push(f, LF_NESTTYPE);
            x->attr = cur_u16(&c);
            if (k == LF_NESTTYPE || k == LF_NESTTYPE_ST) x->attr = 0; /* a pad field, not an access */
            x->type = cur_u32(&c);
            x->name = xstrdup(cur_name(&c, st, &tmp));
            break;
        case LF_FRIENDCLS:
            x = hf_push(f, k);
            cur_u16(&c);
            x->type = cur_u32(&c);
            break;
        case LF_FRIENDFCN: case LF_FRIENDFCN_ST:
            x = hf_push(f, LF_FRIENDFCN);
            cur_u16(&c);
            x->type = cur_u32(&c);
            x->name = xstrdup(cur_name(&c, st, &tmp));
            break;
        case LF_ENUMERATE: case LF_ENUMERATE_ST:
            x = hf_push(f, LF_ENUMERATE);
            x->attr = cur_u16(&c);
            x->off = cur_numeric(&c, &x->sg);
            x->name = xstrdup(cur_name(&c, st, &tmp));
            break;
        default: f->stop_kind = k; break;
        }
    }
    sb_free(&tmp);
}

/* ---- the context ---- */

typedef struct pref {
    const char *name;
    uint32_t module, off;
    int32_t next;
} pref;

typedef struct dep {
    char *name;
    uint16_t kind; /* LF_CLASS, LF_STRUCTURE, LF_UNION, LF_ENUM, LF_INTERFACE */
    int byval;
} dep;

typedef struct fcount {
    char *file;
    uint32_t lines, methods;
} fcount;

struct pdb_header_ctx {
    pdb_file *p;
    pref *refs;
    uint32_t nrefs;
    int32_t *slots;
    uint32_t cap;
    /* per printed class */
    const char *root;
    dep *deps;
    uint32_t ndeps, depcap;
    fcount *files;
    uint32_t nfiles, filecap;
    uint32_t methods_found, methods_total;
    int overload_groups;      /* overload groups with two or more slot-introducing virtuals */
    int in_namespace;         /* the class is printed inside its namespace: its head takes the short name */
    uint32_t aligned[16];     /* the 16-byte vector types its members hold, by type index */
    uint32_t naligned;
    /* 16-byte vector types, per type index (built on first use) */
    uint8_t *v16;             /* V16_* per type */
    uint32_t *v16_which;      /* the vector type a V16_HOLDS type holds */
    uint8_t *off16;           /* 1: some class holds this type by value at an offset that is not a multiple of 16 */
};

enum { V16_UNKNOWN = 0, V16_NO, V16_SELF, V16_HOLDS };

pdb_header_ctx *pdb_header_begin(pdb_file *p)
{
    pdb_header_ctx *h = (pdb_header_ctx *)calloc(1, sizeof *h);
    if (!h) return NULL;
    h->p = p;
    uint32_t pos = 0, rcap = 0;
    pdb_procref r;
    sb tmp = {0};
    while (pdb_procref_next(p, &pos, &r, &tmp)) {
        if (!r.imod || tmp.p) continue; /* _ST names are not kept */
        if (h->nrefs == rcap) {
            rcap = rcap ? rcap * 2 : 4096;
            h->refs = (pref *)xrealloc(h->refs, rcap * sizeof *h->refs);
        }
        pref *e = &h->refs[h->nrefs++];
        e->name = r.name;
        e->module = r.imod - 1u;
        e->off = r.ibsym;
        e->next = -1;
    }
    sb_free(&tmp);
    h->cap = 1024;
    while (h->cap < h->nrefs * 2) h->cap *= 2;
    h->slots = (int32_t *)xrealloc(NULL, h->cap * sizeof *h->slots);
    for (uint32_t i = 0; i < h->cap; i++) h->slots[i] = -1;
    for (uint32_t i = 0; i < h->nrefs; i++) {
        uint32_t j = str_hash(h->refs[i].name) & (h->cap - 1);
        while (h->slots[j] >= 0 && strcmp(h->refs[h->slots[j]].name, h->refs[i].name) != 0) j = (j + 1) & (h->cap - 1);
        h->refs[i].next = h->slots[j];
        h->slots[j] = (int32_t)i;
    }
    return h;
}

void pdb_header_end(pdb_header_ctx *h)
{
    if (!h) return;
    free(h->refs);
    free(h->slots);
    free(h->deps);
    free(h->files);
    free(h->v16);
    free(h->v16_which);
    free(h->off16);
    free(h);
}

static int32_t refs_find(const pdb_header_ctx *h, const char *qname)
{
    uint32_t j = str_hash(qname) & (h->cap - 1);
    while (h->slots[j] >= 0) {
        if (strcmp(h->refs[h->slots[j]].name, qname) == 0) return h->slots[j];
        j = (j + 1) & (h->cap - 1);
    }
    return -1;
}

static void reset_class(pdb_header_ctx *h, const char *root)
{
    for (uint32_t i = 0; i < h->ndeps; i++) free(h->deps[i].name);
    for (uint32_t i = 0; i < h->nfiles; i++) free(h->files[i].file);
    h->ndeps = h->nfiles = 0;
    h->methods_found = h->methods_total = 0;
    h->overload_groups = 0;
    h->in_namespace = 0;
    h->naligned = 0;
    h->root = root;
}

/* ---- dependencies ---- */

static int nested_in(const char *name, const char *outer)
{
    size_t n = strlen(outer);
    return strncmp(name, outer, n) == 0 && name[n] == ':' && name[n + 1] == ':';
}

static void note_template_args(pdb_header_ctx *h, const char *name);

static void add_dep(pdb_header_ctx *h, const char *name, uint16_t kind, int byval)
{
    if (strcmp(name, h->root) == 0 || nested_in(name, h->root)) return;
    for (uint32_t i = 0; i < h->ndeps; i++)
        if (strcmp(h->deps[i].name, name) == 0) {
            h->deps[i].byval |= byval;
            return;
        }
    if (h->ndeps == h->depcap) {
        h->depcap = h->depcap ? h->depcap * 2 : 32;
        h->deps = (dep *)xrealloc(h->deps, h->depcap * sizeof *h->deps);
    }
    dep *d = &h->deps[h->ndeps++];
    d->name = xstrdup(name);
    d->kind = kind;
    d->byval = byval;
    note_template_args(h, name);
}

/* The classes and enums that a template instance's arguments name: "TArray<TManager_Base *>" cannot be written
 * before TManager_Base is declared. The PDB keeps an instance's arguments only as text, so every qualified name in
 * it (with its own <...>) that the PDB knows as a type becomes a pointer-level dependency. */
static void note_template_args(pdb_header_ctx *h, const char *name)
{
    const char *lt = strchr(name, '<');
    if (!lt) return;
    char *text = xstrdup(lt + 1); /* add_dep below may move h->deps, and with it `name` */
    sb cand = {0};
    for (const char *s = text; *s;) {
        if (*s == '`') { /* `anonymous namespace'::X cannot be named */
            for (s++; *s && *s != '\''; s++) {}
            while (*s && (isalnum((unsigned char)*s) || *s == '_' || *s == ':' || *s == '\'')) s++;
            continue;
        }
        if (!(isalpha((unsigned char)*s) || *s == '_')) {
            s++;
            continue;
        }
        const char *e = s;
        for (;;) {
            if (isalnum((unsigned char)*e) || *e == '_')
                e++;
            else if (e[0] == ':' && e[1] == ':')
                e += 2;
            else if (*e == '<') {
                int depth = 0;
                do {
                    depth += (*e == '<') - (*e == '>');
                    e++;
                } while (*e && depth);
            } else
                break;
        }
        sb_clear(&cand);
        sb_putn(&cand, s, (size_t)(e - s));
        uint32_t ti = pdb_udt_declared(h->p, sb_str(&cand));
        pdb_udt u;
        if (ti && pdb_udt_read(h->p, ti, &u)) {
            uint16_t kind = u.kind;
            pdb_udt_free(&u);
            add_dep(h, sb_str(&cand), kind, 0);
        }
        s = e;
    }
    sb_free(&cand);
    free(text);
}

static void note_type(pdb_header_ctx *h, uint32_t ti, int byval, int depth)
{
    pdb_file *p = h->p;
    if (ti < 0x1000 || depth > 32) return;
    pdb_type t;
    if (!pdb_type_get(p, ti, &t)) return;
    switch (t.kind) {
    case LF_MODIFIER: note_type(h, pdb_u32(t.data), byval, depth + 1); break;
    case LF_POINTER: {
        note_type(h, pdb_u32(t.data), 0, depth + 1);
        uint32_t mode = (pdb_u32(t.data + 4) >> 5) & 7;
        if ((mode == 2 || mode == 3) && t.len >= 12) note_type(h, pdb_u32(t.data + 8), 0, depth + 1);
        break;
    }
    case LF_ARRAY: case LF_ARRAY_ST: note_type(h, pdb_u32(t.data), byval, depth + 1); break;
    case LF_BITFIELD: note_type(h, pdb_u32(t.data), byval, depth + 1); break;
    case LF_PROCEDURE:
        note_type(h, pdb_u32(t.data), 0, depth + 1);
        note_type(h, pdb_u32(t.data + 8), 0, depth + 1);
        break;
    case LF_MFUNCTION:
        note_type(h, pdb_u32(t.data), 0, depth + 1);
        note_type(h, pdb_u32(t.data + 16), 0, depth + 1);
        break;
    case LF_ARGLIST: {
        uint32_t n = pdb_u32(t.data);
        for (uint32_t i = 0; i < n && 4 + 4 * (i + 1) <= t.len; i++) note_type(h, pdb_u32(t.data + 4 + 4 * i), 0, depth + 1);
        break;
    }
    default: {
        pdb_udt u;
        if (pdb_udt_read(p, ti, &u)) {
            add_dep(h, u.name, u.kind, byval);
            pdb_udt_free(&u);
        }
        break;
    }
    }
}

/* The scope prefix of a qualified name ("physics" for "physics::TPhantom"), "" when none. */
static void scope_of(const char *name, sb *out)
{
    const char *u = pdb_unqualified(name);
    sb_clear(out);
    if (u > name + 2) sb_putn(out, name, (size_t)(u - name - 2));
}

static int is_template(const char *name) { return strchr(name, '<') != NULL; }

/* The template parameter list an instance name implies: "TMap<int,TFoo *>" gives "class T0, class T1",
 * "delay_t<float,256>" gives "class T0, int N1", "TArray<int>" gives "class T". `inst` is the unqualified instance
 * name. A numeric argument is a non-type parameter; its type is not recorded, so it is written int and *guessed is
 * set. Returns 0 when the list cannot be written: an address argument ("&f"), or no arguments. */
static int template_params(const char *inst, sb *out, int *guessed)
{
    const char *lt = strchr(inst, '<');
    size_t len = strlen(inst);
    if (!lt || len < 3 || inst[len - 1] != '>') return 0;
    const char *end = inst + len - 1;
    /* the arguments: split at commas outside nested <> and () */
    uint32_t count = 1;
    int depth = 0;
    for (const char *s = lt + 1; s < end; s++) {
        if (*s == '<' || *s == '(') depth++;
        else if (*s == '>' || *s == ')') depth--;
        else if (*s == ',' && depth == 0) count++;
    }
    if (depth != 0) return 0;
    uint32_t i = 0;
    for (const char *a = lt + 1; a <= end; i++) {
        const char *e = a;
        for (depth = 0; e < end && !(*e == ',' && depth == 0); e++) {
            if (*e == '<' || *e == '(') depth++;
            else if (*e == '>' || *e == ')') depth--;
        }
        while (a < e && *a == ' ') a++;
        if (a == e || *a == '&') return 0;
        int value = isdigit((unsigned char)*a) || (*a == '-' && isdigit((unsigned char)a[1]));
        if (i) sb_puts(out, ", ");
        if (value) {
            sb_printf(out, "int N%u", i);
            *guessed = 1;
        } else if (count == 1)
            sb_puts(out, "class T");
        else
            sb_printf(out, "class T%u", i);
        a = e + 1;
    }
    return 1;
}

/* "namespace a { namespace b { " for the scope "a::b"; returns how many were opened. */
static int open_namespaces(const char *scope, sb *out)
{
    int opened = 0;
    for (const char *s = scope; *s;) {
        const char *e = strstr(s, "::");
        size_t n = e ? (size_t)(e - s) : strlen(s);
        sb_printf(out, "namespace %.*s { ", (int)n, s);
        opened++;
        s += n;
        if (e) s += 2;
    }
    return opened;
}

/* A scope a declaration can be written in: empty, or namespaces only. A class scope cannot be reopened, and an
 * anonymous namespace or a template instance cannot be named. */
static int scope_is_namespace(pdb_file *p, const char *scope)
{
    if (!*scope) return 1;
    if (strchr(scope, '<') || strchr(scope, '`')) return 0;
    /* every prefix: "a::B::c" is not a namespace when "a::B" is a class */
    sb pre = {0};
    int ok = 1;
    for (const char *s = scope; ok && *s;) {
        const char *e = strstr(s, "::");
        size_t n = e ? (size_t)(e - s) : strlen(s);
        if (pre.n) sb_puts(&pre, "::");
        sb_putn(&pre, s, n);
        if (pdb_udt_declared(p, sb_str(&pre))) ok = 0;
        s += n;
        if (e) s += 2;
    }
    sb_free(&pre);
    return ok;
}

/* ---- 16-byte vector types ----
 * CodeView records no alignment. TVector is four floats in the PDB, yet the PC build aligns it to 16 bytes
 * (__declspec(align(16))), and that moves the members that follow one. A type is taken for such a vector or matrix
 * type when all its scalars are float (or it is __vector4 / __m128), its size is a multiple of 16, and no class in
 * the PDB holds it by value at an offset that is not a multiple of 16. */

/* The class, struct or union a by-value type comes down to (through cv-qualifiers and arrays), or 0. */
static uint32_t value_udt(pdb_file *p, uint32_t ti)
{
    for (int d = 0; d < 16 && ti >= 0x1000; d++) {
        pdb_type t;
        if (!pdb_type_get(p, ti, &t)) return 0;
        if (t.kind == LF_MODIFIER || t.kind == LF_ARRAY || t.kind == LF_ARRAY_ST) {
            ti = pdb_u32(t.data);
            continue;
        }
        pdb_udt u;
        if (!pdb_udt_read(p, ti, &u)) return 0;
        int is_enum = u.kind == LF_ENUM;
        pdb_udt_free(&u);
        return is_enum ? 0 : pdb_resolve_fwd(p, ti);
    }
    return 0;
}

static int all_float(pdb_file *p, uint32_t ti, int depth, uint32_t *leaves)
{
    if (depth > 12) return 0;
    if (ti < 0x1000) {
        if (ti != 0x40) return 0; /* T_REAL32 */
        (*leaves)++;
        return 1;
    }
    pdb_type t;
    if (!pdb_type_get(p, ti, &t)) return 0;
    if (t.kind == LF_MODIFIER || t.kind == LF_ARRAY || t.kind == LF_ARRAY_ST)
        return all_float(p, pdb_u32(t.data), depth + 1, leaves);
    uint32_t def = value_udt(p, ti);
    pdb_udt u;
    if (!def || !pdb_udt_read(p, def, &u)) return 0;
    int ok = !(u.prop & PROP_FWDREF);
    if (ok && (strcmp(u.name, "__vector4") == 0 || strcmp(u.name, "__m128") == 0)) {
        (*leaves)++;
        pdb_udt_free(&u);
        return 1;
    }
    hfields f = {0};
    if (ok) collect(p, u.field, &f, 0);
    for (uint32_t i = 0; ok && i < f.n; i++) {
        const hfield *x = &f.v[i];
        if (x->kind == LF_MEMBER || x->kind == LF_BCLASS) ok = all_float(p, x->type, depth + 1, leaves);
        else if (x->kind == LF_VFUNCTAB || x->kind == LF_VBCLASS || x->kind == LF_IVBCLASS) ok = 0;
    }
    hf_free(&f);
    pdb_udt_free(&u);
    return ok;
}

/* Marks every class that some other class holds by value at an offset that is not a multiple of 16. */
static void build_off16(pdb_header_ctx *h)
{
    pdb_file *p = h->p;
    h->off16 = (uint8_t *)calloc(p->ti_end - p->ti_begin + 1, 1);
    if (!h->off16) return;
    for (uint32_t ti = p->ti_begin; ti < p->ti_end; ti++) {
        pdb_udt u;
        if (!pdb_udt_read(p, ti, &u)) continue;
        if (!(u.prop & (PROP_FWDREF | PROP_PACKED)) && u.kind != LF_ENUM) {
            hfields f = {0};
            collect(p, u.field, &f, 0);
            for (uint32_t i = 0; i < f.n; i++) {
                if (f.v[i].kind != LF_MEMBER || !(f.v[i].off & 15)) continue;
                uint32_t d = value_udt(p, f.v[i].type);
                if (d >= p->ti_begin && d < p->ti_end) h->off16[d - p->ti_begin] = 1;
            }
            hf_free(&f);
        }
        pdb_udt_free(&u);
    }
}

/* V16_SELF: the type at ti is a 16-byte vector type; V16_HOLDS: it holds one by value (*which); else V16_NO. */
static int vec16(pdb_header_ctx *h, uint32_t ti, int depth, uint32_t *which)
{
    pdb_file *p = h->p;
    uint32_t def = value_udt(p, ti);
    if (!def || def < p->ti_begin || def >= p->ti_end || depth > 12) return V16_NO;
    uint32_t n = p->ti_end - p->ti_begin, k = def - p->ti_begin;
    if (!h->v16) {
        h->v16 = (uint8_t *)calloc(n + 1, 1);
        h->v16_which = (uint32_t *)calloc(n + 1, sizeof *h->v16_which);
        if (!h->v16 || !h->v16_which) return V16_NO;
    }
    if (h->v16[k] != V16_UNKNOWN) {
        *which = h->v16_which[k];
        return h->v16[k];
    }
    h->v16[k] = V16_NO;
    pdb_udt u;
    if (!pdb_udt_read(p, def, &u)) return V16_NO;
    uint32_t leaves = 0;
    if (!(u.prop & PROP_FWDREF) && u.size >= 16 && (u.size & 15) == 0 && all_float(p, def, 0, &leaves) && leaves) {
        if (!h->off16) build_off16(h);
        if (h->off16 && !h->off16[k]) {
            h->v16[k] = V16_SELF;
            h->v16_which[k] = def;
        }
    }
    if (h->v16[k] == V16_NO && !(u.prop & PROP_FWDREF)) {
        hfields f = {0};
        collect(p, u.field, &f, 0);
        for (uint32_t i = 0; i < f.n && h->v16[k] == V16_NO; i++) {
            uint32_t w = 0;
            if ((f.v[i].kind == LF_MEMBER || f.v[i].kind == LF_BCLASS) && vec16(h, f.v[i].type, depth + 1, &w) != V16_NO) {
                h->v16[k] = V16_HOLDS;
                h->v16_which[k] = w;
            }
        }
        hf_free(&f);
    }
    pdb_udt_free(&u);
    *which = h->v16_which[k];
    return h->v16[k];
}

/* " // check alignment" for a member whose type is, or holds, a 16-byte vector type. */
static void note_alignment(pdb_header_ctx *h, uint32_t member_type, sb *out)
{
    uint32_t which = 0;
    int v = vec16(h, member_type, 0, &which);
    if (v == V16_NO) return;
    pdb_udt w;
    if (!pdb_udt_read(h->p, which, &w)) return;
    if (v == V16_SELF)
        sb_puts(out, " // check alignment");
    else
        sb_printf(out, " // check alignment (holds %s)", w.name);
    pdb_udt_free(&w);
    for (uint32_t i = 0; i < h->naligned; i++)
        if (h->aligned[i] == which) return;
    if (h->naligned < sizeof h->aligned / sizeof h->aligned[0]) h->aligned[h->naligned++] = which;
}

/* ---- home file ---- */

static int ext_is(const char *path, const char *const *exts)
{
    const char *slash = strrchr(path, '\\');
    const char *dot = strrchr(slash ? slash : path, '.');
    if (!dot) return 0;
    for (; *exts; exts++)
        if (_stricmp(dot, *exts) == 0) return 1;
    return 0;
}

static const char *const kHeaderExts[] = {".h", ".hpp", ".hxx", ".inl", NULL};
static const char *const kSourceExts[] = {".cpp", ".c", ".cxx", NULL};

static void count_proc(pdb_header_ctx *h, const pdb_proc *pr)
{
    for (uint32_t f = 0; f < pr->nfiles; f++) {
        uint32_t n = 0;
        for (uint32_t i = 0; i < pr->nlines; i++) n += pr->lines[i].file == f;
        uint32_t k = 0;
        while (k < h->nfiles && _stricmp(h->files[k].file, pr->files[f]) != 0) k++;
        if (k == h->nfiles) {
            if (h->nfiles == h->filecap) {
                h->filecap = h->filecap ? h->filecap * 2 : 16;
                h->files = (fcount *)xrealloc(h->files, h->filecap * sizeof *h->files);
            }
            h->files[k].file = xstrdup(pr->files[f]);
            h->files[k].lines = h->files[k].methods = 0;
            h->nfiles++;
        }
        h->files[k].lines += n;
        if (f == 0) h->files[k].methods++;
    }
}

static void print_home(pdb_header_ctx *h, sb *out)
{
    const fcount *best = NULL;
    for (uint32_t i = 0; i < h->nfiles; i++)
        if (ext_is(h->files[i].file, kHeaderExts) && (!best || h->files[i].lines > best->lines)) best = &h->files[i];
    if (best) {
        sb_printf(out, "// home: %s (%u line entries in %u of its procs)\n", best->file, best->lines, best->methods);
        return;
    }
    for (uint32_t i = 0; i < h->nfiles; i++)
        if (ext_is(h->files[i].file, kSourceExts) && (!best || h->files[i].methods > best->methods)) best = &h->files[i];
    if (best) {
        const char *dot = strrchr(best->file, '.');
        sb_printf(out, "// home: %.*s.h (guess; %u of its methods are in %s)\n", (int)(dot - best->file), best->file,
                  best->methods, best->file);
        return;
    }
    sb_puts(out, "// home: unknown (no method has a body in the PDB)\n");
}

/* ---- printing ---- */

static const char *keyword(uint16_t kind)
{
    switch (kind) {
    case LF_ENUM: return "enum";
    case LF_UNION: return "union";
    case LF_STRUCTURE: return "struct";
    case LF_INTERFACE: return "__interface";
    default: return "class";
    }
}

static const char *access_name(uint16_t a)
{
    switch (a & 3) {
    case 1: return "private";
    case 2: return "protected";
    case 3: return "public";
    default: return NULL;
    }
}

static void indent(sb *out, int level)
{
    for (int i = 0; i < level; i++) sb_puts(out, "    ");
}

static int is_anonymous(const char *name) { return strstr(name, "<unnamed-") != NULL || strstr(name, "__unnamed") != NULL; }

static int ctor_name(const char *cls_short, const char *m)
{
    const char *n = m[0] == '~' ? m + 1 : m;
    size_t len = strlen(n);
    if (strncmp(cls_short, n, len) == 0 && (cls_short[len] == 0 || cls_short[len] == '<')) return 1;
    const char *lt = strchr(cls_short, '<');
    size_t cn = lt ? (size_t)(lt - cls_short) : strlen(cls_short);
    return strncmp(cls_short, n, cn) == 0 && (n[cn] == 0 || n[cn] == '<');
}

static int conversion_op(const char *m)
{
    return strncmp(m, "operator ", 9) == 0 && strncmp(m + 9, "new", 3) != 0 && strncmp(m + 9, "delete", 6) != 0;
}

/* A method name a declaration cannot carry: compiler names, member-template instances. */
static int unspellable_method(const char *m)
{
    if (strchr(m, '`') || strncmp(m, "__vecDelDtor", 12) == 0) return 1;
    if (strncmp(m, "operator", 8) == 0) return 0;
    return strchr(m, '<') != NULL;
}

/* The implementing procedure of a method: same qualified name and type (or same argument list). */
static int find_impl(pdb_header_ctx *h, const char *qname, uint32_t mti, pdb_proc *out)
{
    int32_t i = refs_find(h, qname);
    if (i < 0) return 0;
    pdb_type mt;
    uint32_t want_al = 0, want_rv = 0;
    if (pdb_type_get(h->p, mti, &mt) && mt.kind == LF_MFUNCTION && mt.len >= 24) {
        want_rv = pdb_u32(mt.data);
        want_al = pdb_u32(mt.data + 16);
    }
    int found = 0;
    pdb_proc loose;
    memset(&loose, 0, sizeof loose);
    for (; i >= 0; i = h->refs[i].next) {
        pdb_proc pr;
        if (!pdb_proc_read(h->p, h->refs[i].module, h->refs[i].off, &pr)) continue;
        if (pr.type == mti) {
            if (found == 2) pdb_proc_free(&loose);
            *out = pr;
            return 1;
        }
        pdb_type pt;
        if (!found && pdb_type_get(h->p, pr.type, &pt) && pt.kind == LF_MFUNCTION && pt.len >= 24 &&
            pdb_u32(pt.data) == want_rv && pdb_u32(pt.data + 16) == want_al) {
            loose = pr;
            found = 2;
            continue;
        }
        pdb_proc_free(&pr);
    }
    if (found == 2) {
        *out = loose;
        return 1;
    }
    return 0;
}

static void print_method(pdb_header_ctx *h, const char *cls_name, const char *cls_short, const hfield *f, int level,
                         uint16_t *cur_access, sb *out)
{
    pdb_file *p = h->p;
    unsigned mprop = (f->attr >> 2) & 7;
    int is_ctor = ctor_name(cls_short, f->name);
    int commented = (f->attr & 0x100) || (!is_ctor && unspellable_method(f->name));
    /* a template instance's constructor is written with the template's name */
    sb spelled = {0};
    const char *lt = is_ctor ? strchr(f->name, '<') : NULL;
    if (lt)
        sb_putn(&spelled, f->name, (size_t)(lt - f->name));
    else
        sb_puts(&spelled, f->name);
    pdb_type t;
    uint32_t rv = 0, th = 0, al = 0, thisadj = 0;
    int is_mf = pdb_type_get(p, f->type, &t) && t.kind == LF_MFUNCTION && t.len >= 24;
    if (is_mf) {
        rv = pdb_u32(t.data);
        th = pdb_u32(t.data + 8);
        al = pdb_u32(t.data + 16);
        if (t.len >= 28) thisadj = pdb_u32(t.data + 20);
    }
    pdb_proc impl;
    memset(&impl, 0, sizeof impl);
    int has_impl = 0;
    if (!commented) {
        h->methods_total++;
        sb q = {0};
        sb_printf(&q, "%s::%s", cls_name, f->name);
        has_impl = find_impl(h, sb_str(&q), f->type, &impl);
        sb_free(&q);
        if (has_impl) {
            h->methods_found++;
            count_proc(h, &impl);
        }
    }
    sb line = {0};
    if (mprop == MP_VIRTUAL || mprop == MP_INTRO || mprop == MP_PURE || mprop == MP_PUREINTRO) sb_puts(&line, "virtual ");
    if (mprop == MP_STATIC) sb_puts(&line, "static ");
    if (mprop == MP_FRIEND) sb_puts(&line, "friend ");
    sb inner = {0};
    sb_printf(&inner, "%s(", sb_str(&spelled));
    pdb_type a;
    if (pdb_type_get(p, al, &a) && a.kind == LF_ARGLIST) {
        uint32_t cnt = pdb_u32(a.data);
        for (uint32_t i = 0; i < cnt && 4 + 4 * (i + 1) <= a.len; i++) {
            uint32_t at = pdb_u32(a.data + 4 + 4 * i);
            if (i) sb_puts(&inner, ", ");
            if (!at) {
                sb_puts(&inner, "...");
                continue;
            }
            const char *nm = "";
            if (has_impl) {
                int want = (int)i + (th ? 1 : 0);
                for (uint32_t v = 0; v < impl.nvars; v++)
                    if (impl.vars[v].param_index == want) {
                        nm = impl.vars[v].name;
                        break;
                    }
            }
            pdb_fmt_decl(p, at, nm, &inner);
            if (!commented) note_type(h, at, 0, 0);
        }
    }
    sb_putc(&inner, ')');
    if (th) {
        pdb_type pt, m;
        if (pdb_type_get(p, th, &pt) && pt.kind == LF_POINTER && pdb_type_get(p, pdb_u32(pt.data), &m) &&
            m.kind == LF_MODIFIER) {
            uint16_t qa = pdb_u16(m.data + 4);
            if (qa & 1) sb_puts(&inner, " const");
            if (qa & 2) sb_puts(&inner, " volatile");
        }
    }
    if (!is_mf)
        sb_puts(&line, sb_str(&inner));
    else if (is_ctor || conversion_op(f->name))
        sb_puts(&line, sb_str(&inner));
    else {
        pdb_fmt_decl(p, rv, sb_str(&inner), &line);
        if (!commented) note_type(h, rv, 0, 0);
    }
    if (mprop == MP_PURE || mprop == MP_PUREINTRO) sb_puts(&line, " = 0");
    sb_putc(&line, ';');

    if (!commented && (f->attr & 3) && (f->attr & 3) != *cur_access) {
        *cur_access = f->attr & 3;
        indent(out, level - 1);
        sb_printf(out, "%s:\n", access_name(f->attr));
    }
    indent(out, level);
    if (commented) sb_puts(out, (f->attr & 0x100) ? "// [compiler-generated] " : "// [unspellable] ");
    sb_puts(out, sb_str(&line));
    int cm = 0;
#define NOTE(...) do { sb_puts(out, cm++ ? ", " : " // "); sb_printf(out, __VA_ARGS__); } while (0)
    if (f->has_vbo) NOTE("vtbl slot %u", f->vboff / 4);
    else if (mprop == MP_VIRTUAL || mprop == MP_PURE) NOTE("override");
    if (f->has_vbo && f->overloads > 1) {
        h->overload_groups++;
        if (f->by_slot) NOTE("ordered by slot, against the PDB's method list");
    }
    if (thisadj) NOTE("this adjust 0x%X", thisadj);
    if (has_impl && impl.source) {
        const char *b = strrchr(impl.source, '\\');
        NOTE("%s:%u", b ? b + 1 : impl.source, impl.line_min);
    }
#undef NOTE
    sb_putc(out, '\n');
    if (has_impl) pdb_proc_free(&impl);
    sb_free(&line);
    sb_free(&inner);
    sb_free(&spelled);
}

static void print_udt(pdb_header_ctx *h, uint32_t ti, int level, const char *member, uint64_t member_off, sb *out);

static void print_enum_body(pdb_header_ctx *h, const hfields *f, int level, sb *out)
{
    (void)h;
    for (uint32_t i = 0; i < f->n; i++) {
        const hfield *x = &f->v[i];
        if (x->kind != LF_ENUMERATE) continue;
        indent(out, level);
        if (x->sg && (int64_t)x->off < 0)
            sb_printf(out, "%s = %lld,\n", x->name, (long long)(int64_t)x->off);
        else if (x->off >= 0x10000)
            sb_printf(out, "%s = 0x%llX,\n", x->name, (unsigned long long)x->off);
        else
            sb_printf(out, "%s = %llu,\n", x->name, (unsigned long long)x->off);
    }
}

/* Prints the UDT at ti. level 0 = top level, else nested. `member`: an anonymous UDT printed inline
 * as the type of that member. */
static void print_udt(pdb_header_ctx *h, uint32_t ti, int level, const char *member, uint64_t member_off, sb *out)
{
    pdb_file *p = h->p;
    ti = pdb_resolve_fwd(p, ti);
    pdb_udt u;
    if (!pdb_udt_read(p, ti, &u)) return;
    const char *kw = keyword(u.kind);
    indent(out, level);
    if (u.prop & PROP_FWDREF) {
        sb_printf(out, "%s %s; // no definition in the PDB\n", kw,
                  member ? "" : (level || h->in_namespace) ? pdb_unqualified(u.name) : u.name);
        pdb_udt_free(&u);
        return;
    }
    hfields f = {0};
    collect(p, u.field, &f, 0);
    if (member)
        sb_printf(out, "%s", kw);
    else
        sb_printf(out, "%s %s", kw, (level || h->in_namespace) ? pdb_unqualified(u.name) : u.name);
    if (u.kind == LF_ENUM) {
        sb_puts(out, " {\n");
        print_enum_body(h, &f, level + 1, out);
        indent(out, level);
        if (member && member[0])
            sb_printf(out, "} %s; /* +0x%03llX */\n", member, (unsigned long long)member_off);
        else if (member)
            sb_puts(out, "};\n");
        else
            sb_printf(out, "}; // sizeof 0x%llX\n", (unsigned long long)pdb_type_size(p, ti));
        hf_free(&f);
        pdb_udt_free(&u);
        return;
    }
    /* bases */
    int nb = 0;
    for (uint32_t i = 0; i < f.n; i++) {
        const hfield *x = &f.v[i];
        if (x->kind != LF_BCLASS && x->kind != LF_VBCLASS) continue;
        sb_puts(out, nb++ ? ", " : " : ");
        if (x->kind == LF_VBCLASS) sb_puts(out, "virtual ");
        const char *a = access_name(x->attr);
        if (a) sb_printf(out, "%s ", a);
        pdb_fmt_decl(p, x->type, "", out);
        if (x->kind == LF_BCLASS) sb_printf(out, " /* +0x%llX */", (unsigned long long)x->off);
        else sb_printf(out, " /* vbptr +0x%llX, vbtable %llu */", (unsigned long long)x->off, (unsigned long long)x->aux);
        note_type(h, x->type, 1, 0);
    }
    sb_puts(out, " {\n");
    if (u.prop & PROP_PACKED) {
        indent(out, level + 1);
        sb_puts(out, "// packed: the original was compiled under #pragma pack\n");
    }
    uint16_t cur = u.kind == LF_CLASS ? 1 : 3;
    const uint16_t default_access = cur;
    const char *cls_short = pdb_unqualified(u.name);
    /* nested types used before their definition: forward-declare (or, for enums, hoist) them */
    uint8_t *early = (uint8_t *)calloc(f.n ? f.n : 1, 1); /* 1 forward, 2 hoisted enum */
    sb text = {0};
    for (uint32_t j = 0; j < f.n; j++) {
        if (f.v[j].kind != LF_NESTTYPE) continue;
        pdb_udt nu;
        if (!pdb_udt_read(p, f.v[j].type, &nu)) continue;
        int nested = nested_in(nu.name, u.name) && strcmp(pdb_unqualified(nu.name), f.v[j].name) == 0 &&
                     !is_anonymous(nu.name);
        uint16_t nk = nu.kind;
        size_t ql = strlen(nu.name);
        for (uint32_t i = 0; nested && i < j && !early[j]; i++) {
            const hfield *y = &f.v[i];
            if (y->kind != LF_MEMBER && y->kind != LF_STMEMBER && y->kind != LF_ONEMETHOD && y->kind != LF_NESTTYPE)
                continue;
            sb_clear(&text);
            pdb_fmt_decl(p, y->type, "", &text);
            for (const char *s = strstr(sb_str(&text), nu.name); s; s = strstr(s + 1, nu.name)) {
                char after = s[ql];
                if (!(isalnum((unsigned char)after) || after == '_' || after == ':')) {
                    early[j] = nk == LF_ENUM ? 2 : 1;
                    break;
                }
            }
        }
        pdb_udt_free(&nu);
    }
    sb_free(&text);
    for (uint32_t j = 0; j < f.n; j++) {
        if (!early[j]) continue;
        if (early[j] == 2) {
            print_udt(h, f.v[j].type, level + 1, NULL, 0, out);
            continue;
        }
        pdb_udt nu;
        if (pdb_udt_read(p, f.v[j].type, &nu)) {
            indent(out, level + 1);
            sb_printf(out, "%s %s; // used before its definition\n", keyword(nu.kind), f.v[j].name);
            pdb_udt_free(&nu);
        }
    }
    uint64_t prev_end = 0;
    int prev_bitfield = 0;
    for (uint32_t i = 0; i < f.n; i++) {
        const hfield *x = &f.v[i];
        int L = level + 1;
        if ((x->kind == LF_MEMBER || x->kind == LF_STMEMBER || x->kind == LF_NESTTYPE) && (x->attr & 3) &&
            (x->attr & 3) != cur) {
            cur = x->attr & 3;
            indent(out, level);
            sb_printf(out, "%s:\n", access_name(cur));
        }
        switch (x->kind) {
        case LF_VFUNCTAB: {
            pdb_type pt, sh;
            unsigned slots = 0;
            if (pdb_type_get(p, x->type, &pt) && pt.kind == LF_POINTER && pdb_type_get(p, pdb_u32(pt.data), &sh) &&
                sh.kind == LF_VTSHAPE)
                slots = pdb_u16(sh.data);
            indent(out, L);
            sb_printf(out, "// vfptr /* +0x%03llX */, %u-slot vtable\n", (unsigned long long)x->off, slots);
            break;
        }
        case LF_IVBCLASS:
            indent(out, L);
            sb_puts(out, "// indirect virtual base ");
            pdb_fmt_decl(p, x->type, "", out);
            sb_putc(out, '\n');
            break;
        case LF_MEMBER: {
            pdb_type bt;
            int bitfield = pdb_type_get(p, x->type, &bt) && bt.kind == LF_BITFIELD;
            uint64_t sz = pdb_type_size(p, x->type);
            if (u.kind != LF_UNION && x->off < prev_end && !(bitfield && prev_bitfield)) {
                indent(out, L);
                sb_printf(out, "// overlaps the previous member (ends +0x%llX): an anonymous union or struct?\n",
                          (unsigned long long)prev_end);
            }
            if (!bitfield || !prev_bitfield || x->off + sz > prev_end) prev_end = x->off + sz;
            prev_bitfield = bitfield;
            /* an anonymous nested UDT is printed inline */
            pdb_udt mu;
            uint32_t mt = x->type;
            if (pdb_udt_read(p, mt, &mu)) {
                int anon = is_anonymous(mu.name);
                pdb_udt_free(&mu);
                if (anon) {
                    print_udt(h, mt, L, x->name, x->off, out);
                    break;
                }
            }
            note_type(h, x->type, 1, 0);
            indent(out, L);
            pdb_fmt_decl(p, x->type, x->name, out);
            if (bitfield)
                sb_printf(out, "; /* +0x%03llX bit %u */", (unsigned long long)x->off, bt.data[5]);
            else
                sb_printf(out, "; /* +0x%03llX */", (unsigned long long)x->off);
            note_alignment(h, x->type, out);
            sb_putc(out, '\n');
            break;
        }
        case LF_STMEMBER:
            note_type(h, x->type, 0, 0);
            indent(out, L);
            sb_puts(out, "static ");
            pdb_fmt_decl(p, x->type, x->name, out);
            sb_puts(out, ";\n");
            break;
        case LF_ONEMETHOD:
            print_method(h, u.name, cls_short, x, L, &cur, out);
            break;
        case LF_NESTTYPE: {
            pdb_udt nu;
            if (pdb_udt_read(p, x->type, &nu)) {
                int nested = nested_in(nu.name, u.name) && strcmp(pdb_unqualified(nu.name), x->name) == 0;
                int anon = is_anonymous(nu.name);
                pdb_udt_free(&nu);
                if (nested && anon) {
                    /* an anonymous enum holds constants; an anonymous struct or union is printed at its member */
                    pdb_udt au;
                    if (pdb_udt_read(p, x->type, &au) && au.kind == LF_ENUM) print_udt(h, x->type, L, "", 0, out);
                    pdb_udt_free(&au);
                    break;
                }
                if (nested && early[i] == 2) break; /* hoisted */
                if (nested) {
                    if (early[i] == 1 && cur != default_access) {
                        /* a redeclaration keeps the access of the forward declaration */
                        cur = default_access;
                        indent(out, level);
                        sb_printf(out, "%s:\n", access_name(cur));
                    }
                    print_udt(h, x->type, L, NULL, 0, out);
                    break;
                }
            }
            indent(out, L);
            if (strchr(x->name, '?') || strchr(x->name, '@')) {
                /* a member template's instance, entered under its decorated name: not a declaration */
                sb_puts(out, "// [unspellable] typedef ");
            } else {
                note_type(h, x->type, 0, 0);
                sb_puts(out, "typedef ");
            }
            pdb_fmt_decl(p, x->type, x->name, out);
            sb_puts(out, ";\n");
            break;
        }
        case LF_FRIENDCLS: {
            indent(out, L);
            pdb_udt fu;
            const char *fk = "class";
            if (pdb_udt_read(p, x->type, &fu)) {
                fk = keyword(fu.kind);
                pdb_udt_free(&fu);
            }
            sb_printf(out, "friend %s ", fk);
            pdb_fmt_decl(p, x->type, "", out);
            sb_puts(out, ";\n");
            break;
        }
        case LF_FRIENDFCN:
            indent(out, L);
            sb_puts(out, "friend ");
            pdb_fmt_decl(p, x->type, x->name, out);
            sb_puts(out, ";\n");
            break;
        default: break;
        }
    }
    if (f.stop_kind) {
        indent(out, level + 1);
        sb_printf(out, "// <unknown leaf 0x%04X>: the rest of the field list was not read\n", f.stop_kind);
    }
    indent(out, level);
    if (member)
        sb_printf(out, "} %s; /* +0x%03llX, sizeof 0x%llX */\n", member, (unsigned long long)member_off,
                  (unsigned long long)u.size);
    else
        sb_printf(out, "}; // sizeof 0x%llX\n", (unsigned long long)u.size);
    free(early);
    hf_free(&f);
    pdb_udt_free(&u);
}

/* "// template instance X: size 0x.., members +0x000 T* a, ..." */
static void print_instance_layout(pdb_header_ctx *h, const char *name, sb *out)
{
    pdb_file *p = h->p;
    uint32_t ti = pdb_udt_by_name(p, name);
    if (!ti) {
        sb_printf(out, "// template instance %s: no definition in the PDB\n", name);
        return;
    }
    pdb_udt u;
    if (!pdb_udt_read(p, ti, &u)) return;
    hfields f = {0};
    collect(p, u.field, &f, 0);
    sb_printf(out, "// template instance %s: size 0x%llX", name, (unsigned long long)u.size);
    int n = 0;
    for (uint32_t i = 0; i < f.n; i++) {
        const hfield *x = &f.v[i];
        if (x->kind == LF_BCLASS) {
            sb_puts(out, n++ ? ", " : "; members ");
            sb_puts(out, "base ");
            pdb_fmt_decl(p, x->type, "", out);
            sb_printf(out, " +0x%llX", (unsigned long long)x->off);
        } else if (x->kind == LF_VFUNCTAB) {
            sb_puts(out, n++ ? ", " : "; members ");
            sb_puts(out, "+0x000 vfptr");
        } else if (x->kind == LF_MEMBER) {
            sb_puts(out, n++ ? ", " : "; members ");
            sb_printf(out, "+0x%03llX ", (unsigned long long)x->off);
            pdb_fmt_decl(p, x->type, x->name, out);
        }
    }
    sb_putc(out, '\n');
    hf_free(&f);
    pdb_udt_free(&u);
}

void pdb_header_print(pdb_header_ctx *h, uint32_t ti, sb *out)
{
    pdb_file *p = h->p;
    ti = pdb_resolve_fwd(p, ti);
    pdb_udt u;
    if (!pdb_udt_read(p, ti, &u)) return;
    reset_class(h, u.name);
    /* a class in a namespace is printed inside it: "struct a::B {" does not compile */
    sb root_scope = {0};
    scope_of(u.name, &root_scope);
    h->in_namespace = root_scope.n && scope_is_namespace(p, sb_str(&root_scope));
    sb body = {0};
    print_udt(h, ti, 0, NULL, 0, &body);

    pdb_type t;
    pdb_type_get(p, ti, &t);
    sb_printf(out, "// %s: %s 0x%X\n", u.name, pdb_leaf_name(t.kind) ? pdb_leaf_name(t.kind) : "?", ti);
    if (is_template(u.name))
        sb_puts(out, "// template instance: write the class template by hand; this is the layout of one instantiation\n");
    if (u.kind != LF_ENUM) {
        print_home(h, out);
        if (h->methods_total)
            sb_printf(out, "// parameter names: %u of %u methods have a body in the PDB\n", h->methods_found,
                      h->methods_total);
    }
    /* What must be complete first (needs), what this header declares itself (fwd), and what neither can do (later). */
    sb needs = {0}, later = {0}, fwd = {0}, scope = {0}, done = {0}, params = {0}, key = {0};
    for (uint32_t i = 0; i < h->ndeps; i++) {
        const dep *d = &h->deps[i];
        scope_of(d->name, &scope);
        const char *unq = pdb_unqualified(d->name);
        const char *targs = strchr(unq, '<');
        int declarable = scope_is_namespace(p, sb_str(&scope)) && !is_anonymous(d->name);
        if (d->byval || d->kind == LF_ENUM) {
            sb_puts(&needs, needs.n ? ", " : "");
            sb_puts(&needs, d->name);
            sb_puts(&needs, is_template(d->name) ? " (template instance)" : d->kind == LF_ENUM ? " (enum)" :
                            !declarable ? " (nested)" : " (by value)");
            continue;
        }
        const char *why = NULL; /* why it cannot be declared here */
        if (!declarable)
            why = strchr(d->name, '`') ? " (anonymous namespace)" : is_anonymous(d->name) ? " (unnamed)" : " (nested)";
        else if (targs) {
            /* one declaration per class template, unless an instance is needed by value: then the template's
             * definition must be included anyway */
            size_t tn = (size_t)(targs - d->name); /* the template's qualified name */
            sb_clear(&key);
            sb_putc(&key, '\n');
            sb_putn(&key, d->name, tn);
            sb_putc(&key, '\n');
            int by_value = 0;
            for (uint32_t k = 0; k < h->ndeps && !by_value; k++)
                by_value = h->deps[k].byval && strncmp(h->deps[k].name, d->name, tn) == 0 && h->deps[k].name[tn] == '<';
            if (by_value || strstr(sb_str(&done), sb_str(&key))) continue;
            sb_clear(&params);
            int guessed = 0;
            if (!template_params(unq, &params, &guessed))
                why = " (template instance)";
            else {
                sb_puts(&done, sb_str(&key) + (done.n ? 1 : 0));
                int opened = open_namespaces(sb_str(&scope), &fwd);
                sb_printf(&fwd, "template <%s> %s %.*s;", sb_str(&params), keyword(d->kind), (int)(targs - unq), unq);
                for (int k = 0; k < opened; k++) sb_puts(&fwd, " }");
                if (guessed) sb_puts(&fwd, " // the type of a non-type parameter is a guess: the PDB names only its value");
                sb_putc(&fwd, '\n');
            }
        } else {
            int opened = open_namespaces(sb_str(&scope), &fwd);
            sb_printf(&fwd, "%s %s;", keyword(d->kind), unq);
            for (int k = 0; k < opened; k++) sb_puts(&fwd, " }");
            sb_putc(&fwd, '\n');
        }
        if (why) {
            sb_puts(&later, later.n ? ", " : "");
            sb_puts(&later, d->name);
            sb_puts(&later, why);
        }
    }
    if (needs.n) sb_printf(out, "// needs: %s\n", sb_str(&needs));
    if (later.n) sb_printf(out, "// declared elsewhere (pointer or reference only): %s\n", sb_str(&later));
    uint32_t self_vec = 0;
    if (u.kind != LF_ENUM && vec16(h, ti, 0, &self_vec) == V16_SELF)
        sb_printf(out, "// check alignment: %s is all floats, a multiple of 16 bytes, and on a multiple of 16 wherever "
                       "this PDB holds one. CodeView records no alignment: declare it __declspec(align(16)) if the PC "
                       "bytes agree\n",
                  u.name);
    if (h->naligned) {
        sb_puts(out, "// check alignment:");
        for (uint32_t i = 0; i < h->naligned; i++) {
            pdb_udt w;
            if (!pdb_udt_read(p, h->aligned[i], &w)) continue;
            sb_printf(out, "%s %s", i ? "," : "", w.name);
            pdb_udt_free(&w);
        }
        sb_puts(out, ": all floats, a multiple of 16 bytes, and on a multiple of 16 wherever this PDB holds one. "
                     "CodeView records no alignment; where the PC bytes want __declspec(align(16)), the marked members "
                     "and those after them move\n");
    }
    if (h->overload_groups)
        sb_puts(out, "// overloaded virtuals are in declaration order: VC8 gives an overload group its vtable slots in "
                     "reverse, so the slot numbers descend\n");
    sb_puts(out, sb_str(&fwd));
    /* template-instance layouts, for the instances needed by value */
    for (uint32_t i = 0; i < h->ndeps; i++)
        if (h->deps[i].byval && is_template(h->deps[i].name)) print_instance_layout(h, h->deps[i].name, out);
    if (h->in_namespace) {
        sb_clear(&key);
        open_namespaces(sb_str(&root_scope), &key);
        sb_printf(out, "%.*s\n", (int)(key.n - 1), sb_str(&key)); /* without the trailing space */
    } else if (root_scope.n)
        sb_printf(out, "// nested in %s: this definition goes inside it\n", sb_str(&root_scope));
    sb_puts(out, sb_str(&body));
    if (h->in_namespace) {
        for (const char *s = sb_str(&root_scope); s; s = strstr(s, "::") ? strstr(s, "::") + 2 : NULL) sb_putc(out, '}');
        sb_printf(out, " // namespace %s\n", sb_str(&root_scope));
    }
    sb_free(&body);
    sb_free(&needs);
    sb_free(&later);
    sb_free(&fwd);
    sb_free(&scope);
    sb_free(&done);
    sb_free(&params);
    sb_free(&key);
    sb_free(&root_scope);
    pdb_udt_free(&u);
}
