/* TPI records: access, UDT headers, forward-reference resolution, sizes, C++ spelling. */
#include "pdb.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int pdb_type_get(const pdb_file *p, uint32_t ti, pdb_type *out)
{
    if (ti < p->ti_begin || ti >= p->ti_end) return 0;
    uint32_t off = p->ti_off[ti - p->ti_begin];
    uint16_t len = pdb_u16(p->tpi + off);
    out->kind = pdb_u16(p->tpi + off + 2);
    out->data = p->tpi + off + 4;
    out->len = len - 2u;
    return 1;
}

const char *pdb_leaf_name(uint16_t kind)
{
    switch (kind) {
    case LF_VTSHAPE: return "LF_VTSHAPE";
    case LF_LABEL: return "LF_LABEL";
    case LF_MODIFIER: return "LF_MODIFIER";
    case LF_POINTER: return "LF_POINTER";
    case LF_ARRAY_ST: return "LF_ARRAY_ST";
    case LF_CLASS_ST: return "LF_CLASS_ST";
    case LF_STRUCTURE_ST: return "LF_STRUCTURE_ST";
    case LF_UNION_ST: return "LF_UNION_ST";
    case LF_ENUM_ST: return "LF_ENUM_ST";
    case LF_PROCEDURE: return "LF_PROCEDURE";
    case LF_MFUNCTION: return "LF_MFUNCTION";
    case LF_ARGLIST: return "LF_ARGLIST";
    case LF_FIELDLIST: return "LF_FIELDLIST";
    case LF_DERIVED: return "LF_DERIVED";
    case LF_BITFIELD: return "LF_BITFIELD";
    case LF_METHODLIST: return "LF_METHODLIST";
    case LF_BCLASS: return "LF_BCLASS";
    case LF_VBCLASS: return "LF_VBCLASS";
    case LF_IVBCLASS: return "LF_IVBCLASS";
    case LF_INDEX: return "LF_INDEX";
    case LF_VFUNCTAB: return "LF_VFUNCTAB";
    case LF_FRIENDCLS: return "LF_FRIENDCLS";
    case LF_VFUNCOFF: return "LF_VFUNCOFF";
    case LF_ENUMERATE: return "LF_ENUMERATE";
    case LF_ARRAY: return "LF_ARRAY";
    case LF_CLASS: return "LF_CLASS";
    case LF_STRUCTURE: return "LF_STRUCTURE";
    case LF_UNION: return "LF_UNION";
    case LF_ENUM: return "LF_ENUM";
    case LF_FRIENDFCN: return "LF_FRIENDFCN";
    case LF_MEMBER: return "LF_MEMBER";
    case LF_STMEMBER: return "LF_STMEMBER";
    case LF_METHOD: return "LF_METHOD";
    case LF_NESTTYPE: return "LF_NESTTYPE";
    case LF_ONEMETHOD: return "LF_ONEMETHOD";
    case LF_NESTTYPEEX: return "LF_NESTTYPEEX";
    case LF_INTERFACE: return "LF_INTERFACE";
    case LF_VFTABLE: return "LF_VFTABLE";
    case 0x100c: return "LF_DIMARRAY_ST";
    case 0x100d: return "LF_VFTPATH";
    case 0x1200: return "LF_SKIP";
    case 0x1202: return "LF_DEFARG_ST";
    case 0x1501: return "LF_TYPESERVER";
    case 0x1508: return "LF_DIMARRAY";
    case 0x150a: return "LF_ALIAS";
    case 0x1515: return "LF_TYPESERVER2";
    case 0x1601: return "LF_FUNC_ID";
    case 0x1602: return "LF_MFUNC_ID";
    case 0x1603: return "LF_BUILDINFO";
    case 0x1604: return "LF_SUBSTR_LIST";
    case 0x1605: return "LF_STRING_ID";
    case 0x1606: return "LF_UDT_SRC_LINE";
    case 0x1607: return "LF_UDT_MOD_SRC_LINE";
    default: return NULL;
    }
}

/* ---- primitives ---- */

