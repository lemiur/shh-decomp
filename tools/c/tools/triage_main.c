// triage -- why the written functions that do not match differ from retail, and which shared causes block the most.
//   triage --all | <unit>...  [--tsv <file>] [--top N]
//          [--missing-inlines] [--over-inlined] [--deltas] [--operands]
// Compiles each unit as match does (and reuses match's objects), then compares every STUB that has a body with retail,
// instruction by instruction (lib/funcdiff.h). One row per function: VA, size, our frame and retail's, class, name, and
// what differs. The four options print a ranking of shared causes instead (docs/tools.md, "triage").
#include "unitrun.h"
#include "funcdiff.h"
#include "symbolpair.h"
#include "pdb.h"

#include <capstone/capstone.h>
#include <windows.h>
#include <dbghelp.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

enum { T_EMPTY = FD_NCLASS, T_MISSING, T_NCLASS };

static const char *class_name(int c)
{
    return c == T_EMPTY ? "EMPTY" : c == T_MISSING ? "MISSING" : fd_class_name((FdClass)c);
}

typedef VEC(uint32_t) VaVec;

typedef struct {
    char *name;
    uint32_t va;            // 0: the map has no such symbol
    bool retail;            // only retail calls it; else only ours
} CallDiff;

typedef struct {
    char *where, *ours, *retail;
} OperDiff;

// How our object has a COMDAT function (an inline one, or a template's instance) that a retail body calls. An inline
// function that is called still reserves its locals in its callers, so a frame can only match when these agree.
typedef enum {
    N_NONE,                 // not looked at
    N_SAME,                 // a body with retail's frame size
    N_DIFF,                 // a body with another frame size
    N_UNDEF,                // no body: our headers only declare it
    N_OPT,                  // not comparable: the linked copy, or ours, has no /Od frame
    N_STATES
} NodeState;

typedef struct {
    uint32_t va;
    uint8_t state;
} Node;

typedef struct {
    const char *unit;
    VEC(Node) nodes;        // hashed by VA; cap is the table's size
} UnitInfo;

typedef struct {
    uint32_t va, n;         // n: how many times the function calls it
} Callee;

typedef struct {
    uint32_t va, size;
    UnitInfo *u;
    const char *name;
    int cls;
    int32_t fo, fr;         // our frame and retail's, in bytes
    uint32_t same, total;   // instructions that agree, and all of them (both sides, pairs counted once)
    char *detail;
    VEC(CallDiff) calls;
    VEC(OperDiff) opers;
    VaVec undef;            // COMDAT functions of retail that our object calls but has no body for
    VaVec undef_far;        // the same, called by the inline functions of our object that this one calls
    VEC(Callee) comdat;     // COMDAT functions retail's body calls
    char *cause;            // FRAME and SLOTS: what a ranking blames
} Row;

// Retail's copy of a COMDAT function.
typedef struct {
    bool done, framed;
    int32_t frame;
    VEC(Callee) calls;
} RetailFn;

static struct {
    Project p;
    PeImage pe;
    MapFile map;
    RunContext c;
    VEC(Row) rows;
    CRITICAL_SECTION lock, names;
    RetailFn *retail;               // per map symbol
    volatile LONG *ok[N_STATES];    // per map symbol: matching /Od functions that call it, by its state in their object
    // Where a function's marker is (per map symbol), and its state: M matches, D differs, - no body.
    const char **ann_file;
    int *ann_line;
    char *ann_state;
    int top;
} g;

static void usage(void)
{
    fprintf(stderr, "usage: triage --all | <src\\...cpp>...  [--tsv <file>] [--top N]\n"
                    "              [--missing-inlines] [--over-inlined] [--deltas] [--operands]\n");
    exit(2);
}

static bool va_add(VaVec *v, uint32_t va)
{
    for (size_t i = 0; i < v->len; i++)
        if (v->data[i] == va) return false;
    VEC_PUSH(*v, va);
    return true;
}

static bool va_has(const VaVec *v, uint32_t va)
{
    for (size_t i = 0; i < v->len; i++)
        if (v->data[i] == va) return true;
    return false;
}

// The undecorated name ("TFoo::Bar"), or the whole declaration. Caller frees.
static char *undecorate(const char *name, DWORD flags)
{
    char buf[2048];
    EnterCriticalSection(&g.names); // dbghelp is not thread-safe
    if (!UnDecorateSymbolName(name, buf, sizeof(buf), flags)) snprintf(buf, sizeof(buf), "%s", name);
    LeaveCriticalSection(&g.names);
    return xstrdup(buf);
}

// ---- what an operand's base register holds -------------------------------------------------------------------------
// Walks our instructions and remembers, per register and per local, where the value came from: "TFoo" (this, or a
// parameter or a return value of that type), "TFoo->+0x1c", "gGame".

typedef struct {
    int32_t off;
    char *from;
} SlotFrom;

typedef struct {
    char *reg[8];           // eax ecx edx ebx esi edi, by reg_index
    VEC(SlotFrom) slot;
    char *cls;              // the function's class, or NULL
    StrVec param;           // the parameters' types
    bool this_call;
} Flow;

static int reg_index(uint32_t r)
{
    switch (r) {
    case X86_REG_EAX: return 0;
    case X86_REG_ECX: return 1;
    case X86_REG_EDX: return 2;
    case X86_REG_EBX: return 3;
    case X86_REG_ESI: return 4;
    case X86_REG_EDI: return 5;
    default: return -1;
    }
}

// "struct TFoo const * const" -> "TFoo"
static char *plain_type(const char *t)
{
    char *s = xstrdup(t), *o = s;
    for (const char *q = s; *q;) {
        static const char *const drop[] = {"struct ", "class ", "union ", "enum ", "const", "virtual ", "static ", "public: ",
                                           "private: ", "protected: ", "__cdecl", "__thiscall", "__stdcall", "volatile"};
        size_t k = 0;
        for (; k < sizeof(drop) / sizeof(*drop); k++)
            if (starts_with(q, drop[k])) break;
        if (k < sizeof(drop) / sizeof(*drop)) { q += strlen(drop[k]); continue; }
        if (*q == '*' || *q == '&') { q++; continue; }
        *o++ = *q++;
    }
    *o = 0;
    char *r = xstrdup(trim(s));
    free(s);
    return r;
}

// Where a function's name starts in its undecorated declaration: after the calling convention.
static char *decl_name(char *und)
{
    static const char *const conv[] = {"__thiscall ", "__cdecl ", "__stdcall ", "__fastcall "};
    for (int k = 0; k < 4; k++) {
        char *q = strstr(und, conv[k]);
        if (q) return q + strlen(conv[k]);
    }
    return und;
}

// The last "::" of a qualified name outside template arguments, or NULL.
static char *last_scope(char *q)
{
    int depth = 0;
    char *at = NULL;
    for (; *q && !(*q == '(' && !depth); q++) {
        if (*q == '<') depth++;
        else if (*q == '>') depth--;
        else if (!depth && q[0] == ':' && q[1] == ':') { at = q; q++; }
    }
    return at;
}

