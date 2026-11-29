// codegap.c -- see codegap.h.
#include "codegap.h"

#include <capstone/capstone.h>
#include <stdlib.h>
#include <string.h>

static uint32_t rd32(const uint8_t *p) { return (uint32_t)(p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24); }

typedef struct {
    const PeImage *pe;
    const uint8_t *code;    // the section's bytes
    uint32_t base, end;     // the section's VA range that has file bytes
    csh h;
    cs_insn *ins;
} Sweep;

static bool sweep_open(Sweep *s, const PeImage *pe, uint32_t va)
{
    memset(s, 0, sizeof(*s));
    const PeSection *sec = pe_section_of(pe, va);
    if (!sec || !(sec->flags & 0x20000000u) || va - sec->va >= sec->raw_size) return false;
    s->pe = pe;
    s->code = pe->data + sec->raw_off;
    s->base = sec->va;
    s->end = sec->va + sec->raw_size;
    if (cs_open(CS_ARCH_X86, CS_MODE_32, &s->h) != CS_ERR_OK) die("capstone: cs_open failed");
    cs_option(s->h, CS_OPT_DETAIL, CS_OPT_ON);
    s->ins = cs_malloc(s->h);
    return true;
}

static void sweep_close(Sweep *s)
{
    cs_free(s->ins, 1);
    cs_close(&s->h);
}

static uint8_t byte_at(const Sweep *s, uint32_t va) { return s->code[va - s->base]; }

// The end of the int3 run that starts at a.
static uint32_t int3_run(const Sweep *s, uint32_t a, uint32_t limit)
{
    while (a < limit && byte_at(s, a) == 0xcc) a++;
    return a;
}

typedef VEC(uint32_t) U32Vec;

static bool has_u32(const U32Vec *v, uint32_t x)
{
    for (size_t i = 0; i < v->len; i++)
        if (v->data[i] == x) return true;
    return false;
}

// The end of the function that starts at start (see codegap.h). *sure is false when a byte did not decode.
static uint32_t sweep_end(Sweep *s, uint32_t start, uint32_t limit, bool *sure)
{
    uint32_t a = start, ahead = start; // ahead: the highest address known to belong to the function
    U32Vec tables = {0};               // data the code indexes: jump tables and their byte index tables
    uint32_t res = limit;
    *sure = true;
    while (a < limit) {
        if (has_u32(&tables, a)) {
            // A jump table is base-relocated dwords; a byte index table runs to the next table or the padding.
            if (pe_has_reloc(s->pe, a))
                while (a + 4 <= limit && pe_has_reloc(s->pe, a)) a += 4;
            else
                do a++; while (a < limit && byte_at(s, a) != 0xcc && !has_u32(&tables, a));
            if (ahead < a) { res = a; break; }
            continue;
        }
        if (byte_at(s, a) == 0xcc) {
            // Padding reaches a 16-byte boundary; code holds none. A lone int3 is an instruction.
            uint32_t r = int3_run(s, a, limit);
            if (r == limit || !(r & 15)) { res = a; break; }
        }
        const uint8_t *p = s->code + (a - s->base);
        size_t left = limit - a;
        uint64_t addr = a;
        if (!cs_disasm_iter(s->h, &p, &left, &addr, s->ins)) { *sure = false; res = a; break; }
        uint32_t next = (uint32_t)addr;
        const cs_x86 *x = &s->ins->detail->x86;
        bool jump = cs_insn_group(s->h, s->ins, X86_GRP_JUMP);
        for (int k = 0; k < x->op_count; k++) {
            const cs_x86_op *op = &x->operands[k];
            if (jump && op->type == X86_OP_IMM) {
                uint32_t t = (uint32_t)op->imm;
                if (t > a && t < limit && t > ahead) ahead = t;
            } else if (op->type == X86_OP_MEM && (op->mem.base != X86_REG_INVALID || op->mem.index != X86_REG_INVALID) &&
                       x->encoding.disp_offset && pe_has_reloc(s->pe, a + x->encoding.disp_offset)) {
                uint32_t t = (uint32_t)op->mem.disp;
                if (t >= next && t < limit) {
                    if (!has_u32(&tables, t)) VEC_PUSH(tables, t);
                    if (t > ahead) ahead = t;
                }
            }
        }
        a = next;
        unsigned id = s->ins->id;
        bool stops = id == X86_INS_RET || id == X86_INS_RETF || id == X86_INS_JMP || id == X86_INS_LJMP ||
                     id == X86_INS_IRET || id == X86_INS_IRETD;
        if (stops && ahead < a) { res = a; break; }
    }
    VEC_FREE(tables);
    return res;
}

// The bound of a sweep that passes va: the next map symbol, or the end of the section's bytes.
static uint32_t sweep_limit(const Sweep *s, const MapFile *map, uint32_t va)
{
    uint32_t next = map_next_va(map, va);
    return (next && next < s->end) ? next : s->end;
}

