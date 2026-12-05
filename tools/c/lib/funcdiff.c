// funcdiff.c -- see funcdiff.h.
#include "funcdiff.h"
#include "codegap.h"
#include "symbolpair.h"

#include <capstone/capstone.h>
#include <stdlib.h>
#include <string.h>

const char *fd_class_name(FdClass c)
{
    static const char *const names[] = {"SAME", "FRAME", "SLOTS", "CALLS", "OPERAND", "SHAPE"};
    return c < FD_NCLASS ? names[c] : "?";
}

static uint32_t rd32(const uint8_t *p) { return (uint32_t)(p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24); }

// ---- decoding ------------------------------------------------------------------------------------------------------

typedef struct {
    // ours
    FdObj *f;
    const CoffObj *obj;
    const CoffSection *sec;
    int section;
    uint32_t start;
    // retail
    const PeImage *pe;
    uint32_t va;
    // both
    const MapFile *map;
    uint32_t size;
    bool prologue;          // stop after it
} Side;

static const MapSym *sym_at(const MapFile *map, uint32_t va)
{
    int64_t i = map_find_va(map, va);
    return i >= 0 ? &map->sym[i] : NULL;
}

// The address one of our relocations names.
static FdVal ours_target(const Side *s, const CoffReloc *rel, uint32_t addend)
{
    FdVal v = {0};
    const CoffSym *y = &s->obj->sym[rel->sym];
    if (y->section == s->section) {
        uint32_t at = y->value + addend;
        if (at >= s->start && at < s->start + s->size && (y->name[0] == '$' || at != s->start)) {
            v.kind = FV_LOCAL;
            v.num = at - s->start;
            return v;
        }
    }
    v.name = y->name;
    bool anon = y->name[0] == '$' || y->name[0] == '.' || starts_with(y->name, "__ehhandler$") ||
                starts_with(y->name, "__unwindfunclet$") || starts_with(y->name, "__catch$");
    uint32_t va = anon ? 0 : fd_sym_va(s->f, rel->sym);
    if (va) {
        v.kind = FV_VA;
        v.va = va + addend;
        return v;
    }
    v.kind = anon || y->storage == 3 ? FV_ANON : FV_NAME;
    return v;
}

// The value of the 4-byte field at off of the function, or of a smaller one (field false) whose value is num.
static FdVal value_at(const Side *s, uint32_t off, bool field, bool relative, int64_t num, uint32_t next)
{
    FdVal v = {FV_NUM, num, 0, NULL};
    if (s->obj) {
        const CoffReloc *rel = field ? coff_reloc_at(s->sec, s->start + off) : NULL;
        if (rel) return ours_target(s, rel, rd32(s->sec->data + s->start + off));
        if (relative) {
            v.num = (int64_t)next + num;
            v.kind = v.num >= 0 && v.num < s->size ? FV_LOCAL : FV_ANON;
            v.name = "?";
        }
        return v;
    }
    uint32_t target;
    if (relative) target = s->va + next + (uint32_t)num;
    else if (field && pe_has_reloc(s->pe, s->va + off)) target = (uint32_t)num;
    else return v;
    if (target > s->va && target < s->va + s->size) {
        v.kind = FV_LOCAL;
        v.num = target - s->va;
        return v;
    }
    uint32_t t = pe_thunk_target(s->pe, target);
    v.kind = FV_VA;
    v.va = t ? t : target;
    v.num = 0;
    return v;
}

static uint32_t mix(uint32_t h, uint32_t x)
{
    h ^= x;
    h *= 0x01000193u;
    return h ^ (h >> 15);
}

typedef struct {
    bool open;              // still in the prologue
    int pending;            // the index of a "mov eax, N" that a stack probe call may follow, or -1
    int64_t probe;
} Prologue;

static bool is_reg(const cs_x86_op *o, x86_reg r) { return o->type == X86_OP_REG && o->reg == r; }