static void flow_init(Flow *f, const char *name)
{
    memset(f, 0, sizeof(*f));
    char *und = undecorate(name, UNDNAME_COMPLETE);
    f->this_call = strstr(und, "__thiscall") != NULL;
    char *nm = decl_name(und), *at = last_scope(nm);
    if (at) f->cls = xstrndup(nm, (size_t)(at - nm));
    char *open = nm;
    for (int depth = 0; *open && !(*open == '(' && !depth); open++) depth += (*open == '<') - (*open == '>');
    if (*open == '(') {
        int depth = 0;
        char *start = open + 1;
        for (char *q = open + 1; *q; q++) {
            if (*q == '<' || *q == '(') depth++;
            else if (*q == '>') depth--;
            if ((*q == ',' || *q == ')') && !depth) {
                char *t = xstrndup(start, (size_t)(q - start));
                VEC_PUSH(f->param, plain_type(t));
                free(t);
                start = q + 1;
                if (*q == ')') break;
            } else if (*q == ')') depth--;
        }
    }
    free(und);
    if (f->this_call && f->cls) f->reg[1] = xstrdup(f->cls);
}

static void flow_free(Flow *f)
{
    for (int i = 0; i < 8; i++) free(f->reg[i]);
    for (size_t i = 0; i < f->slot.len; i++) free(f->slot.data[i].from);
    for (size_t i = 0; i < f->param.len; i++) free(f->param.data[i]);
    VEC_FREE(f->slot);
    VEC_FREE(f->param);
    free(f->cls);
}

static char **flow_slot(Flow *f, int32_t off)
{
    for (size_t i = 0; i < f->slot.len; i++)
        if (f->slot.data[i].off == off) return &f->slot.data[i].from;
    SlotFrom s = {off, NULL};
    VEC_PUSH(f->slot, s);
    return &f->slot.data[f->slot.len - 1].from;
}

// What the memory operand's base points to, or NULL.
static char *flow_base(Flow *f, const FdInsn *in)
{
    int r = reg_index(in->base);
    return r >= 0 && f->reg[r] ? f->reg[r] : NULL;
}

static void flow_set(char **to, const char *from)
{
    char *s = from && strlen(from) < 160 ? xstrdup(from) : NULL;
    free(*to);
    *to = s;
}

static void flow_step(Flow *f, const FdInsn *in)
{
    int d = reg_index(in->reg_dst), s = reg_index(in->reg_src);
    if (in->call) {
        char *type = NULL;
        if (in->imm.kind == FV_VA) {
            char nm[1024];
            char *und = undecorate(fd_val_text(&in->imm, &g.map, nm, sizeof(nm)), UNDNAME_COMPLETE);
            char *name = decl_name(und);
            if (name != und) {
                char *t = xstrndup(und, (size_t)(name - und));
                type = plain_type(t);
                free(t);
            }
            char *scope = last_scope(name);
            if (scope && strchr(scope, '(') && type && !*type) { // a constructor returns this
                *scope = 0;
                free(type);
                type = xstrdup(name);
            }
            free(und);
        }
        flow_set(&f->reg[0], type && *type ? type : NULL);
        flow_set(&f->reg[1], NULL);
        flow_set(&f->reg[2], NULL);
        free(type);
        return;
    }
    if (d >= 0) {
        if (s >= 0) flow_set(&f->reg[d], f->reg[s]);
        else if (in->slot) flow_set(&f->reg[d], *flow_slot(f, in->slot_off));
        else if (in->base == X86_REG_EBP && in->disp.kind == FV_NUM && in->disp.num >= 8) {
            size_t k = (size_t)(in->disp.num - 8) / 4;
            flow_set(&f->reg[d], k < f->param.len ? f->param.data[k] : NULL);
        } else if (in->disp.kind == FV_VA) {
            char nm[1024];
            flow_set(&f->reg[d], fd_val_text(&in->disp, &g.map, nm, sizeof(nm)));
        } else if (in->disp.kind == FV_NUM && flow_base(f, in)) {
            char *t = xsprintf("%s->+0x%x", flow_base(f, in), (unsigned)in->disp.num);
            flow_set(&f->reg[d], t);
            free(t);
        } else flow_set(&f->reg[d], NULL);
    } else if (in->slot && s >= 0) flow_set(flow_slot(f, in->slot_off), f->reg[s]);
}

// ---- one function --------------------------------------------------------------------------------------------------

static const MapSym *func_sym(uint32_t va) { return map_func_at(&g.map, va); }
static bool is_comdat(uint32_t va) { const MapSym *s = func_sym(va); return s && s->is_inline; }

static void add_call(Row *r, const FdInsn *in, bool retail)
{
    char nm[2048];
    if (in->imm.kind == FV_NONE) return; // through a register or a vtable
    CallDiff c = {xstrdup(fd_val_text(&in->imm, &g.map, nm, sizeof(nm))), in->imm.kind == FV_VA ? in->imm.va : 0, retail};
    VEC_PUSH(r->calls, c);
}

// Calls one side makes more often than the other: an unpaired call may have its partner a few instructions away.
static void cancel_calls(Row *r)
{
    for (size_t i = 0; i < r->calls.len; i++)
        for (size_t k = i + 1; k < r->calls.len; k++)
            if (r->calls.data[i].retail != r->calls.data[k].retail && !strcmp(r->calls.data[i].name, r->calls.data[k].name)) {
                free(r->calls.data[i].name);
                free(r->calls.data[k].name);
                memmove(&r->calls.data[k], &r->calls.data[k + 1], (r->calls.len - k - 1) * sizeof(CallDiff));
                memmove(&r->calls.data[i], &r->calls.data[i + 1], (r->calls.len - i - 2) * sizeof(CallDiff));
                r->calls.len -= 2;
                i--;
                break;
            }
}

static void operand_diffs(Row *r, const FdCode *a, const FdCode *b, const FdDiff *d)
{
    Flow f;
    flow_init(&f, r->name);
    size_t done = 0;
    for (size_t k = 0; k < d->steps.len; k++) {
        const FdStep *s = &d->steps.data[k];
        if (s->a < 0) continue;
        const FdInsn *x = &a->ins.data[s->a];
        for (; done < (size_t)s->a; done++) flow_step(&f, &a->ins.data[done]);
        if (s->kind != FP_VALUE || s->b < 0) continue;
        const FdInsn *y = &b->ins.data[s->b];
        char o[1024], t[1024];
        OperDiff od = {0};
        if (!fd_val_equal(&x->disp, &y->disp)) {
            const char *base = flow_base(&f, x);
            od.where = x->disp.kind != FV_NUM ? xstrdup("referent")
                       : x->base == X86_REG_EBP ? xstrdup("parameter")
                       : base ? xstrdup(base) : xstrdup("?");
            od.ours = xstrdup(fd_val_text(&x->disp, &g.map, o, sizeof(o)));
            od.retail = xstrdup(fd_val_text(&y->disp, &g.map, t, sizeof(t)));
            VEC_PUSH(r->opers, od);
        }
        if (!fd_val_equal(&x->imm, &y->imm)) {
            od.where = xstrdup(x->call ? "call" : x->imm.kind == FV_NUM && y->imm.kind == FV_NUM ? "number" : "referent");
            od.ours = xstrdup(fd_val_text(&x->imm, &g.map, o, sizeof(o)));
            od.retail = xstrdup(fd_val_text(&y->imm, &g.map, t, sizeof(t)));
            VEC_PUSH(r->opers, od);
        }
    }
    flow_free(&f);
}

