/* Symbol record iteration, register names and C13 line subsections. */
#include "pdb.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *pdb_sym_kind_name(uint16_t kind)
{
    switch (kind) {
    case S_END: return "S_END";
    case S_FRAMEPROC: return "S_FRAMEPROC";
    case S_OBJNAME: return "S_OBJNAME";
    case S_THUNK32: return "S_THUNK32";
    case S_BLOCK32: return "S_BLOCK32";
    case S_LABEL32: return "S_LABEL32";
    case S_REGISTER: return "S_REGISTER";
    case S_CONSTANT: return "S_CONSTANT";
    case S_UDT: return "S_UDT";
    case S_BPREL32: return "S_BPREL32";
    case S_LDATA32: return "S_LDATA32";
    case S_GDATA32: return "S_GDATA32";
    case S_PUB32: return "S_PUB32";
    case S_LPROC32: return "S_LPROC32";
    case S_GPROC32: return "S_GPROC32";
    case S_REGREL32: return "S_REGREL32";
    case S_LTHREAD32: return "S_LTHREAD32";
    case S_GTHREAD32: return "S_GTHREAD32";
    case S_COMPILE2: return "S_COMPILE2";
    case S_PROCREF: return "S_PROCREF";
    case S_DATAREF: return "S_DATAREF";
    case S_LPROCREF: return "S_LPROCREF";
    case S_SEPCODE: return "S_SEPCODE";
    case S_COMPILE3: return "S_COMPILE3";
    case S_LOCAL: return "S_LOCAL";
    case S_LPROC32_ID: return "S_LPROC32_ID";
    case S_GPROC32_ID: return "S_GPROC32_ID";
    case S_INLINESITE: return "S_INLINESITE";
    case S_INLINESITE_END: return "S_INLINESITE_END";
    case S_PROC_ID_END: return "S_PROC_ID_END";
    case S_REGISTER_ST: return "S_REGISTER_ST";
    case S_CONSTANT_ST: return "S_CONSTANT_ST";
    case S_UDT_ST: return "S_UDT_ST";
    case S_BPREL32_ST: return "S_BPREL32_ST";
    case S_LDATA32_ST: return "S_LDATA32_ST";
    case S_GDATA32_ST: return "S_GDATA32_ST";
    case S_PUB32_ST: return "S_PUB32_ST";
    case S_LPROC32_ST: return "S_LPROC32_ST";
    case S_GPROC32_ST: return "S_GPROC32_ST";
    case S_REGREL32_ST: return "S_REGREL32_ST";
    case S_BLOCK32_ST: return "S_BLOCK32_ST";
    case 0x0001: return "S_COMPILE";
    case 0x0009: return "S_OBJNAME_ST";
    case 0x1000: return "S_TI16_MAX";
    case 0x1004: return "S_MANYREG_ST";
    case 0x1005: return "S_COMPILE2_ST";
    case 0x100d: return "S_LTHREAD32_ST";
    case 0x100e: return "S_GTHREAD32_ST";
    case 0x1013: return "S_LOCALSLOT_ST";
    case 0x1019: return "S_ANNOTATION";
    case 0x0209: return "S_LABEL32_ST";
    case 0x0206: return "S_THUNK32_ST";
    case 0x0208: return "S_WITH32_ST";
    case 0x0400: return "S_PROCREF_ST";
    case 0x0401: return "S_DATAREF_ST";
    case 0x0402: return "S_ALIGN";
    case 0x0403: return "S_LPROCREF_ST";
    case 0x1104: return "S_WITH32";
    case 0x110a: return "S_MANYREG";
    case 0x1114: return "S_LMANDATA";
    case 0x1115: return "S_GMANDATA";
    case 0x1117: return "S_MANYREG2";
    case 0x1128: return "S_TOKENREF";
    case 0x1129: return "S_GMANPROC";
    case 0x112a: return "S_LMANPROC";
    case 0x112c: return "S_TRAMPOLINE";
    case 0x1136: return "S_SECTION";
    case 0x1137: return "S_COFFGROUP";
    case 0x1138: return "S_EXPORT";
    case 0x1139: return "S_CALLSITEINFO";
    case 0x113a: return "S_FRAMECOOKIE";
    case 0x113b: return "S_DISCARDED";
    case 0x113d: return "S_MSTOOL";
    case 0x1124: return "S_UNAMESPACE";
    default: return NULL;
    }
}