// Follows the prologue. Returns true when the instruction only allocates or frees the frame, so it is left out.
static bool prologue_step(Prologue *pr, FdCode *c, const cs_insn *in, const FdInsn *f, const MapFile *map, uint32_t prev_id)
{
    const cs_x86 *x = &in->detail->x86;
    const cs_x86_op *a = &x->operands[0], *b = &x->operands[1];
    if (in->id == X86_INS_MOV && is_reg(a, X86_REG_ESP) && is_reg(b, X86_REG_EBP)) return true;
    if (!pr->open) return false;
    bool fs = (x->op_count > 0 && a->type == X86_OP_MEM && a->mem.segment == X86_REG_FS) ||
              (x->op_count > 1 && b->type == X86_OP_MEM && b->mem.segment == X86_REG_FS);
    if (fs) return false;
    switch (in->id) {
    case X86_INS_PUSH:
        if (is_reg(a, X86_REG_ECX) && (c->framed ? prev_id == X86_INS_MOV || prev_id == X86_INS_AND : !c->ins.len)) {
            c->frame = 4;
            pr->open = false;
            return true;
        }
        if (a->type == X86_OP_MEM || is_reg(a, X86_REG_ECX) || is_reg(a, X86_REG_EDX)) pr->open = false;
        return false;
    case X86_INS_MOV:
        if (is_reg(a, X86_REG_EBP) && is_reg(b, X86_REG_ESP)) { c->framed = true; return false; }
        if (is_reg(a, X86_REG_EAX) && b->type == X86_OP_IMM) {
            pr->pending = (int)c->ins.len;
            pr->probe = b->imm;
            return false;
        }
        break;
    case X86_INS_AND:
        if (is_reg(a, X86_REG_ESP)) { c->aligned = true; return false; }
        break;
    case X86_INS_SUB:
        if (is_reg(a, X86_REG_ESP) && b->type == X86_OP_IMM) {
            c->frame = (int32_t)b->imm;
            pr->open = false;
            return true;
        }
        break;
    case X86_INS_CALL:
        if (pr->pending >= 0 && pr->pending == (int)c->ins.len - 1) {
            char nm[256];
            fd_val_text(&f->imm, map, nm, sizeof(nm));
            if (strstr(nm, "chkstk") || strstr(nm, "alloca_probe")) {
                c->frame = (int32_t)pr->probe;
                c->ins.len--;
                pr->open = false;
                return true;
            }
        }
        break;
    default: break;
    }
    pr->open = false;
    return false;
}