// Retail COMDAT functions our object calls from sym's function without having a body for them. far_ collects those
// that our own inline functions call, however deep.
static void undefined_calls(FdObj *f, uint32_t sym, VaVec *direct, VaVec *far_, VaVec *seen, int depth)
{
    const CoffObj *o = f->obj;
    const CoffSym *y = &o->sym[sym];
    const CoffSection *sec = &o->sec[y->section - 1];
    for (uint32_t k = coff_reloc_lower_bound(sec, y->value); k < sec->nrel && sec->rel[k].va < f->end[sym]; k++) {
        uint32_t t = sec->rel[k].sym;
        const CoffSym *c = &o->sym[t];
        if (!c->name || c->name[0] == '$') continue;
        if (c->section == 0 && c->weak_default < 0) {
            uint32_t va = fd_sym_va(f, t);
            if (va && is_comdat(va)) va_add(depth ? far_ : direct, va);
        } else if (depth < 8 && f->end[t] && o->sec[c->section - 1].comdat_sel && va_add(seen, t))
            undefined_calls(f, t, direct, far_, seen, depth + 1);
    }
}

#define ADD_CALLEE(v, x) do { \
        size_t q_ = 0; \
        while (q_ < (v).len && (v).data[q_].va != (x)) q_++; \
        if (q_ < (v).len) (v).data[q_].n++; \
        else { Callee c_ = {(x), 1}; VEC_PUSH(v, c_); } \
    } while (0)

static const RetailFn *retail_fn(uint32_t va)
{
    RetailFn *r = &g.retail[map_find_va(&g.map, va)];
    EnterCriticalSection(&g.lock);
    bool done = r->done;
    LeaveCriticalSection(&g.lock);
    if (done) return r;
    FdCode c;
    fd_decode_retail(&g.pe, &g.map, va, &c);
    RetailFn n = {true, c.framed, c.frame, {0}};
    for (size_t k = 0; k < c.ins.len; k++) {
        const FdInsn *i = &c.ins.data[k];
        if (i->call && i->imm.kind == FV_VA && is_comdat(i->imm.va)) ADD_CALLEE(n.calls, i->imm.va);
    }
    fd_code_free(&c);
    EnterCriticalSection(&g.lock);
    if (!r->done) *r = n;
    LeaveCriticalSection(&g.lock);
    return r;
}

typedef struct {
    UnitInfo *u;
    FdObj *f;
    StrMap syms;            // the object's function names -> symbol index
} UnitCtx;

static Node *node_at(UnitInfo *u, uint32_t va)
{
    if ((u->nodes.len + 1) * 2 > u->nodes.cap) {
        Node *old = u->nodes.data;
        size_t n = u->nodes.cap;
        u->nodes.cap = n ? n * 2 : 64;
        u->nodes.data = xcalloc(u->nodes.cap, sizeof(Node));
        for (size_t i = 0; i < n; i++) {
            if (!old[i].va) continue;
            size_t h = old[i].va * 2654435761u >> 7 & (u->nodes.cap - 1);
            while (u->nodes.data[h].va) h = (h + 1) & (u->nodes.cap - 1);
            u->nodes.data[h] = old[i];
        }
        free(old);
    }
    size_t h = va * 2654435761u >> 7 & (u->nodes.cap - 1);
    while (u->nodes.data[h].va && u->nodes.data[h].va != va) h = (h + 1) & (u->nodes.cap - 1);
    if (!u->nodes.data[h].va) { u->nodes.data[h].va = va; u->nodes.len++; }
    return &u->nodes.data[h];
}

static int64_t our_copy(const UnitCtx *c, uint32_t va)
{
    int64_t si;
    for (size_t q = (size_t)map_find_va(&g.map, va); q < g.map.nsym && g.map.sym[q].va == va; q++)
        if (strmap_get(&c->syms, g.map.sym[q].name, &si)) return si;
    return -1;
}

// The state of a COMDAT function in the unit's object. When its frame differs, its own callees are looked at too.
static NodeState node_state(UnitCtx *c, uint32_t va)
{
    Node *n = node_at(c->u, va);
    if (n->state) return n->state;
    const RetailFn *r = retail_fn(va);
    int64_t si = our_copy(c, va);
    NodeState st = N_UNDEF;
    if (!r->framed) st = N_OPT;
    else if (si >= 0) {
        FdCode k;
        fd_ours_frame(c->f, (uint32_t)si, &k);
        st = !k.framed ? N_OPT : k.frame == r->frame ? N_SAME : N_DIFF;
    }
    n->state = (uint8_t)st;
    if (st == N_DIFF)
        for (size_t i = 0; i < r->calls.len; i++) node_state(c, r->calls.data[i].va);
    return st;
}

static void count_matching(UnitCtx *c, uint32_t sym)
{
    FdObj *f = c->f;
    const CoffObj *o = f->obj;
    const CoffSym *y = &o->sym[sym];
    const CoffSection *sec = &o->sec[y->section - 1];
    const uint8_t *code = sec->data + y->value;
    if (!sec->data || f->end[sym] < y->value + 3 || code[0] != 0x55 || code[1] != 0x8b || code[2] != 0xec) return;
    VaVec seen = {0};
    for (uint32_t k = coff_reloc_lower_bound(sec, y->value); k < sec->nrel && sec->rel[k].va < f->end[sym]; k++) {
        uint32_t t = sec->rel[k].sym;
        if (!o->sym[t].name || o->sym[t].name[0] == '$' || sec->rel[k].type != REL_I386_REL32) continue;
        uint32_t va = fd_sym_va(f, t);
        if (va && is_comdat(va) && va_add(&seen, va)) InterlockedIncrement(&g.ok[node_state(c, va)][map_find_va(&g.map, va)]);
    }
    VEC_FREE(seen);
}

static char *describe(const Row *r, const FdCode *a, const FdCode *b, const FdDiff *d, const char *note)
{
    switch (r->cls) {
    case FD_FRAME:
        return d->slots_moved ? xsprintf("%+d bytes in retail; %u locals move", r->fr - r->fo, d->slots_moved)
                              : xsprintf("%+d bytes in retail, below every local", r->fr - r->fo);
    case FD_SLOTS: return xsprintf("%u locals at other offsets", d->slots_moved);
    case FD_CALLS: {
        char buf[900] = "";
        for (int side = 1; side >= 0; side--)
            for (size_t i = 0, n = 0; i < r->calls.len; i++) {
                if (r->calls.data[i].retail != (side == 1)) continue;
                size_t at = strlen(buf);
                if (at + 200 > sizeof(buf)) break;
                snprintf(buf + at, sizeof(buf) - at, "%s%.180s", n++ ? ", " : side ? "only retail calls " : at ? "; only ours calls " : "only ours calls ",
                         r->calls.data[i].name);
            }
        return xstrdup(*buf ? buf : "the call set differs through registers or vtables");
    }
    case FD_OPERAND:
        if (r->opers.len)
            return xsprintf("%s: ours %s, retail %s%s", r->opers.data[0].where, r->opers.data[0].ours,
                            r->opers.data[0].retail, r->opers.len > 1 ? ", ..." : "");
        break;
    case FD_SAME:
        return xsprintf("the instructions agree; a call or jump goes through another thunk of the same function, or a "
                        "referent or funclet differs%s%s", *note ? ": " : "", note);
    default: break;
    }
    if (r->cls == T_EMPTY) return xsprintf("a placeholder body: %zu instructions, retail %zu", a->ins.len, b->ins.len);
    if (d->branch) return xstrdup("a branch goes elsewhere");
    const FdStep *s = d->first >= 0 ? &d->steps.data[d->first] : NULL;
    return xsprintf("%.0f%% aligned; first: ours \"%s\", retail \"%s\"", r->total ? 100.0 * r->same / r->total : 0.0,
                    s && s->a >= 0 ? a->ins.data[s->a].text : "-", s && s->b >= 0 ? b->ins.data[s->b].text : "-");
}