static const char *prim_base(uint32_t t)
{
    switch (t & 0xff) {
    case 0x00: return "<notype>";
    case 0x01: return "<abs>";
    case 0x02: return "<segment>";
    case 0x03: return "void";
    case 0x04: return "<currency>";
    case 0x07: return "<not translated>";
    case 0x08: return "HRESULT";
    case 0x10: return "signed char";
    case 0x11: return "short";
    case 0x12: return "long";
    case 0x13: return "__int64";
    case 0x14: return "__int128";
    case 0x20: return "unsigned char";
    case 0x21: return "unsigned short";
    case 0x22: return "unsigned long";
    case 0x23: return "unsigned __int64";
    case 0x24: return "unsigned __int128";
    case 0x30: return "bool";
    case 0x31: return "__bool16";
    case 0x32: return "__bool32";
    case 0x33: return "__bool64";
    case 0x40: return "float";
    case 0x41: return "double";
    case 0x42: return "long double";
    case 0x43: return "__float128";
    case 0x44: return "__float48";
    case 0x46: return "__float16";
    case 0x68: return "__int8";
    case 0x69: return "unsigned __int8";
    case 0x70: return "char";
    case 0x71: return "wchar_t";
    case 0x72: return "__int16";
    case 0x73: return "unsigned __int16";
    case 0x74: return "int";
    case 0x75: return "unsigned int";
    case 0x76: return "__int64";
    case 0x77: return "unsigned __int64";
    case 0x78: return "__int128";
    case 0x79: return "unsigned __int128";
    case 0x7a: return "char16_t";
    case 0x7b: return "char32_t";
    case 0x7c: return "char8_t";
    default: return NULL;
    }
}

static uint32_t prim_size(uint32_t t)
{
    uint32_t mode = (t >> 8) & 0xf;
    if (mode == 6) return 8;
    if (mode == 7) return 16;
    if (mode) return 4;
    switch (t & 0xff) {
    case 0x10: case 0x20: case 0x30: case 0x68: case 0x69: case 0x70: case 0x7c: return 1;
    case 0x11: case 0x21: case 0x31: case 0x71: case 0x72: case 0x73: case 0x7a: case 0x46: return 2;
    case 0x08: case 0x12: case 0x22: case 0x32: case 0x40: case 0x74: case 0x75: case 0x7b: return 4;
    case 0x13: case 0x23: case 0x33: case 0x41: case 0x76: case 0x77: return 8;
    case 0x42: return 10;
    case 0x14: case 0x24: case 0x43: case 0x78: case 0x79: return 16;
    default: return 0;
    }
}

const char *pdb_prim_name(uint32_t ti)
{
    if (ti >= 0x1000) return NULL;
    return prim_base(ti);
}

/* ---- UDT headers ---- */

int pdb_udt_read(const pdb_file *p, uint32_t ti, pdb_udt *u)
{
    memset(u, 0, sizeof *u);
    pdb_type t;
    if (!pdb_type_get(p, ti, &t)) return 0;
    pdb_cur c = {t.data, t.data + t.len, 0};
    int st = 0;
    u->ti = ti;
    switch (t.kind) {
    case LF_CLASS_ST: case LF_STRUCTURE_ST:
        st = 1;
        /* fall through */
    case LF_CLASS: case LF_STRUCTURE: case LF_INTERFACE:
        u->kind = t.kind == LF_CLASS_ST ? LF_CLASS : t.kind == LF_STRUCTURE_ST ? LF_STRUCTURE : t.kind;
        u->count = cur_u16(&c);
        u->prop = cur_u16(&c);
        u->field = cur_u32(&c);
        u->derived = cur_u32(&c);
        u->vshape = cur_u32(&c);
        u->size = cur_numeric(&c, NULL);
        break;
    case LF_UNION_ST:
        st = 1;
        /* fall through */
    case LF_UNION:
        u->kind = LF_UNION;
        u->count = cur_u16(&c);
        u->prop = cur_u16(&c);
        u->field = cur_u32(&c);
        u->size = cur_numeric(&c, NULL);
        break;
    case LF_ENUM_ST:
        st = 1;
        /* fall through */
    case LF_ENUM:
        u->kind = LF_ENUM;
        u->count = cur_u16(&c);
        u->prop = cur_u16(&c);
        u->utype = cur_u32(&c);
        u->field = cur_u32(&c);
        break;
    default: return 0;
    }
    u->name = cur_name(&c, st, &u->tmp_name);
    u->unique = NULL;
    if ((u->prop & PROP_UNIQUENAME) && c.p < c.end) u->unique = cur_name(&c, st, &u->tmp_unique);
    if (u->kind == LF_ENUM) u->size = 0;
    return !c.bad || u->name[0];
}