static void decode(Side *s, const uint8_t *code, FdCode *out)
{
    memset(out, 0, sizeof(*out));
    csh h;
    if (cs_open(CS_ARCH_X86, CS_MODE_32, &h) != CS_ERR_OK) die("capstone: cs_open failed");
    cs_option(h, CS_OPT_DETAIL, CS_OPT_ON);
    cs_insn *in = cs_malloc(h);
    Prologue pr = {true, -1, 0};
    uint32_t stop = s->size; // where the code ends and its jump tables start
    uint32_t prev_id = 0;
    for (uint32_t off = 0; off < stop;) {
        const uint8_t *p = code + off;
        size_t left = stop - off;
        uint64_t addr = off;
        FdInsn f = {0};
        f.off = off;
        if (!cs_disasm_iter(h, &p, &left, &addr, in)) {
            f.size = 1;
            f.shape = f.loose = mix(0x811c9dc5u, code[off]);
            snprintf(f.text, sizeof(f.text), "db 0x%02x", code[off]);
            VEC_PUSH(out->ins, f);
            off++;
            continue;
        }
        const cs_x86 *x = &in->detail->x86;
        uint32_t next = (uint32_t)addr;
        f.id = (uint16_t)in->id;
        f.size = (uint8_t)in->size;
        f.call = in->id == X86_INS_CALL;
        f.jump = !f.call && cs_insn_group(h, in, CS_GRP_JUMP);
        snprintf(f.text, sizeof(f.text), "%s %s", in->mnemonic, in->op_str);
        uint32_t sh = mix(mix(0x811c9dc5u, in->id), x->prefix[0]), lo = sh;
        for (int k = 0; k < x->op_count; k++) {
            const cs_x86_op *o = &x->operands[k];
            uint32_t kind = (uint32_t)o->type << 8 | (o->type == X86_OP_IMM ? 0 : o->size);
            sh = mix(sh, kind);
            lo = mix(lo, kind);
            if (o->type == X86_OP_REG) sh = mix(sh, o->reg);
            else if (o->type == X86_OP_IMM) {
                bool rel = f.call || f.jump;
                uint32_t at = off + x->encoding.imm_offset;
                // A branch's immediate is the target address, as capstone resolved it from the address given.
                int64_t num = rel ? (int64_t)(int32_t)((uint32_t)o->imm - next) : o->imm;
                f.imm = value_at(s, at, x->encoding.imm_offset && x->encoding.imm_size == 4, rel, num, next);
                if (!out->framed && in->id == X86_INS_ADD && is_reg(&x->operands[0], X86_REG_ESP)) f.imm.kind = FV_NONE;
            } else if (o->type == X86_OP_MEM) {
                const x86_op_mem *m = &o->mem;
                bool local = m->segment != X86_REG_FS &&
                             ((m->base == X86_REG_EBP && out->framed && m->disp < 0) ||
                              (m->base == X86_REG_ESP && (out->aligned || !out->framed)));
                sh = mix(mix(mix(sh, m->segment), m->index), (uint32_t)m->scale << 1 | local);
                lo = mix(lo, (uint32_t)(m->index != 0) << 1 | local);
                if (local) {
                    f.slot = true;
                    f.slot_off = (int32_t)m->disp;
                } else {
                    sh = mix(sh, m->base);
                    lo = mix(lo, m->base != 0);
                    f.base = (uint16_t)m->base;
                    f.disp = value_at(s, off + x->encoding.disp_offset,
                                      x->encoding.disp_offset && x->encoding.disp_size == 4, false, m->disp, next);
                    // A jump table, or its byte index table, ends the code.
                    if (f.disp.kind == FV_LOCAL && f.disp.num >= next && f.disp.num < stop) stop = (uint32_t)f.disp.num;
                }
            }
        }
        if (in->id == X86_INS_MOV || in->id == X86_INS_LEA || in->id == X86_INS_MOVZX || in->id == X86_INS_MOVSX) {
            if (x->operands[0].type == X86_OP_REG) f.reg_dst = (uint16_t)x->operands[0].reg;
            if (x->operands[1].type == X86_OP_REG) f.reg_src = (uint16_t)x->operands[1].reg;
        }
        f.shape = sh;
        f.loose = lo;
        if (!prologue_step(&pr, out, in, &f, s->map, prev_id)) VEC_PUSH(out->ins, f);
        prev_id = in->id;
        off = next;
        if (s->prologue && !pr.open) break;
    }
    cs_free(in, 1);
    cs_close(&h);
}

typedef struct {
    int16_t section;
    uint32_t value, sym;
} Start;

static int cmp_start(const void *a, const void *b)
{
    const Start *x = a, *y = b;
    if (x->section != y->section) return x->section < y->section ? -1 : 1;
    return x->value < y->value ? -1 : x->value > y->value;
}

// A function ends where the next function or external symbol of its section starts, as compare.c has it.
void fd_obj_init(FdObj *f, const CoffObj *o, const MapFile *map, const char *owner)
{
    FdObj n = {o, map, owner, xcalloc(o->nsym + 1, sizeof(uint32_t)), xmalloc(sizeof(uint32_t) * (o->nsym + 1))};
    memset(n.va, 0xff, sizeof(uint32_t) * (o->nsym + 1));
    VEC(Start) v = {0};
    for (uint32_t i = 0; i < o->nsym; i++) {
        const CoffSym *s = &o->sym[i];
        if (!s->name || s->section <= 0 || s->section > o->nsec || s->name[0] == '$') continue;
        if (!(o->sec[s->section - 1].flags & 0x20) || (!coff_sym_is_func(s) && s->storage != 2)) continue;
        Start st = {s->section, s->value, i};
        VEC_PUSH(v, st);
    }
    if (v.len) qsort(v.data, v.len, sizeof(Start), cmp_start);
    for (size_t i = 0; i < v.len; i++) {
        size_t k = i + 1;
        while (k < v.len && v.data[k].section == v.data[i].section && v.data[k].value == v.data[i].value) k++;
        bool next = k < v.len && v.data[k].section == v.data[i].section;
        n.end[v.data[i].sym] = next ? v.data[k].value : o->sec[v.data[i].section - 1].size;
    }
    VEC_FREE(v);
    *f = n;
}