static void analyse(UnitCtx *c, const UnitFunc *uf, uint32_t sym, Row *r)
{
    FdCode a, b;
    FdDiff d;
    fd_decode_ours(c->f, sym, &a);
    fd_decode_retail(&g.pe, &g.map, uf->res.va, &b);
    fd_compare(&a, &b, &d);
    r->cls = d.cls;
    r->fo = a.frame;
    r->fr = b.frame;
    r->same = d.same;
    r->total = (uint32_t)d.steps.len;
    bool only = false;
    for (size_t k = 0; k < d.steps.len; k++) only |= d.steps.data[k].kind == FP_ONLY;
    for (size_t k = 0; k < d.steps.len; k++) {
        const FdStep *s = &d.steps.data[k];
        const FdInsn *x = s->a >= 0 ? &a.ins.data[s->a] : NULL, *y = s->b >= 0 ? &b.ins.data[s->b] : NULL;
        if (s->kind == FP_EQUAL || s->kind == FP_LOOSE || (s->kind == FP_VALUE && !only)) continue;
        if (x && x->call) add_call(r, x, false);
        if (y && y->call) add_call(r, y, true);
    }
    cancel_calls(r);
    operand_diffs(r, &a, &b, &d);
    for (size_t k = 0; k < b.ins.len; k++) {
        const FdInsn *y = &b.ins.data[k];
        if (y->call && y->imm.kind == FV_VA && is_comdat(y->imm.va)) {
            ADD_CALLEE(r->comdat, y->imm.va);
            node_state(c, y->imm.va);
        }
    }
    VaVec seen = {0};
    undefined_calls(c->f, sym, &r->undef, &r->undef_far, &seen, 0);
    VEC_FREE(seen);
    if (a.ins.len <= 12 && b.ins.len >= 3 * a.ins.len && r->cls != FD_SAME) r->cls = T_EMPTY;
    r->detail = describe(r, &a, &b, &d, uf->res.note);
    fd_diff_free(&d);
    fd_code_free(&a);
    fd_code_free(&b);
}

// ---- units ---------------------------------------------------------------------------------------------------------

static void run_unit(UnitRun *u)
{
    char *objname = unit_obj_name(u->unit), *unit = xstrdup(u->unit);
    for (char *q = unit; *q; q++)
        if (*q == '\\') *q = '/';
    FdObj f = {0};
    UnitCtx c = {xcalloc(1, sizeof(UnitInfo)), &f, {0}};
    c.u->unit = unit;
    if (!u->compile_code) {
        fd_obj_init(&f, &u->obj, &g.map, objname);
        for (uint32_t i = u->obj.nsym; i-- > 0;)
            if (u->obj.sym[i].name && f.end[i]) strmap_put(&c.syms, u->obj.sym[i].name, i);
    }
    for (size_t k = 0; k < u->funcs.len; k++) {
        UnitFunc *uf = &u->funcs.data[k];
        int64_t mi = map_find_va(&g.map, uf->res.va);
        if (mi >= 0 && !uf->ann.static_name) {
            g.ann_file[mi] = uf->ann.file;
            g.ann_line[mi] = uf->ann.line;
            g.ann_state[mi] = uf->res.status == CMP_MATCH ? 'M' : uf->res.status == CMP_MISSING ? '-' : 'D';
        }
        if (u->compile_code) continue;
        int64_t si = -1;
        if (uf->res.name && !strmap_get(&c.syms, uf->res.name, &si)) {
            si = -1;
            if (mi >= 0 && uf->res.status != CMP_MISSING)
                for (size_t q = (size_t)mi; si < 0 && q < g.map.nsym && g.map.sym[q].va == uf->res.va; q++)
                    si = coff_find_anonymous_symbol(&u->obj, &g.map, objname, &g.map.sym[q]);
        }
        if (uf->res.status == CMP_MATCH) {
            if (si >= 0) count_matching(&c, (uint32_t)si);
            continue;
        }
        Row r = {.va = uf->res.va, .size = uf->res.retail_len, .u = c.u, .cls = T_MISSING, .fo = -1, .fr = -1};
        r.name = xstrdup(uf->res.name ? uf->res.name : "?");
        if (uf->res.status == CMP_DIFF && si >= 0) analyse(&c, uf, (uint32_t)si, &r);
        else {
            if (!r.size && mi >= 0) r.size = map_func_extent(&g.map, &g.pe, (size_t)mi);
            r.detail = xstrdup(uf->res.note);
        }
        EnterCriticalSection(&g.lock);
        VEC_PUSH(g.rows, r);
        LeaveCriticalSection(&g.lock);
    }
    if (!u->compile_code) fd_obj_free(&f);
    strmap_free(&c.syms);
    free(objname);
}

typedef struct {
    UnitRun *runs;
    size_t n;
    volatile LONG64 next;
} Pool;

static DWORD WINAPI worker(LPVOID arg)
{
    Pool *p = arg;
    for (size_t i; (i = (size_t)(InterlockedIncrement64(&p->next) - 1)) < p->n;) run_unit(&p->runs[i]);
    return 0;
}

static void run_units(const StrVec *units, int *failed)
{
    static UnitRun runs[UNIT_WINDOW];
    for (size_t first = 0; first < units->len; first += UNIT_WINDOW) {
        unit_run_window(&g.c, units, first, runs);
        size_t n = units->len - first < UNIT_WINDOW ? units->len - first : UNIT_WINDOW;
        Pool pool = {runs, n, 0};
        HANDLE h[64];
        int threads = cpu_count() < 64 ? cpu_count() : 64;
        for (int i = 0; i < threads; i++)
            if (!(h[i] = CreateThread(NULL, 0, worker, &pool, 0, NULL))) die("cannot start a worker thread");
        for (int i = 0; i < threads; i++) { WaitForSingleObject(h[i], INFINITE); CloseHandle(h[i]); }
        for (size_t i = 0; i < n; i++) {
            if (runs[i].compile_code) {
                ++*failed;
                printf("COMPILE-ERROR %s (log %s)\n", runs[i].unit, runs[i].log_path);
            }
            unit_run_free(&runs[i]);
        }
    }
}

// ---- names ---------------------------------------------------------------------------------------------------------

typedef struct {
    char *generic;          // a template member with its arguments emptied ("TArray<>::InsertAtIndex/2"), else the
                            // decorated name
    bool thiscall;
} SymInfo;

