/* String builder and record cursor. */
#include "pdb.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void sb_free(sb *b)
{
    free(b->p);
    b->p = NULL;
    b->n = b->cap = 0;
}

void sb_clear(sb *b)
{
    b->n = 0;
    if (b->p) b->p[0] = 0;
}

void sb_reserve(sb *b, size_t extra)
{
    size_t need = b->n + extra + 1;
    if (need <= b->cap) return;
    size_t cap = b->cap ? b->cap : 64;
    while (cap < need) cap *= 2;
    char *np = (char *)realloc(b->p, cap);
    if (!np) {
        fputs("pdb: out of memory\n", stderr);
        exit(2);
    }
    b->p = np;
    b->cap = cap;
}

void sb_putn(sb *b, const char *s, size_t n)
{
    sb_reserve(b, n);
    memcpy(b->p + b->n, s, n);
    b->n += n;
    b->p[b->n] = 0;
}

void sb_puts(sb *b, const char *s) { sb_putn(b, s, strlen(s)); }

void sb_putc(sb *b, char c) { sb_putn(b, &c, 1); }

void sb_vprintf(sb *b, const char *fmt, va_list ap)
{
    va_list ap2;
    va_copy(ap2, ap);
    int n = vsnprintf(NULL, 0, fmt, ap2);
    va_end(ap2);
    if (n <= 0) return;
    sb_reserve(b, (size_t)n);
    vsnprintf(b->p + b->n, (size_t)n + 1, fmt, ap);
    b->n += (size_t)n;
}

void sb_printf(sb *b, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    sb_vprintf(b, fmt, ap);
    va_end(ap);
}

const char *sb_str(sb *b) { return b->p ? b->p : ""; }

void sb_set(sb *b, const char *s)
{
    sb_clear(b);
    sb_puts(b, s);
}

/* ---- cursor ---- */

static int cur_has(pdb_cur *c, size_t n)
{
    if (c->bad || (size_t)(c->end - c->p) < n) {
        c->bad = 1;
        c->p = c->end;
        return 0;
    }
    return 1;
}

uint8_t cur_u8(pdb_cur *c)
{
    if (!cur_has(c, 1)) return 0;
    return *c->p++;
}

uint16_t cur_u16(pdb_cur *c)
{
    if (!cur_has(c, 2)) return 0;
    uint16_t v = pdb_u16(c->p);
    c->p += 2;
    return v;
}

uint32_t cur_u32(pdb_cur *c)
{
    if (!cur_has(c, 4)) return 0;
    uint32_t v = pdb_u32(c->p);
    c->p += 4;
    return v;
}

void cur_skip(pdb_cur *c, size_t n)
{
    if (cur_has(c, n)) c->p += n;
}

uint64_t cur_numeric(pdb_cur *c, int *is_signed)
{
    int sg = 0;
    uint64_t v = 0;
    uint16_t leaf = cur_u16(c);
    if (leaf < 0x8000) {
        v = leaf;
    } else {
        switch (leaf) {
        case 0x8000: /* LF_CHAR */
            v = (uint64_t)(int64_t)(int8_t)cur_u8(c);
            sg = 1;
            break;
        case 0x8001: /* LF_SHORT */
            v = (uint64_t)(int64_t)(int16_t)cur_u16(c);
            sg = 1;
            break;
        case 0x8002: /* LF_USHORT */
            v = cur_u16(c);
            break;
        case 0x8003: /* LF_LONG */
            v = (uint64_t)(int64_t)(int32_t)cur_u32(c);
            sg = 1;
            break;
        case 0x8004: /* LF_ULONG */
            v = cur_u32(c);
            break;
        case 0x8009: /* LF_QUADWORD */
            v = cur_u32(c);
            v |= (uint64_t)cur_u32(c) << 32;
            sg = 1;
            break;
        case 0x800a: /* LF_UQUADWORD */
            v = cur_u32(c);
            v |= (uint64_t)cur_u32(c) << 32;
            break;
        case 0x8005: cur_skip(c, 4); break;  /* LF_REAL32 */
        case 0x8006: cur_skip(c, 8); break;  /* LF_REAL64 */
        case 0x8007: cur_skip(c, 10); break; /* LF_REAL80 */
        case 0x8008: cur_skip(c, 16); break; /* LF_REAL128 */
        case 0x8010: {                       /* LF_VARSTRING */
            uint16_t n = cur_u16(c);
            cur_skip(c, n);
            break;
        }
        default: c->bad = 1; break;
        }
    }
    if (is_signed) *is_signed = sg;
    return v;
}

const char *cur_name(pdb_cur *c, int st, sb *tmp)
{
    if (c->bad) return "";
    if (st) {
        uint8_t n = cur_u8(c);
        if (!cur_has(c, n)) return "";
        sb_clear(tmp);
        sb_putn(tmp, (const char *)c->p, n);
        c->p += n;
        return sb_str(tmp);
    }
    const uint8_t *z = (const uint8_t *)memchr(c->p, 0, (size_t)(c->end - c->p));
    if (z) {
        const char *s = (const char *)c->p;
        c->p = z + 1;
        return s;
    }
    sb_clear(tmp);
    sb_putn(tmp, (const char *)c->p, (size_t)(c->end - c->p));
    c->p = c->end;
    return sb_str(tmp);
}