void fd_obj_free(FdObj *f)
{
    free(f->end);
    free(f->va);
    memset(f, 0, sizeof(*f));
}

uint32_t fd_sym_va(FdObj *f, uint32_t sym)
{
    uint32_t *va = &f->va[sym];
    if (*va == 0xffffffffu) {
        int64_t other = f->obj->sym[sym].weak_default;
        const MapSym *ms = map_find_coff_symbol(f->map, f->obj, f->owner, sym, NULL);
        if (!ms && other >= 0) ms = map_find_coff_symbol(f->map, f->obj, f->owner, (uint32_t)other, NULL);
        *va = ms ? ms->va : 0;
    }
    return *va;
}

static void decode_ours(FdObj *f, uint32_t sym, bool prologue, FdCode *out)
{
    const CoffSym *y = &f->obj->sym[sym];
    Side s = {.f = f, .obj = f->obj, .map = f->map, .section = y->section, .start = y->value, .prologue = prologue};
    s.sec = &f->obj->sec[y->section - 1];
    uint32_t end = f->end[sym];
    memset(out, 0, sizeof(*out));
    if (!s.sec->data || end <= y->value) return;
    while (end > y->value + 1 && s.sec->data[end - 1] == 0xcc) end--;
    s.size = end - y->value;
    decode(&s, s.sec->data + y->value, out);
}

void fd_decode_ours(FdObj *f, uint32_t sym, FdCode *out) { decode_ours(f, sym, false, out); }

void fd_ours_frame(FdObj *f, uint32_t sym, FdCode *out)
{
    decode_ours(f, sym, true, out);
    VEC_FREE(out->ins);
}

void fd_decode_retail(const PeImage *pe, const MapFile *map, uint32_t va, FdCode *out)
{
    Side s = {.pe = pe, .map = map, .va = va};
    bool sure;
    int64_t off = pe_va_to_off(pe, va);
    s.size = codegap_extent(pe, map, va, &sure);
    if (off < 0) { memset(out, 0, sizeof(*out)); return; }
    decode(&s, pe->data + off, out);
}

void fd_decode_raw(const uint8_t *code, uint32_t size, FdCode *out)
{
    static const PeImage none = {0};
    Side s = {.pe = &none, .size = size};
    decode(&s, code, out);
}

void fd_code_free(FdCode *c) { VEC_FREE(c->ins); }

// ---- values --------------------------------------------------------------------------------------------------------

bool fd_val_equal(const FdVal *a, const FdVal *b)
{
    if (a->kind == FV_ANON || b->kind == FV_ANON) {
        const FdVal *o = a->kind == FV_ANON ? b : a;
        return o->kind == FV_ANON || o->kind == FV_VA || o->kind == FV_LOCAL;
    }
    if (a->kind != b->kind) return false;
    switch (a->kind) {
    case FV_NUM: return a->num == b->num;
    case FV_VA: return a->va == b->va;
    case FV_NAME: return !strcmp(a->name, b->name);
    default: return true;
    }
}