static SymInfo *g_info;

static const SymInfo *sym_info(uint32_t va)
{
    int64_t i = map_find_va(&g.map, va);
    SymInfo *s = &g_info[i];
    if (s->generic) return s;
    const char *name = g.map.sym[i].name;
    char *full = undecorate(name, UNDNAME_COMPLETE), *only = undecorate(name, UNDNAME_NAME_ONLY);
    s->thiscall = strstr(full, "__thiscall") != NULL;
    if (strchr(only, '<')) {
        char *o = only, *w = only;
        int depth = 0;
        for (; *o; o++) {
            if (*o == '<') { if (!depth++) *w++ = '<'; continue; }
            if (*o == '>') { if (!--depth) *w++ = '>'; continue; }
            if (!depth) *w++ = *o;
        }
        *w = 0;
        int params = 0, d = 0;
        char *open = decl_name(full);
        for (; *open && !(*open == '(' && !d); open++) d += (*open == '<') - (*open == '>');
        if (*open == '(' && open[1] != ')' && strncmp(open, "(void)", 6)) {
            params = 1;
            d = 0;
            for (char *q = open + 1; *q && !(*q == ')' && !d); q++) {
                if (*q == '<' || *q == '(') d++;
                else if (*q == '>' || *q == ')') d--;
                else if (*q == ',' && !d) params++;
            }
        }
        s->generic = xsprintf("%s/%d", only, params);
    } else s->generic = xstrdup(name);
    free(full);
    free(only);
    return s;
}

// The bytes a declined inline call reserves in its caller: the callee's locals, without its own spill of this.
static int32_t reserve_of(uint32_t va)
{
    const RetailFn *r = retail_fn(va);
    if (!r->framed) return -1;
    int32_t n = r->frame - (sym_info(va)->thiscall ? 4 : 0);
    return n > 0 ? n : 0;
}

// ---- where an inline function's body belongs -------------------------------------------------------------------------
// The X360 debug build (Slayer_d) expands nothing, so it has a copy of every inline function, with the file and line its
// body was in.

typedef struct {
    bool ok;
    MapFile map;
    pdb_file pdb;
} XBuild;

static struct {
    bool tried;
    XBuild b[2];            // Slayer_d, then Slayer_r (the debug build lacks some of the renderer)
    StrVec files;           // our src files, repo-relative
} x;

static void home_open(void)
{
    x.tried = true;
    static const char *const names[] = {"Slayer_d", "Slayer_r"};
    for (int k = 0; k < 2; k++) {
        char *n = xsprintf("%s.map", names[k]), *m = xsprintf("%s.pdb", names[k]), err[512];
        char *mp = path_join(g.p.x360_dir, n), *pp = path_join(g.p.x360_dir, m);
        if (file_exists(mp) && file_exists(pp)) {
            wchar_t w[MAX_PATH];
            MultiByteToWideChar(CP_ACP, 0, pp, -1, w, MAX_PATH);
            map_load(&x.b[k].map, mp);
            x.b[k].ok = pdb_open(&x.b[k].pdb, w, err, sizeof(err)) == 0;
            if (!x.b[k].ok) fprintf(stderr, "triage: %s: %s\n", pp, err);
        }
        free(n);
        free(m);
        free(mp);
        free(pp);
    }
    static const char *const sfx[] = {".h", ".hpp", ".inl", ".cpp", ".c"};
    char *src = project_path(&g.p, "src");
    list_files(src, sfx, 5, &x.files);
    size_t root = strlen(g.p.root) + 1;
    for (size_t i = 0; i < x.files.len; i++) memmove(x.files.data[i], x.files.data[i] + root, strlen(x.files.data[i] + root) + 1);
    free(src);
}

// "src\Slayer\Standard\StdDynArray.hpp:633": the file and line of the X360 copy's body, as our file of that name, or
// the original path when we have none. NULL when neither X360 build has a copy.
static bool x360_proc(uint32_t va, pdb_proc *pr)
{
    if (!x.tried) home_open();
    memset(pr, 0, sizeof(*pr));
    for (int k = 0; k < 2; k++) {
        if (!x.b[k].ok) continue;
        const MapSym *xs = map_pair_x360(&x.b[k].map, func_sym(va)->name);
        if (xs && pdb_proc_at(&x.b[k].pdb, xs->va - x.b[k].map.base, pr)) return true;
    }
    return false;
}

// The locals the X360 debug build records for the function (it keeps every local on the stack), or NULL. VC8 orders a
// frame's slots by these names.
static char *x360_locals(uint32_t va)
{
    pdb_proc pr;
    if (!func_sym(va) || !x360_proc(va, &pr)) return NULL;
    char *res = NULL;
    for (uint32_t i = 0; i < pr.nvars; i++) {
        if (pr.vars[i].is_param || !pr.vars[i].decl) continue;
        char *n = res ? xsprintf("%s, %s", res, pr.vars[i].decl) : xstrdup(pr.vars[i].decl);
        free(res);
        res = n;
    }
    pdb_proc_free(&pr);
    return res;
}

static char *home_of(uint32_t va)
{
    pdb_proc pr;
    if (!x360_proc(va, &pr)) return NULL;
    char *res = NULL;
    const char *src = pr.nfiles ? pr.files[0] : pr.source;
    if (src) {
        const char *rel = src;
        static const char *const roots[] = {"c:\\slayer\\main\\", "c:\\slayer\\pc\\"};
        for (int k = 0; k < 2; k++)
            if (!_strnicmp(rel, roots[k], strlen(roots[k]))) rel = rel + strlen(roots[k]);
        const char *ours = NULL;
        for (size_t i = 0; i < x.files.len && !ours; i++) {
            size_t n = strlen(x.files.data[i]), m = strlen(rel);
            if (n >= m + 4 && !_stricmp(x.files.data[i] + n - m, rel)) ours = x.files.data[i];
        }
        res = xsprintf("%s:%u", ours ? ours : src, pr.line_min);
    }
    pdb_proc_free(&pr);
    return res;
}

// ---- the rankings --------------------------------------------------------------------------------------------------

typedef struct {
    uint32_t va;
    const char *key;
    int n[T_NCLASS], total, sole, far_;
    VaVec ex;               // example functions
    VEC(int32_t) delta;     // their frame differences
    uint8_t state;
} Group;
typedef VEC(Group) GroupVec;

static Group *group_at(GroupVec *v, StrMap *ix, const char *key)
{
    int64_t i;
    if (strmap_get(ix, key, &i)) return &v->data[i];
    Group q = {0};
    q.key = xstrdup(key);
    strmap_put(ix, key, (int64_t)v->len);
    VEC_PUSH(*v, q);
    return &v->data[v->len - 1];
}

static void group_add(Group *q, const Row *r)
{
    q->n[r->cls]++;
    q->total++;
    if (q->ex.len < 5) {
        VEC_PUSH(q->ex, r->va);
        VEC_PUSH(q->delta, r->fr - r->fo);
    }
}

static int frame_slots(const Group *q) { return q->n[FD_FRAME] + q->n[FD_SLOTS]; }