void pdb_udt_free(pdb_udt *u)
{
    sb_free(&u->tmp_name);
    sb_free(&u->tmp_unique);
}

/* ---- name -> definition hash ---- */

static uint32_t hash_str(const char *s)
{
    uint32_t h = 2166136261u;
    for (; *s; s++) h = (h ^ (uint8_t)*s) * 16777619u;
    return h;
}

#define HASH_FWDREF 0x80000000u /* on an entry's type index: the name has forward references only */

static void hash_insert(pdb_file *p, const char *key, uint32_t ti)
{
    uint32_t mask = p->udt_hash_cap - 1;
    uint32_t i = hash_str(key) & mask;
    while (p->udt_hash[i].key) {
        if (strcmp(p->udt_hash[i].key, key) == 0) return; /* first definition wins */
        i = (i + 1) & mask;
    }
    p->udt_hash[i].key = key;
    p->udt_hash[i].ti = ti;
}

static void build_udt_hash(pdb_file *p)
{
    uint32_t count = p->ti_end - p->ti_begin;
    uint32_t cap = 1024;
    while (cap < count * 2) cap *= 2;
    p->udt_hash = (pdb_udt_hash_entry *)calloc(cap, sizeof *p->udt_hash);
    if (!p->udt_hash) return;
    p->udt_hash_cap = cap;
    for (uint32_t ti = p->ti_begin; ti < p->ti_end; ti++) {
        pdb_type t;
        pdb_type_get(p, ti, &t);
        if (t.kind != LF_CLASS && t.kind != LF_STRUCTURE && t.kind != LF_UNION && t.kind != LF_ENUM &&
            t.kind != LF_INTERFACE)
            continue; /* _ST names are not NUL-terminated, so they are not hashed */
        pdb_udt u;
        if (!pdb_udt_read(p, ti, &u)) continue;
        if (!(u.prop & PROP_FWDREF) && !u.tmp_name.p) {
            if (u.unique && !u.tmp_unique.p) hash_insert(p, u.unique, ti);
            hash_insert(p, u.name, ti);
        }
        pdb_udt_free(&u);
    }
    /* Then the names that have only forward references (a class no unit of the build defines), marked: a
     * definition entered above keeps its place. */
    for (uint32_t ti = p->ti_begin; ti < p->ti_end; ti++) {
        pdb_type t;
        pdb_type_get(p, ti, &t);
        if (t.kind != LF_CLASS && t.kind != LF_STRUCTURE && t.kind != LF_UNION && t.kind != LF_ENUM &&
            t.kind != LF_INTERFACE)
            continue;
        pdb_udt u;
        if (!pdb_udt_read(p, ti, &u)) continue;
        if ((u.prop & PROP_FWDREF) && !u.tmp_name.p) hash_insert(p, u.name, ti | HASH_FWDREF);
        pdb_udt_free(&u);
    }
}

/* The entry for a name: a definition's type index, or a forward reference's with HASH_FWDREF set, or 0. */
static uint32_t hash_lookup(pdb_file *p, const char *key)
{
    if (!p->udt_hash) build_udt_hash(p);
    if (!p->udt_hash) return 0;
    uint32_t mask = p->udt_hash_cap - 1;
    uint32_t i = hash_str(key) & mask;
    while (p->udt_hash[i].key) {
        if (strcmp(p->udt_hash[i].key, key) == 0) return p->udt_hash[i].ti;
        i = (i + 1) & mask;
    }
    return 0;
}

static uint32_t hash_find(pdb_file *p, const char *key)
{
    uint32_t ti = hash_lookup(p, key);
    return (ti & HASH_FWDREF) ? 0 : ti;
}