const char *fd_val_text(const FdVal *v, const MapFile *map, char *buf, size_t n)
{
    switch (v->kind) {
    case FV_NUM: snprintf(buf, n, "%s0x%llx", v->num < 0 ? "-" : "", (long long)(v->num < 0 ? -v->num : v->num)); break;
    case FV_LOCAL: snprintf(buf, n, "<local>"); break;
    case FV_NAME:
    case FV_ANON: snprintf(buf, n, "%s", v->name ? v->name : "?"); break;
    case FV_VA: {
        const MapSym *exact = map_func_at(map, v->va);
        if (!exact) exact = sym_at(map, v->va);
        int64_t i = exact ? -1 : map_floor(map, v->va);
        if (exact) snprintf(buf, n, "%s", exact->name);
        else if (i >= 0 && v->va - map->sym[i].va < 0x10000)
            snprintf(buf, n, "%s+0x%x", map->sym[i].name, v->va - map->sym[i].va);
        else snprintf(buf, n, "0x%08x", v->va);
        break;
    }
    default: snprintf(buf, n, "-"); break;
    }
    return buf;
}

// ---- alignment -----------------------------------------------------------------------------------------------------

static bool values_equal(const FdInsn *a, const FdInsn *b)
{
    return fd_val_equal(&a->disp, &b->disp) && fd_val_equal(&a->imm, &b->imm);
}

// How good a pair is: 0 cannot be paired. A pair of calls to different functions is worth less than a gap on either
// side of a good pair, so calls line up with themselves.
static int pair_score(const FdInsn *a, const FdInsn *b)
{
    if (a->loose != b->loose) return 0;
    if (a->shape != b->shape) return 2;
    if (values_equal(a, b)) return 6;
    return a->call ? 1 : 4;
}

static FdPair pair_kind(const FdInsn *a, const FdInsn *b)
{
    if (a->shape != b->shape) return FP_LOOSE;
    return values_equal(a, b) ? FP_EQUAL : FP_VALUE;
}

static void push_pair(FdDiff *d, const FdCode *a, const FdCode *b, size_t i, size_t j)
{
    FdStep s = {(int32_t)i, (int32_t)j, (uint8_t)pair_kind(&a->ins.data[i], &b->ins.data[j])};
    VEC_PUSH(d->steps, s);
}

static void push_only(FdDiff *d, int32_t i, int32_t j)
{
    FdStep s = {i, j, FP_ONLY};
    VEC_PUSH(d->steps, s);
}

static void align(const FdCode *a, const FdCode *b, FdDiff *d)
{
    size_t na = a->ins.len, nb = b->ins.len, pre = 0, post = 0;
    while (pre < na && pre < nb && pair_score(&a->ins.data[pre], &b->ins.data[pre]) == 6) pre++;
    while (post < na - pre && post < nb - pre &&
           pair_score(&a->ins.data[na - 1 - post], &b->ins.data[nb - 1 - post]) == 6)
        post++;
    for (size_t i = 0; i < pre; i++) push_pair(d, a, b, i, i);
    size_t n = na - pre - post, m = nb - pre - post;
    const FdInsn *x = a->ins.data + pre, *y = b->ins.data + pre;
    if (n && m && (uint64_t)n * m <= 400u * 1000 * 1000) {
        // dir: 1 pair, 2 skip ours, 3 skip retail's; best score of the suffixes from (i, j).
        uint8_t *dir = xmalloc(n * m);
        int *cur = xcalloc(m + 1, sizeof(int)), *below = xcalloc(m + 1, sizeof(int));
        for (size_t i = n; i-- > 0;) {
            cur[m] = 0;
            for (size_t j = m; j-- > 0;) {
                int best = below[j], how = 2;
                if (cur[j + 1] > best) { best = cur[j + 1]; how = 3; }
                int s = pair_score(&x[i], &y[j]);
                if (s && below[j + 1] + s >= best) { best = below[j + 1] + s; how = 1; }
                cur[j] = best;
                dir[i * m + j] = (uint8_t)how;
            }
            int *t = cur;
            cur = below;
            below = t;
        }
        size_t i = 0, j = 0;
        while (i < n && j < m) {
            int how = dir[i * m + j];
            if (how == 1) { push_pair(d, a, b, pre + i, pre + j); i++; j++; }
            else if (how == 2) push_only(d, (int32_t)(pre + i++), -1);
            else push_only(d, -1, (int32_t)(pre + j++));
        }
        while (i < n) push_only(d, (int32_t)(pre + i++), -1);
        while (j < m) push_only(d, -1, (int32_t)(pre + j++));
        free(dir);
        free(cur);
        free(below);
    } else {
        for (size_t i = 0; i < n; i++) push_only(d, (int32_t)(pre + i), -1);
        for (size_t j = 0; j < m; j++) push_only(d, -1, (int32_t)(pre + j));
    }
    for (size_t i = 0; i < post; i++) push_pair(d, a, b, na - post + i, nb - post + i);
}

