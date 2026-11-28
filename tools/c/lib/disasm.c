// disasm.c -- see disasm.h.
#include "disasm.h"

#include <capstone/capstone.h>
#include <string.h>
#include <stdlib.h>

static const PeImage *g_image;

void disasm_set_image(const PeImage *pe) { g_image = pe; }

static const char *sym_name(const MapFile *map, uint32_t va, uint32_t *delta)
{
    if (!map || !va) return NULL;
    if (g_image) {
        uint32_t t = pe_thunk_target(g_image, va);
        if (t) va = t; // name a thunk after the function it jumps to
    }
    int64_t i = map_floor(map, va);
    if (i < 0) return NULL;
    uint32_t d = va - map->sym[i].va;
    if (d > 0x10000) return NULL;
    *delta = d;
    return map->sym[i].name;
}

void disasm_x86(const uint8_t *code, uint32_t size, uint32_t va, const MapFile *map, InsnVec *out)
{
    csh h;
    if (cs_open(CS_ARCH_X86, CS_MODE_32, &h) != CS_ERR_OK) die("capstone: cs_open failed");
    cs_option(h, CS_OPT_DETAIL, CS_OPT_ON);
    cs_insn *ins = cs_malloc(h);
    const uint8_t *p = code;
    size_t left = size;
    uint64_t addr = va;
    while (left) {
        Insn o = {0};
        o.va = (uint32_t)addr;
        if (!cs_disasm_iter(h, &p, &left, &addr, ins)) {
            o.size = 1;
            o.bytes[0] = *p;
            snprintf(o.text, sizeof(o.text), "db 0x%02x", *p);
            p++, left--, addr++;
            VEC_PUSH(*out, o);
            continue;
        }
        o.size = (uint8_t)ins->size;
        memcpy(o.bytes, ins->bytes, ins->size > 16 ? 16 : ins->size);
        cs_x86 *x = &ins->detail->x86;
        for (int k = 0; k < x->op_count; k++) {
            if (x->operands[k].type == X86_OP_IMM && (cs_insn_group(h, ins, CS_GRP_JUMP) || cs_insn_group(h, ins, CS_GRP_CALL)))
                o.target = (uint32_t)x->operands[k].imm;
            else if (x->operands[k].type == X86_OP_MEM && x->operands[k].mem.base == X86_REG_INVALID &&
                     x->operands[k].mem.index == X86_REG_INVALID)
                o.target = (uint32_t)x->operands[k].mem.disp;
            else if (x->operands[k].type == X86_OP_IMM && map && (uint32_t)x->operands[k].imm >= map->base &&
                     map_floor(map, (uint32_t)x->operands[k].imm) >= 0 && (uint32_t)x->operands[k].imm >= 0x10000000u)
                o.target = (uint32_t)x->operands[k].imm;
        }
        uint32_t d = 0;
        const char *nm = sym_name(map, o.target, &d);
        if (nm && d) snprintf(o.text, sizeof(o.text), "%-6s %s  ; %s+0x%x", ins->mnemonic, ins->op_str, nm, d);
        else if (nm) snprintf(o.text, sizeof(o.text), "%-6s %s  ; %s", ins->mnemonic, ins->op_str, nm);
        else snprintf(o.text, sizeof(o.text), "%-6s %s", ins->mnemonic, ins->op_str);
        VEC_PUSH(*out, o);
    }
    cs_free(ins, 1);
    cs_close(&h);
}

static void hexbytes(char *buf, size_t n, const Insn *i)
{
    buf[0] = 0;
    for (int k = 0; k < i->size && k < 8; k++) snprintf(buf + strlen(buf), n - strlen(buf), "%02x", i->bytes[k]);
}

void disasm_print(FILE *f, const InsnVec *v)
{
    for (size_t i = 0; i < v->len; i++) {
        char hb[40];
        hexbytes(hb, sizeof(hb), &v->data[i]);
        fprintf(f, "%08x: %-16s %s\n", v->data[i].va, hb, v->data[i].text);
    }
}

int disasm_print_diff(FILE *f, const InsnVec *ours, const InsnVec *retail)
{
    size_t n = ours->len > retail->len ? ours->len : retail->len;
    int diffs = 0;
    for (size_t i = 0; i < n; i++) {
        const Insn *a = i < ours->len ? &ours->data[i] : NULL, *b = i < retail->len ? &retail->data[i] : NULL;
        bool same = a && b && a->size == b->size && !memcmp(a->bytes, b->bytes, a->size);
        diffs += !same;
        char ha[40] = "", hb[40] = "";
        if (a) hexbytes(ha, sizeof(ha), a);
        if (b) hexbytes(hb, sizeof(hb), b);
        fprintf(f, "%04x %-16s %-44.44s %c %-16s %s\n", a ? (unsigned)(a->va - ours->data[0].va) : 0u, ha,
                a ? a->text : "", same ? ' ' : '|', hb, b ? b->text : "");
    }
    return diffs;
}