uint32_t pdb_udt_declared(pdb_file *p, const char *name) { return hash_lookup(p, name) & ~HASH_FWDREF; }

uint32_t pdb_resolve_fwd(pdb_file *p, uint32_t ti)
{
    pdb_udt u;
    if (!pdb_udt_read(p, ti, &u)) return ti;
    uint32_t r = ti;
    if (u.prop & PROP_FWDREF) {
        uint32_t d = u.unique ? hash_find(p, u.unique) : 0;
        if (!d) d = hash_find(p, u.name);
        if (d) r = d;
    }
    pdb_udt_free(&u);
    return r;
}

/* ---- sizes ---- */

static uint64_t type_size(pdb_file *p, uint32_t ti, int depth)
{
    if (depth > 64) return 0;
    if (ti < 0x1000) return prim_size(ti);
    pdb_type t;
    if (!pdb_type_get(p, ti, &t)) return 0;
    pdb_cur c = {t.data, t.data + t.len, 0};
    switch (t.kind) {
    case LF_MODIFIER: return type_size(p, cur_u32(&c), depth + 1);
    case LF_POINTER: {
        cur_u32(&c);
        uint32_t attr = cur_u32(&c);
        uint32_t sz = (attr >> 13) & 0x3f;
        return sz ? sz : 4;
    }
    case LF_ARRAY: case LF_ARRAY_ST:
        cur_u32(&c);
        cur_u32(&c);
        return cur_numeric(&c, NULL);
    case LF_BITFIELD: return type_size(p, cur_u32(&c), depth + 1);
    case LF_ENUM: case LF_ENUM_ST: {
        pdb_udt u;
        pdb_udt_read(p, ti, &u);
        uint64_t s = type_size(p, u.utype, depth + 1);
        pdb_udt_free(&u);
        return s;
    }
    case LF_CLASS: case LF_STRUCTURE: case LF_INTERFACE: case LF_UNION: case LF_CLASS_ST: case LF_STRUCTURE_ST:
    case LF_UNION_ST: {
        uint32_t d = pdb_resolve_fwd(p, ti);
        pdb_udt u;
        pdb_udt_read(p, d, &u);
        uint64_t s = (u.prop & PROP_FWDREF) ? 0 : u.size;
        pdb_udt_free(&u);
        return s;
    }
    default: return 0;
    }
}

uint64_t pdb_type_size(pdb_file *p, uint32_t ti) { return type_size(p, ti, 0); }

/* ---- C++ spelling ---- */

static int ident_char(char ch) { return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || ch == '_' || ch == '~' || (ch >= '0' && ch <= '9') || (unsigned char)ch >= 0x80; }

static void join(sb *out, const char *base, const char *inner)
{
    sb_puts(out, base);
    if (inner[0]) {
        if (inner[0] != '*' && inner[0] != '&' && inner[0] != '[') sb_putc(out, ' ');
        sb_puts(out, inner);
    }
}

static void fmt_decl(pdb_file *p, uint32_t ti, const char *inner, sb *out, int depth);

static void fmt_args(pdb_file *p, uint32_t arglist, sb *out, int depth)
{
    pdb_type t;
    if (!pdb_type_get(p, arglist, &t) || t.kind != LF_ARGLIST) {
        if (arglist) sb_printf(out, "<arglist 0x%X>", arglist);
        return;
    }
    pdb_cur c = {t.data, t.data + t.len, 0};
    uint32_t n = cur_u32(&c);
    for (uint32_t i = 0; i < n && !c.bad; i++) {
        uint32_t a = cur_u32(&c);
        if (i) sb_puts(out, ", ");
        if (a == 0)
            sb_puts(out, "...");
        else
            fmt_decl(p, a, "", out, depth + 1);
    }
}

void pdb_fmt_args(pdb_file *p, uint32_t arglist, sb *out) { fmt_args(p, arglist, out, 0); }

static int is_ptrlike(pdb_file *p, uint32_t ti)
{
    if (ti < 0x1000) return ((ti >> 8) & 0xf) != 0;
    pdb_type t;
    return pdb_type_get(p, ti, &t) && t.kind == LF_POINTER;
}