static size_t index_of(const FdCode *c, int64_t off)
{
    size_t i = 0;
    while (i < c->ins.len && c->ins.data[i].off < off) i++;
    return i;
}

// Every instruction agrees: do the branches go to the same places?
static bool branches_agree(const FdCode *a, const FdCode *b)
{
    for (size_t i = 0; i < a->ins.len; i++) {
        const FdInsn *x = &a->ins.data[i], *y = &b->ins.data[i];
        if (x->jump && x->imm.kind == FV_LOCAL && y->imm.kind == FV_LOCAL &&
            index_of(a, x->imm.num) != index_of(b, y->imm.num))
            return false;
    }
    return true;
}

static uint32_t moved_slots(const FdCode *a, const FdCode *b, const FdDiff *d)
{
    VEC(int32_t) seen = {0};
    uint32_t moved = 0;
    for (size_t k = 0; k < d->steps.len; k++) {
        const FdStep *s = &d->steps.data[k];
        if (s->a < 0 || s->b < 0 || !a->ins.data[s->a].slot || !b->ins.data[s->b].slot) continue;
        int32_t x = a->ins.data[s->a].slot_off, y = b->ins.data[s->b].slot_off;
        if (x == y) continue;
        bool old = false;
        for (size_t q = 0; q < seen.len && !old; q++) old = seen.data[q] == x;
        if (old) continue;
        VEC_PUSH(seen, x);
        moved++;
    }
    VEC_FREE(seen);
    return moved;
}

void fd_compare(const FdCode *ours, const FdCode *retail, FdDiff *d)
{
    memset(d, 0, sizeof(*d));
    d->first = -1;
    align(ours, retail, d);
    bool only = false, loose = false;
    for (size_t k = 0; k < d->steps.len; k++) {
        const FdStep *s = &d->steps.data[k];
        if (s->kind == FP_EQUAL) { d->same++; continue; }
        if (d->first < 0) d->first = (int32_t)k;
        only |= s->kind == FP_ONLY;
        loose |= s->kind == FP_LOOSE;
    }
    d->slots_moved = moved_slots(ours, retail, d);
    if (d->first < 0) {
        if (!branches_agree(ours, retail)) { d->branch = true; d->cls = FD_SHAPE; }
        else if (ours->frame != retail->frame) d->cls = FD_FRAME;
        else d->cls = d->slots_moved ? FD_SLOTS : FD_SAME;
        return;
    }
    if (!only && !loose) { d->cls = FD_OPERAND; return; }
    // The first hunk that is more than a value: does one side make a call there that the other does not? Hunks less
    // than three equal instructions apart are one.
    d->cls = FD_SHAPE;
    size_t k = (size_t)d->first;
    while (k < d->steps.len && (d->steps.data[k].kind == FP_EQUAL || d->steps.data[k].kind == FP_VALUE)) k++;
    for (int equal = 0; k < d->steps.len && equal < 3; k++) {
        const FdStep *s = &d->steps.data[k];
        if (s->kind == FP_EQUAL) { equal++; continue; }
        equal = 0;
        if (s->kind != FP_LOOSE && ((s->a >= 0 && ours->ins.data[s->a].call) || (s->b >= 0 && retail->ins.data[s->b].call))) {
            d->cls = FD_CALLS;
            break;
        }
    }
}

void fd_diff_free(FdDiff *d) { VEC_FREE(d->steps); }