// By the functions it blocks, against the matching callers (in sole) that contradict it.
static int cmp_group(const void *a, const void *b)
{
    const Group *x_ = a, *y = b;
    double sx = (x_->total * 2 + frame_slots(x_) * 3 + x_->far_) / (1.0 + x_->sole);
    double sy = (y->total * 2 + frame_slots(y) * 3 + y->far_) / (1.0 + y->sole);
    if (sx != sy) return sx > sy ? -1 : 1;
    return strcmp(x_->key, y->key);
}

static void print_examples(const Group *q, bool deltas)
{
    for (size_t i = 0; i < q->ex.len; i++)
        if (deltas) printf("%s%08x(%+d)", i ? " " : "", q->ex.data[i], q->delta.data[i]);
        else printf("%s%08x", i ? " " : "", q->ex.data[i]);
}

// Where a function's marker is: "StdString.h:120 M" (matching), "D" (a body that differs), "-" (no body); or "-".
static const char *marker_text(uint32_t va, char *buf, size_t n)
{
    int64_t i = map_find_va(&g.map, va);
    if (i < 0 || !g.ann_file[i]) snprintf(buf, n, "-");
    else snprintf(buf, n, "%s:%d %c", path_basename(g.ann_file[i]), g.ann_line[i], g.ann_state[i]);
    return buf;
}

static long ok_all(int64_t mi)
{
    long n = 0;
    for (int s = 0; s < N_STATES; s++) n += g.ok[s][mi];
    return n;
}

static void print_symbol_line(const Group *q, bool deltas)
{
    char mk[300];
    char *home = home_of(q->va);
    printf("      %s\n      marker %s; home %s; e.g. ", func_sym(q->va)->name, marker_text(q->va, mk, sizeof(mk)),
           home ? home : "-");
    print_examples(q, deltas);
    printf("\n");
    free(home);
}

static void missing_inlines(void)
{
    GroupVec v = {0};
    StrMap ix = {0};
    for (size_t i = 0; i < g.rows.len; i++) {
        const Row *r = &g.rows.data[i];
        if (r->cls == T_MISSING || r->cls == T_EMPTY) continue;
        for (int far_ = 0; far_ < 2; far_++) {
            const VaVec *u = far_ ? &r->undef_far : &r->undef;
            for (size_t k = 0; k < u->len; k++) {
                if (far_ && va_has(&r->undef, u->data[k])) continue;
                char key[16];
                snprintf(key, sizeof(key), "%08x", u->data[k]);
                Group *q = group_at(&v, &ix, key);
                q->va = u->data[k];
                if (far_) q->far_++;
                else group_add(q, r);
            }
        }
    }
    for (size_t i = 0; i < v.len; i++) v.data[i].sole = (int)g.ok[N_UNDEF][map_find_va(&g.map, v.data[i].va)];
    if (v.len) qsort(v.data, v.len, sizeof(Group), cmp_group);
    printf("== missing inline bodies: retail COMDAT functions that our objects call with no body behind them (%zu)\n"
           "funcs: written functions that call it and differ (FRAME+SLOTS among them); via: those that reach it through an\n"
           "inline function of ours; ok: matching /Od functions that call it the same way; reserve: what a declined inline\n"
           "call to it reserves in the caller (its retail frame, less this)\n"
           "%5s %5s %4s %4s %7s\n", v.len, "funcs", "frame", "via", "ok", "reserve");
    for (size_t i = 0; i < v.len && i < (size_t)g.top; i++) {
        const Group *q = &v.data[i];
        printf("%5d %5d %4d %4d %7d\n", q->total, frame_slots(q), q->far_, q->sole, reserve_of(q->va));
        print_symbol_line(q, false);
    }
}

// Retail calls it and ours does not (ours expands it, or lacks the code), or the reverse.
static void over_inlined(void)
{
    for (int side = 1; side >= 0; side--) {
        GroupVec v = {0};
        StrMap ix = {0};
        for (size_t i = 0; i < g.rows.len; i++) {
            const Row *r = &g.rows.data[i];
            if (r->cls == T_MISSING || r->cls == T_EMPTY || !r->total || r->same * 2 < r->total) continue;
            for (size_t k = 0; k < r->calls.len; k++) {
                const CallDiff *c = &r->calls.data[k];
                if (c->retail != (side == 1)) continue;
                bool dup = false;
                for (size_t q = 0; q < k && !dup; q++) dup = r->calls.data[q].retail == c->retail && !strcmp(r->calls.data[q].name, c->name);
                if (dup) continue;
                Group *q = group_at(&v, &ix, c->name);
                q->va = c->va;
                group_add(q, r);
                if (c->va) q->state = node_at(r->u, c->va)->state;
            }
        }
        if (v.len) qsort(v.data, v.len, sizeof(Group), cmp_group);
        if (side)
            printf("== calls only retail makes (%zu functions called): ours expands the function, or lacks the code that\n"
                   "calls it. Rows aligned at least half way; ours: how our object has it (body = a copy with retail's frame,\n"
                   "frame = a copy with another frame, none = declared only)\n", v.len);
        else
            printf("\n== calls only ours makes (%zu functions called): retail expands the function (inline), or lacks the call.\n"
                   "retail: f i = a COMDAT copy, f = an ordinary function, absent = never out of line (inline everywhere)\n", v.len);
        printf("%5s %5s %-7s %s\n", "funcs", "frame", side ? "ours" : "retail", "function");
        static const char *const states[] = {"f", "body", "frame", "none", "opt"}; // f: not COMDAT in retail
        for (size_t i = 0; i < v.len && i < (size_t)g.top; i++) {
            const Group *q = &v.data[i];
            const MapSym *ms = q->va ? func_sym(q->va) : NULL;
            printf("%5d %5d %-7s %s\n      e.g. ", q->total, frame_slots(q),
                   side ? states[q->state] : !q->va ? "absent" : ms && ms->is_inline ? "f i" : "f", q->key);
            print_examples(q, false);
            printf("\n");
        }
        strmap_free(&ix);
    }
}

// The COMDAT functions whose own frame is wrong in our object, or that have no body there, that a function's frame
// depends on: an inline call reserves the callee's locals, so the deepest such function is the one to fix. A function
// that matching callers call in the same state is not one of them.
static bool cleared(uint32_t va, uint8_t state)
{
    return g.ok[state][map_find_va(&g.map, va)] > 0;
}

static void roots_of(UnitInfo *u, uint32_t va, VaVec *out, VaVec *seen)
{
    if (!va_add(seen, va)) return;
    uint8_t st = node_at(u, va)->state;
    if ((st != N_UNDEF && st != N_DIFF) || cleared(va, st)) return;
    if (st == N_UNDEF) {
        if (reserve_of(va) > 0) va_add(out, va);
        return;
    }
    size_t n = out->len;
    const RetailFn *r = retail_fn(va);
    for (size_t i = 0; i < r->calls.len; i++) roots_of(u, r->calls.data[i].va, out, seen);
    if (out->len == n) va_add(out, va);
}

static int cmp_long_desc(long a, long b) { return a > b ? -1 : a < b; }

static int cmp_candidate(const void *a, const void *b)
{
    const Group *x_ = a, *y = b;
    if (x_->total != y->total) return cmp_long_desc(x_->total, y->total);
    return strcmp(x_->key, y->key);
}