static int this_is_const(pdb_file *p, uint32_t thisti, int *is_volatile)
{
    pdb_type t;
    *is_volatile = 0;
    if (!pdb_type_get(p, thisti, &t) || t.kind != LF_POINTER) return 0;
    pdb_type m;
    if (!pdb_type_get(p, pdb_u32(t.data), &m) || m.kind != LF_MODIFIER) return 0;
    uint16_t a = pdb_u16(m.data + 4);
    *is_volatile = (a & 2) != 0;
    return (a & 1) != 0;
}

static void fmt_decl(pdb_file *p, uint32_t ti, const char *inner, sb *out, int depth)
{
    if (depth > 48) {
        sb_puts(out, "<too deep>");
        return;
    }
    if (ti < 0x1000) {
        const char *b = prim_base(ti);
        char tmp[32];
        if (!b) {
            snprintf(tmp, sizeof tmp, "<prim 0x%X>", ti & 0xff);
            b = tmp;
        }
        if ((ti >> 8) & 0xf) {
            sb ni = {0};
            sb_putc(&ni, '*');
            if (inner[0] && ident_char(inner[0])) sb_putc(&ni, ' ');
            sb_puts(&ni, inner);
            join(out, b, sb_str(&ni));
            sb_free(&ni);
        } else {
            join(out, b, inner);
        }
        return;
    }
    pdb_type t;
    if (!pdb_type_get(p, ti, &t)) {
        char tmp[40];
        snprintf(tmp, sizeof tmp, "<bad type 0x%X>", ti);
        join(out, tmp, inner);
        return;
    }
    pdb_cur c = {t.data, t.data + t.len, 0};
    switch (t.kind) {
    case LF_MODIFIER: {
        uint32_t u = cur_u32(&c);
        uint16_t a = cur_u16(&c);
        char q[48] = "";
        if (a & 1) strcat(q, "const");
        if (a & 2) strcat(q, q[0] ? " volatile" : "volatile");
        if (a & 4) strcat(q, q[0] ? " __unaligned" : "__unaligned");
        if (is_ptrlike(p, u)) {
            sb ni = {0};
            sb_puts(&ni, q);
            if (inner[0] && q[0]) {
                if (ident_char(inner[0])) sb_putc(&ni, ' ');
            }
            sb_puts(&ni, inner);
            fmt_decl(p, u, sb_str(&ni), out, depth + 1);
            sb_free(&ni);
        } else {
            if (q[0]) {
                sb_puts(out, q);
                sb_putc(out, ' ');
            }
            fmt_decl(p, u, inner, out, depth + 1);
        }
        return;
    }
    case LF_POINTER: {
        uint32_t u = cur_u32(&c);
        uint32_t attr = cur_u32(&c);
        uint32_t mode = (attr >> 5) & 7;
        sb ptr = {0};
        if (mode == 1)
            sb_putc(&ptr, '&');
        else if (mode == 4)
            sb_puts(&ptr, "&&");
        else if (mode == 2 || mode == 3) {
            uint32_t cls = cur_u32(&c);
            fmt_decl(p, cls, "", &ptr, depth + 1);
            sb_puts(&ptr, "::*");
        } else
            sb_putc(&ptr, '*');
        if (attr & (1u << 10)) sb_puts(&ptr, " const");
        if (attr & (1u << 9)) sb_puts(&ptr, " volatile");
        if (attr & (1u << 11)) sb_puts(&ptr, " __unaligned");
        if (attr & (1u << 12)) sb_puts(&ptr, " __restrict");
        int qual = ptr.p && ptr.p[ptr.n - 1] != '*' && ptr.p[ptr.n - 1] != '&';
        pdb_type pt;
        int paren = pdb_type_get(p, u, &pt) &&
                    (pt.kind == LF_PROCEDURE || pt.kind == LF_MFUNCTION || pt.kind == LF_ARRAY || pt.kind == LF_ARRAY_ST);
        sb ni = {0};
        if (paren) {
            sb_putc(&ni, '(');
            sb_puts(&ni, sb_str(&ptr));
            if (qual && inner[0]) sb_putc(&ni, ' ');
            sb_puts(&ni, inner);
            sb_putc(&ni, ')');
        } else {
            sb_puts(&ni, sb_str(&ptr));
            if (inner[0] && ident_char(inner[0])) sb_putc(&ni, ' ');
            sb_puts(&ni, inner);
        }
        fmt_decl(p, u, sb_str(&ni), out, depth + 1);
        sb_free(&ni);
        sb_free(&ptr);
        return;
    }
    case LF_ARRAY: case LF_ARRAY_ST: {
        uint32_t e = cur_u32(&c);
        cur_u32(&c);
        uint64_t sz = cur_numeric(&c, NULL);
        uint64_t es = pdb_type_size(p, e);
        sb ni = {0};
        sb_puts(&ni, inner);
        if (es && sz % es == 0)
            sb_printf(&ni, "[%llu]", (unsigned long long)(sz / es));
        else if (sz == 0)
            sb_puts(&ni, "[]");
        else
            sb_printf(&ni, "[/* 0x%llX bytes */]", (unsigned long long)sz);
        fmt_decl(p, e, sb_str(&ni), out, depth + 1);
        sb_free(&ni);
        return;
    }
    case LF_PROCEDURE: {
        uint32_t rv = cur_u32(&c);
        cur_u8(&c);
        cur_u8(&c);
        cur_u16(&c);
        uint32_t al = cur_u32(&c);
        sb ni = {0};
        sb_puts(&ni, inner);
        sb_putc(&ni, '(');
        fmt_args(p, al, &ni, depth);
        sb_putc(&ni, ')');
        fmt_decl(p, rv, sb_str(&ni), out, depth + 1);
        sb_free(&ni);
        return;
    }
    case LF_MFUNCTION: {
        uint32_t rv = cur_u32(&c);
        cur_u32(&c);
        uint32_t th = cur_u32(&c);
        cur_u8(&c);
        cur_u8(&c);
        cur_u16(&c);
        uint32_t al = cur_u32(&c);
        sb ni = {0};
        sb_puts(&ni, inner);
        sb_putc(&ni, '(');
        fmt_args(p, al, &ni, depth);
        sb_putc(&ni, ')');
        int vol;
        if (this_is_const(p, th, &vol)) sb_puts(&ni, " const");
        if (vol) sb_puts(&ni, " volatile");
        fmt_decl(p, rv, sb_str(&ni), out, depth + 1);
        sb_free(&ni);
        return;
    }
    case LF_BITFIELD: {
        uint32_t u = cur_u32(&c);
        uint8_t len = cur_u8(&c);
        fmt_decl(p, u, inner, out, depth + 1);
        sb_printf(out, " : %u", len);
        return;
    }
    case LF_CLASS: case LF_STRUCTURE: case LF_INTERFACE: case LF_UNION: case LF_ENUM:
    case LF_CLASS_ST: case LF_STRUCTURE_ST: case LF_UNION_ST: case LF_ENUM_ST: {
        pdb_udt u;
        pdb_udt_read(p, ti, &u);
        join(out, u.name, inner);
        pdb_udt_free(&u);
        return;
    }
    case LF_VTSHAPE: {
        char tmp[40];
        snprintf(tmp, sizeof tmp, "<vtshape %u>", cur_u16(&c));
        join(out, tmp, inner);
        return;
    }
    default: {
        char tmp[40];
        snprintf(tmp, sizeof tmp, "<unknown leaf 0x%04X>", t.kind);
        join(out, tmp, inner);
        return;
    }
    }
}

void pdb_fmt_decl(pdb_file *p, uint32_t ti, const char *inner, sb *out) { fmt_decl(p, ti, inner, out, 0); }

void pdb_fmt_signature(pdb_file *p, uint32_t ti, const char *name, sb *out)
{
    pdb_type t;
    if (pdb_type_get(p, ti, &t) && t.kind == LF_MFUNCTION) {
        uint32_t th = pdb_u32(t.data + 8);
        if (th == 0) sb_puts(out, "static ");
    }
    fmt_decl(p, ti, name, out, 0);
}

uint32_t pdb_udt_by_name(pdb_file *p, const char *name) { return hash_find(p, name); }