// Function after function from start to limit. False when a sweep failed, or code resumed off a 16-byte boundary.
static bool walk(Sweep *s, uint32_t start, uint32_t limit, GapFuncs *out)
{
    for (uint32_t b = start; b < limit;) {
        bool sure;
        GapFunc f = {b, sweep_end(s, b, limit, &sure)};
        if (!sure) return false;
        VEC_PUSH(*out, f);
        uint32_t next = int3_run(s, f.end, limit);
        if (next < limit && (next & 15)) return false;
        b = next;
    }
    return true;
}

bool codegap_walk(const PeImage *pe, const MapFile *map, size_t i, GapFuncs *out)
{
    Sweep s;
    if (!sweep_open(&s, pe, map->sym[i].va)) return false;
    bool ok = walk(&s, map->sym[i].va, sweep_limit(&s, map, map->sym[i].va), out);
    sweep_close(&s);
    return ok;
}

uint32_t codegap_extent(const PeImage *pe, const MapFile *map, uint32_t va, bool *sure)
{
    Sweep s;
    *sure = false;
    if (!sweep_open(&s, pe, va)) return 0;
    uint32_t limit = sweep_limit(&s, map, va);
    uint32_t e = sweep_end(&s, va, limit, sure);
    if (!*sure) {
        // To the first int3 padding, or the bound.
        for (e = va; e < limit; e++)
            if (byte_at(&s, e) == 0xcc) {
                uint32_t r = int3_run(&s, e, limit);
                if (r == limit || !(r & 15)) break;
                e = r - 1;
            }
    }
    sweep_close(&s);
    return e - va;
}

bool codegap_check(const PeImage *pe, const MapFile *map, uint32_t va, char *why, size_t n)
{
    int64_t at = map_find_va(map, va);
    if (at >= 0) {
        snprintf(why, n, "0x%08x is the map symbol %s: that function has a name, use the normal marker", va,
                 map->sym[at].name);
        return false;
    }
    Sweep s;
    if (!sweep_open(&s, pe, va)) { snprintf(why, n, "0x%08x is not in a code section of the image", va); return false; }
    // 0 refused, 1 accepted, -1 the walk does not say
    int verdict = -1;
    if (va >= pe->ilt_start && va < pe->ilt_end) {
        snprintf(why, n, "0x%08x is inside the incremental-linking table", va);
        verdict = 0;
    } else if (va & 15) {
        snprintf(why, n, "0x%08x is not 16-byte aligned: every function of the image is", va);
        verdict = 0;
    }
    int64_t pi = map_floor(map, va);
    if (verdict < 0 && pi >= 0 && map->sym[pi].va >= s.base && map->sym[pi].va >= pe->ilt_end) {
        const MapSym *prev = &map->sym[pi];
        for (size_t k = (size_t)pi; k < map->nsym && map->sym[k].va == prev->va; k++)
            if (map->sym[k].is_func) { prev = &map->sym[k]; break; }
        GapFuncs fns = {0};
        uint32_t limit = sweep_limit(&s, map, va);
        bool whole = walk(&s, prev->va, limit, &fns);
        for (size_t k = 0; k < fns.len && verdict < 0; k++) {
            const GapFunc *f = &fns.data[k];
            if (va == f->va) verdict = 1; // never k == 0: va is no map symbol
            else if (va < f->end && k == 0) {
                snprintf(why, n, "0x%08x is inside %s (0x%08x; its code runs to 0x%08x): a static function starts in the "
                         "gap after it", va, prev->name, f->va, f->end);
                verdict = 0;
            } else if (va < f->end) {
                snprintf(why, n, "0x%08x is inside the function at 0x%08x, which the map does not list (its code runs to "
                         "0x%08x)", va, f->va, f->end);
                verdict = 0;
            } else if (k + 1 < fns.len || whole) {
                uint32_t next = k + 1 < fns.len ? fns.data[k + 1].va : limit;
                if (va >= next) continue;
                snprintf(why, n, "0x%08x is in the int3 padding after the function at 0x%08x (its code ends at 0x%08x); "
                         "the next function starts at 0x%08x", va, f->va, f->end, next);
                verdict = 0;
            }
        }
        VEC_FREE(fns);
    }
    if (verdict < 0) {
        // The walk proved nothing: only int3 padding directly before the VA shows that a function starts there.
        if (va > s.base && byte_at(&s, va - 1) == 0xcc) verdict = 1;
        else {
            snprintf(why, n, "no function boundary is known at 0x%08x: the byte before it is not int3 padding, and the "
                     "code before it could not be followed from the preceding map symbol", va);
            verdict = 0;
        }
    }
    sweep_close(&s);
    return verdict == 1;
}