static int cmp_sole(const void *a, const void *b)
{
    const Group *x_ = a, *y = b;
    if (x_->sole != y->sole) return x_->sole > y->sole ? -1 : 1;
    return cmp_candidate(a, b);
}

// Functions explained, against the matching callers (in far_) that contradict it.
static int cmp_weighed(const void *a, const void *b)
{
    const Group *x_ = a, *y = b;
    double wx = x_->total / (1.0 + x_->far_), wy = y->total / (1.0 + y->far_);
    if (wx != wy) return wx > wy ? -1 : 1;
    return cmp_candidate(a, b);
}

static void deltas(bool show)
{
    // 1. roots
    GroupVec roots = {0};
    StrMap rix = {0};
    for (size_t i = 0; i < g.rows.len; i++) {
        Row *r = &g.rows.data[i];
        if (r->cls != FD_FRAME && r->cls != FD_SLOTS) continue;
        VaVec out = {0}, seen = {0};
        for (size_t k = 0; k < r->comdat.len; k++) roots_of(r->u, r->comdat.data[k].va, &out, &seen);
        for (size_t k = 0; k < out.len; k++) {
            char key[16];
            snprintf(key, sizeof(key), "%08x", out.data[k]);
            Group *q = group_at(&roots, &rix, key);
            q->va = out.data[k];
            q->state = node_at(r->u, out.data[k])->state;
            group_add(q, r);
            q->sole += out.len == 1;
        }
        if (out.len) {
            char nm[600];
            fd_val_text(&(FdVal){FV_VA, 0, out.data[0], NULL}, &g.map, nm, sizeof(nm));
            r->cause = xsprintf("callee %s %s%s", node_at(r->u, out.data[0])->state == N_UNDEF ? "has no body:" : "has another frame:",
                                nm, out.len > 1 ? " (and more)" : "");
        }
        VEC_FREE(out);
        VEC_FREE(seen);
    }
    if (roots.len) qsort(roots.data, roots.len, sizeof(Group), cmp_candidate);
    if (show) {
    printf("== FRAME and SLOTS functions by the inline callee whose own frame is wrong in our object, or that has no body\n"
           "there (the deepest one; %zu callees). funcs: functions that depend on it (sole: on it alone); ok: matching /Od\n"
           "callers with it in the same state (0 means nothing contradicts it); reserve: retail's frame less this\n"
           "%5s %5s %-9s %4s %7s\n", roots.len, "funcs", "sole", "state", "ok", "reserve");
    for (size_t i = 0; i < roots.len && i < (size_t)g.top; i++) {
        const Group *q = &roots.data[i];
        printf("%5d %5d %-9s %4ld %7d\n", q->total, q->sole, q->state == N_UNDEF ? "no body" : "frame", (long)ok_all(map_find_va(&g.map, q->va)),
               reserve_of(q->va));
        print_symbol_line(q, true);
    }
    }

    // 2. inline or not: a callee whose reservation is the whole difference
    GroupVec cand = {0};
    StrMap cix = {0};
    StrMap gok = {0}; // generic -> matching /Od callers of any instance
    for (size_t i = 0; i < g.map.nsym; i++) {
        long n = ok_all((int64_t)i);
        if (!n || !g.map.sym[i].is_inline || (i && g.map.sym[i - 1].va == g.map.sym[i].va)) continue;
        const char *k = sym_info(g.map.sym[i].va)->generic;
        int64_t old = 0;
        strmap_get(&gok, k, &old);
        strmap_put(&gok, k, old + n);
    }
    for (size_t i = 0; i < g.rows.len; i++) {
        Row *r = &g.rows.data[i];
        if (r->cls != FD_FRAME || r->cause || r->fo < 0 || r->fr < 0) continue;
        int32_t d = r->fr - r->fo;
        for (size_t k = 0; k < r->comdat.len; k++) {
            const Callee *c = &r->comdat.data[k];
            int32_t res = reserve_of(c->va);
            if (res <= 0 || (abs(d) != res && abs(d) != res * (int32_t)c->n)) continue;
            const SymInfo *si = sym_info(c->va);
            char *key = xsprintf("%c%s", d > 0 ? '+' : '-', si->generic);
            Group *q = group_at(&cand, &cix, key);
            free(key);
            q->va = c->va;
            group_add(q, r);
            if (!r->cause) {
                char nm[600];
                fd_val_text(&(FdVal){FV_VA, 0, c->va, NULL}, &g.map, nm, sizeof(nm));
                r->cause = xsprintf("%s %s reserves %d", d > 0 ? "retail inlines" : "ours inlines", nm, res);
            }
        }
    }
    for (size_t i = 0; i < cand.len; i++) {
        int64_t n = 0;
        strmap_get(&gok, cand.data[i].key + 1, &n);
        cand.data[i].far_ = (int)n; // the matching callers
    }
    if (cand.len) qsort(cand.data, cand.len, sizeof(Group), cmp_weighed);
    if (show) {
    printf("\n== FRAME functions whose difference one callee's reservation explains (%zu callees)\n"
           "+: retail reserves it and ours does not (declare it inline, or give it the body retail has);\n"
           "-: ours reserves it and retail does not (it is not inline in retail). ok: matching /Od callers of any instance\n"
           "%5s %4s %7s\n", cand.len, "funcs", "ok", "reserve");
    for (size_t i = 0; i < cand.len && i < (size_t)g.top; i++) {
        const Group *q = &cand.data[i];
        printf("%c%4d %4d %7d  %s\n", q->key[0], q->total, q->far_, reserve_of(q->va),
               strchr(q->key + 1, '<') ? q->key + 1 : "");
        print_symbol_line(q, true);
    }
    }

    if (!show) return;
    // 3. the rest, by function and difference
    GroupVec rest = {0};
    StrMap xix = {0};
    for (size_t i = 0; i < g.rows.len; i++) {
        Row *r = &g.rows.data[i];
        if (r->cls != FD_FRAME || r->cause) continue;
        const SymInfo *si = sym_info(r->va);
        char *key = xsprintf("%+5d %s", r->fr - r->fo, si->generic);
        Group *q = group_at(&rest, &xix, key);
        free(key);
        q->va = r->va;
        group_add(q, r);
    }
    if (rest.len) qsort(rest.data, rest.len, sizeof(Group), cmp_candidate);
    printf("\n== FRAME functions nothing above explains, by function (template members together) and difference (%zu groups)\n",
           rest.len);
    for (size_t i = 0; i < rest.len && i < (size_t)g.top; i++) {
        const Group *q = &rest.data[i];
        printf("%5d %s\n      e.g. ", q->total, q->key);
        print_examples(q, false);
        printf("\n");
    }
}