int pdb_sym_next(const uint8_t *buf, uint32_t size, uint32_t *pos, uint16_t *kind, const uint8_t **rec,
                 uint32_t *reclen)
{
    uint32_t q = *pos;
    if (q + 4 > size) return 0;
    uint16_t len = pdb_u16(buf + q);
    if (len < 2 || q + 2u + len > size) return 0;
    *kind = pdb_u16(buf + q + 2);
    *rec = buf + q + 4;
    *reclen = len - 2u;
    return 1;
}

const char *pdb_reg_name(uint16_t reg, char *tmp, size_t tmpsz)
{
    if (reg >= 1 && reg <= 32)
        snprintf(tmp, tmpsz, "r%u", reg - 1u);
    else if (reg >= 34 && reg <= 41)
        snprintf(tmp, tmpsz, "cr%u", reg - 34u);
    else if (reg >= 42 && reg <= 73)
        snprintf(tmp, tmpsz, "f%u", reg - 42u);
    else if (reg == 33)
        snprintf(tmp, tmpsz, "cr");
    else if (reg == 74)
        snprintf(tmp, tmpsz, "fpscr");
    else if (reg == 75)
        snprintf(tmp, tmpsz, "msr");
    else if (reg == 101)
        snprintf(tmp, tmpsz, "xer");
    else if (reg == 108)
        snprintf(tmp, tmpsz, "lr");
    else if (reg == 109)
        snprintf(tmp, tmpsz, "ctr");
    else
        snprintf(tmp, tmpsz, "reg%u", reg);
    return tmp;
}

/* ---- C13 ---- */

int pdb_c13_load(const pdb_file *p, const pdb_module *m, pdb_c13 *c)
{
    memset(c, 0, sizeof *c);
    if (m->sym_stream == 0xFFFF || m->c13_bytes == 0) return 0;
    c->owned = (uint8_t *)malloc(m->c13_bytes);
    if (!c->owned) return 0;
    c->size = pdb_stream_read(p, m->sym_stream, m->sym_bytes + m->c11_bytes, m->c13_bytes, c->owned);
    c->data = c->owned;
    uint32_t pos = 0, type, len;
    const uint8_t *d;
    while (pdb_c13_next(c, &pos, &type, &d, &len))
        if (type == DEBUG_S_FILECHKSMS) {
            c->chk = d;
            c->chk_size = len;
            break;
        }
    return 1;
}

void pdb_c13_free(pdb_c13 *c)
{
    free(c->owned);
    memset(c, 0, sizeof *c);
}

int pdb_c13_next(const pdb_c13 *c, uint32_t *pos, uint32_t *type, const uint8_t **data, uint32_t *len)
{
    uint32_t q = *pos;
    if (q + 8 > c->size) return 0;
    uint32_t t = pdb_u32(c->data + q), n = pdb_u32(c->data + q + 4);
    if (n > c->size - q - 8) return 0;
    *type = t & 0x7FFFFFFFu; /* drop DEBUG_S_IGNORE */
    *data = c->data + q + 8;
    *len = n;
    *pos = q + 8 + ((n + 3) & ~3u);
    return 1;
}

const char *pdb_c13_file(const pdb_file *p, const pdb_c13 *c, uint32_t chk_off)
{
    if (!c->chk || chk_off + 4 > c->chk_size) return NULL;
    return pdb_names_str(p, pdb_u32(c->chk + chk_off));
}