static void operands(void)
{
    GroupVec v = {0};
    StrMap ix = {0};
    for (size_t i = 0; i < g.rows.len; i++) {
        const Row *r = &g.rows.data[i];
        // Elsewhere a misaligned body pairs unrelated instructions.
        if (r->cls != FD_OPERAND && (r->cls == T_MISSING || r->cls == T_EMPTY || r->same * 10 < r->total * 9)) continue;
        StrMap once = {0};
        for (size_t k = 0; k < r->opers.len; k++) {
            const OperDiff *o = &r->opers.data[k];
            char *key = xsprintf("%s | ours %s | retail %s", o->where, o->ours, o->retail);
            if (!strmap_get(&once, key, NULL)) {
                strmap_put(&once, key, 1);
                group_add(group_at(&v, &ix, key), r);
            }
            free(key);
        }
        strmap_free(&once);
    }
    for (size_t i = 0; i < v.len; i++) v.data[i].sole = v.data[i].n[FD_OPERAND];
    if (v.len) qsort(v.data, v.len, sizeof(Group), cmp_sole);
    printf("== operand differences, by what the base register holds (a class, \"X->+0x1c\" for a member's pointee, a global)\n"
           "and the two values (%zu); funcs: functions with it, OPERAND: those it is the only kind of difference in\n"
           "%5s %7s\n", v.len, "funcs", "OPERAND");
    for (size_t i = 0; i < v.len && i < (size_t)g.top; i++) {
        const Group *q = &v.data[i];
        printf("%5d %7d %.400s\n      e.g. ", q->total, q->n[FD_OPERAND], q->key);
        print_examples(q, false);
        printf("\n");
    }
}

// ---- output --------------------------------------------------------------------------------------------------------

static const int k_order[] = {FD_FRAME, FD_SLOTS, FD_OPERAND, FD_CALLS, FD_SHAPE, FD_SAME, T_EMPTY, T_MISSING};

static int rank_of(int cls)
{
    for (int k = 0; k < T_NCLASS; k++)
        if (k_order[k] == cls) return k;
    return T_NCLASS;
}

static int cmp_row(const void *a, const void *b)
{
    const Row *x_ = a, *y = b;
    if (x_->cls != y->cls) return rank_of(x_->cls) - rank_of(y->cls);
    double px = x_->total ? (double)x_->same / x_->total : 0, py = y->total ? (double)y->same / y->total : 0;
    if (px != py) return px > py ? -1 : 1;
    return x_->va < y->va ? -1 : x_->va > y->va;
}

static void put_field(FILE *f, const char *s)
{
    fputc('\t', f);
    for (; s && *s; s++) fputc(*s == '\t' || *s == '\n' || *s == '\r' ? ' ' : *s, f);
}

static void write_tsv(const char *path)
{
    FILE *f = fopen(path, "wb");
    if (!f) die("cannot write %s", path);
    fprintf(f, "va\tsize\tunit\tname\tclass\tours_frame\tretail_frame\tsame\ttotal\tdetail\tcause\tretail_only_calls\t"
               "ours_only_calls\tmissing_inlines\tx360_locals\n");
    for (size_t i = 0; i < g.rows.len; i++) {
        const Row *r = &g.rows.data[i];
        fprintf(f, "%08x\t%u\t%s\t%s\t%s\t%d\t%d\t%u\t%u", r->va, r->size, r->u->unit, r->name, class_name(r->cls), r->fo, r->fr,
                r->same, r->total);
        put_field(f, r->detail);
        put_field(f, r->cause);
        for (int side = 1; side >= 0; side--) {
            fputc('\t', f);
            for (size_t k = 0, n = 0; k < r->calls.len; k++)
                if (r->calls.data[k].retail == (side == 1)) fprintf(f, "%s%s", n++ ? " " : "", r->calls.data[k].name);
        }
        fputc('\t', f);
        for (size_t k = 0; k < r->undef.len; k++) fprintf(f, "%s%s", k ? " " : "", func_sym(r->undef.data[k])->name);
        char *locals = r->cls == FD_FRAME || r->cls == FD_SLOTS ? x360_locals(r->va) : NULL;
        put_field(f, locals);
        free(locals);
        fputc('\n', f);
    }
    fclose(f);
}

static void print_rows(void)
{
    printf("%-8s %5s %5s %6s %-7s %s\n", "VA", "size", "ours", "retail", "class", "function  unit\n"
           "                                   what differs");
    for (size_t i = 0, n = 0; i < g.rows.len && n < (size_t)g.top; i++) {
        const Row *r = &g.rows.data[i];
        if (r->cls == T_MISSING) continue;
        n++;
        printf("%08x %5u %5d %6d %-7s %s  %s\n                                   %s%s%s\n", r->va, r->size, r->fo, r->fr,
               class_name(r->cls), r->name, r->u->unit, r->detail, r->cause ? "; " : "", r->cause ? r->cause : "");
    }
}

int main(int argc, char **argv)
{
    set_tool_name("triage");
    StrVec units = {0};
    bool all = false, missing = false, over = false, delta = false, oper = false;
    const char *tsv = NULL;
    g.top = 40;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--all")) all = true;
        else if (!strcmp(argv[i], "--missing-inlines")) missing = true;
        else if (!strcmp(argv[i], "--over-inlined")) over = true;
        else if (!strcmp(argv[i], "--deltas")) delta = true;
        else if (!strcmp(argv[i], "--operands")) oper = true;
        else if (!strcmp(argv[i], "--tsv") && i + 1 < argc) tsv = argv[++i];
        else if (!strcmp(argv[i], "--top") && i + 1 < argc) g.top = atoi(argv[++i]);
        else if (argv[i][0] == '-') usage();
        else VEC_PUSH(units, path_norm(argv[i]));
    }
    project_load(&g.p);
    if (all) project_units(&g.p, &units);
    if (!units.len || g.top < 1) usage();
    project_load_retail(&g.p, &g.pe, &g.map);
    InitializeCriticalSection(&g.lock);
    InitializeCriticalSection(&g.names);
    char *bdir = project_path(&g.p, "build\\match"); // match's objects: each tool reuses the other's
    runctx_init(&g.c, &g.p, &g.pe, &g.map, bdir);
    g.c.work_dir = run_dir(bdir);
    g.c.reuse = true;
    g.retail = xcalloc(g.map.nsym, sizeof(RetailFn));
    g_info = xcalloc(g.map.nsym, sizeof(SymInfo));
    for (int s = 0; s < N_STATES; s++) g.ok[s] = xcalloc(g.map.nsym, sizeof(LONG));
    g.ann_file = xcalloc(g.map.nsym, sizeof(char *));
    g.ann_line = xcalloc(g.map.nsym, sizeof(int));
    g.ann_state = xcalloc(g.map.nsym, 1);
    int failed = 0;
    run_units(&units, &failed);
    if (g.rows.len) qsort(g.rows.data, g.rows.len, sizeof(Row), cmp_row);
    // The causes go into the TSV, so they are worked out even when only the TSV is asked for.
    if (delta || tsv) deltas(delta);
    if (missing) missing_inlines();
    if (over) over_inlined();
    if (oper) operands();
    if (!missing && !over && !delta && !oper) print_rows();
    if (tsv) write_tsv(tsv);
    int n[T_NCLASS] = {0};
    for (size_t i = 0; i < g.rows.len; i++) n[g.rows.data[i].cls]++;
    printf("units %zu, not matching %zu:", units.len, g.rows.len);
    for (int k = 0; k < T_NCLASS; k++) printf("%s %s %d", k ? "," : "", class_name(k_order[k]), n[k_order[k]]);
    printf("\n");
    return failed ? 1 : 0;
}
