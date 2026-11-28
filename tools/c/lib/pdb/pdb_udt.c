/* C++ declarations of classes, structures, unions and enums from their TPI field lists. */
#include "pdb.h"

#include <stdio.h>
#include <string.h>

enum { MP_VANILLA = 0, MP_VIRTUAL = 1, MP_STATIC = 2, MP_FRIEND = 3, MP_INTRO = 4, MP_PURE = 5, MP_PUREINTRO = 6 };

static const char *access_name(uint16_t attr)
{
    switch (attr & 3) {
    case 1: return "private";
    case 2: return "protected";
    case 3: return "public";
    default: return NULL;
    }
}

/* The unqualified class name: after the last "::" outside template arguments. */
static const char *short_name(const char *name)
{
    const char *last = name;
    int depth = 0;
    for (const char *s = name; *s; s++) {
        if (*s == '<') depth++;
        else if (*s == '>') depth--;
        else if (depth == 0 && s[0] == ':' && s[1] == ':') last = s + 2;
    }
    return last;
}

static int short_name_eq(const char *shortn, const char *mname)
{
    /* a template class's constructor is named without the arguments */
    size_t n = strlen(mname);
    return strncmp(shortn, mname, n) == 0 && (shortn[n] == 0 || shortn[n] == '<');
}

static void put_num(sb *out, uint64_t v, int sg)
{
    if (sg && (int64_t)v < 0)
        sb_printf(out, "%lld", (long long)(int64_t)v);
    else if (v >= 0x10000)
        sb_printf(out, "0x%llX", (unsigned long long)v);
    else
        sb_printf(out, "%llu", (unsigned long long)v);
}

typedef struct udt_ctx {
    pdb_file *p;
    sb *out;
    const char *cls_short;
    uint16_t cur_access;
    int is_enum;
    uint32_t nfields;
    int nbases;
    sb tmp;
} udt_ctx;

static void set_access(udt_ctx *x, uint16_t attr)
{
    uint16_t a = attr & 3;
    if (!a || a == x->cur_access) return;
    x->cur_access = a;
    sb_printf(x->out, "  %s:\n", access_name(a));
}

/* "virtual void Name(int) const = 0; // ..." for one method */
static void method_decl(udt_ctx *x, uint16_t attr, uint32_t mti, uint32_t vboff, int has_vboff, const char *name)
{
    pdb_file *p = x->p;
    sb *out = x->out;
    unsigned mprop = (attr >> 2) & 7;
    set_access(x, attr);
    sb_puts(out, "    ");
    if (mprop == MP_VIRTUAL || mprop == MP_INTRO || mprop == MP_PURE || mprop == MP_PUREINTRO) sb_puts(out, "virtual ");
    if (mprop == MP_STATIC) sb_puts(out, "static ");
    if (mprop == MP_FRIEND) sb_puts(out, "friend ");

    pdb_type t;
    uint32_t thisadj = 0;
    if (pdb_type_get(p, mti, &t) && t.kind == LF_MFUNCTION) {
        pdb_cur c = {t.data, t.data + t.len, 0};
        uint32_t rv = cur_u32(&c);
        cur_u32(&c);
        uint32_t th = cur_u32(&c);
        cur_u8(&c);
        uint8_t fattr = cur_u8(&c);
        cur_u16(&c);
        uint32_t al = cur_u32(&c);
        thisadj = cur_u32(&c);
        int ctor = short_name_eq(x->cls_short, name) || (name[0] == '~' && short_name_eq(x->cls_short, name + 1));
        (void)fattr;
        sb inner = {0};
        sb_puts(&inner, name);
        sb_putc(&inner, '(');
        pdb_fmt_args(p, al, &inner);
        sb_putc(&inner, ')');
        if (th) {
            pdb_type pt, mt;
            if (pdb_type_get(p, th, &pt) && pt.kind == LF_POINTER && pdb_type_get(p, pdb_u32(pt.data), &mt) &&
                mt.kind == LF_MODIFIER) {
                uint16_t a = pdb_u16(mt.data + 4);
                if (a & 1) sb_puts(&inner, " const");
                if (a & 2) sb_puts(&inner, " volatile");
            }
        } else if (mprop != MP_STATIC) {
            sb_puts(&inner, " /* no this */");
        }
        if (ctor)
            sb_puts(out, sb_str(&inner));
        else
            pdb_fmt_decl(p, rv, sb_str(&inner), out);
        sb_free(&inner);
    } else {
        sb_puts(out, name);
        sb_printf(out, " /* type 0x%X */", mti);
    }
    if (mprop == MP_PURE || mprop == MP_PUREINTRO) sb_puts(out, " = 0");
    sb_putc(out, ';');
    int cm = 0;
#define NOTE(...) do { sb_puts(out, cm++ ? ", " : " // "); sb_printf(out, __VA_ARGS__); } while (0)
    if (has_vboff) NOTE("vtbl +0x%X slot %u", vboff, vboff / 4);
    else if (mprop == MP_VIRTUAL || mprop == MP_PURE) NOTE("override");
    if (thisadj) NOTE("this adjust 0x%X", thisadj);
    if (attr & 0x100) NOTE("compiler-generated");
    if (attr & 0x20) NOTE("pseudo");
    if (attr & 0x200) NOTE("sealed");
#undef NOTE
    sb_putc(out, '\n');
}

static int is_st_field(uint16_t k)
{
    return k == LF_MEMBER_ST || k == LF_STMEMBER_ST || k == LF_METHOD_ST || k == LF_NESTTYPE_ST ||
           k == LF_ONEMETHOD_ST || k == LF_NESTTYPEEX_ST || k == LF_ENUMERATE_ST || k == LF_FRIENDFCN_ST;
}

/* Walks one field list (and its LF_INDEX continuations). pass 0 prints the bases into `out`,
 * pass 1 prints the body. */
static void walk_fields(udt_ctx *x, uint32_t fl, int pass, int depth)
{
    pdb_file *p = x->p;
    sb *out = x->out;
    pdb_type t;
    if (depth > 64 || !pdb_type_get(p, fl, &t)) return;
    if (t.kind != LF_FIELDLIST) {
        if (pass == 1) sb_printf(out, "    /* field list 0x%X is %s 0x%04X */\n", fl, "leaf", t.kind);
        return;
    }
    pdb_cur c = {t.data, t.data + t.len, 0};
    while (c.p < c.end && !c.bad) {
        while (c.p < c.end && *c.p >= 0xF0) c.p++;
        if (c.p + 2 > c.end) break;
        uint16_t k = cur_u16(&c);
        int st = is_st_field(k);
        x->nfields++;
        switch (k) {
        case LF_BCLASS: {
            uint16_t attr = cur_u16(&c);
            uint32_t bt = cur_u32(&c);
            uint64_t off = cur_numeric(&c, NULL);
            if (pass == 0) {
                sb_puts(out, x->nbases++ ? ", " : " : ");
                const char *a = access_name(attr);
                if (a) sb_printf(out, "%s ", a);
                pdb_fmt_decl(p, bt, "", out);
                sb_printf(out, " /* +0x%llX */", (unsigned long long)off);
            }
            break;
        }
        case LF_VBCLASS: case LF_IVBCLASS: {
            uint16_t attr = cur_u16(&c);
            uint32_t bt = cur_u32(&c);
            uint32_t vbp = cur_u32(&c);
            uint64_t vbpoff = cur_numeric(&c, NULL);
            uint64_t vbind = cur_numeric(&c, NULL);
            if (pass == 0 && k == LF_VBCLASS) {
                sb_puts(out, x->nbases++ ? ", " : " : ");
                const char *a = access_name(attr);
                sb_printf(out, "virtual %s ", a ? a : "");
                pdb_fmt_decl(p, bt, "", out);
                sb_printf(out, " /* vbptr +0x%llX, vbtable index %llu */", (unsigned long long)vbpoff,
                          (unsigned long long)vbind);
            } else if (pass == 1 && k == LF_IVBCLASS) {
                sb_puts(out, "    // indirect virtual base ");
                pdb_fmt_decl(p, bt, "", out);
                sb_printf(out, " (vbptr +0x%llX, vbtable index %llu)\n", (unsigned long long)vbpoff,
                          (unsigned long long)vbind);
            }
            (void)vbp;
            break;
        }
        case LF_INDEX: {
            cur_u16(&c);
            uint32_t next = cur_u32(&c);
            walk_fields(x, next, pass, depth + 1);
            break;
        }
        case LF_VFUNCTAB: {
            cur_u16(&c);
            uint32_t vt = cur_u32(&c);
            if (pass == 1) {
                pdb_type pt, sh;
                unsigned slots = 0;
                if (pdb_type_get(p, vt, &pt) && pt.kind == LF_POINTER && pdb_type_get(p, pdb_u32(pt.data), &sh) &&
                    sh.kind == LF_VTSHAPE)
                    slots = pdb_u16(sh.data);
                sb_printf(out, "    /* +0x000 */ // vfptr, %u-slot vtable\n", slots);
            }
            break;
        }
        case LF_VFUNCOFF: {
            cur_u16(&c);
            uint32_t vt = cur_u32(&c);
            uint32_t off = cur_u32(&c);
            if (pass == 1) sb_printf(out, "    /* +0x%03X */ // vfptr (type 0x%X)\n", off, vt);
            break;
        }
        case LF_MEMBER: case LF_MEMBER_ST: {
            uint16_t attr = cur_u16(&c);
            uint32_t mt = cur_u32(&c);
            uint64_t off = cur_numeric(&c, NULL);
            const char *name = cur_name(&c, st, &x->tmp);
            if (pass == 1) {
                set_access(x, attr);
                pdb_type bt;
                if (pdb_type_get(p, mt, &bt) && bt.kind == LF_BITFIELD)
                    sb_printf(out, "    /* +0x%03llX bit %u */ ", (unsigned long long)off, bt.data[5]);
                else
                    sb_printf(out, "    /* +0x%03llX */ ", (unsigned long long)off);
                pdb_fmt_decl(p, mt, name, out);
                sb_puts(out, ";\n");
            }
            break;
        }
        case LF_STMEMBER: case LF_STMEMBER_ST: {
            uint16_t attr = cur_u16(&c);
            uint32_t mt = cur_u32(&c);
            const char *name = cur_name(&c, st, &x->tmp);
            if (pass == 1) {
                set_access(x, attr);
                sb_puts(out, "    static ");
                pdb_fmt_decl(p, mt, name, out);
                sb_puts(out, ";\n");
            }
            break;
        }
        case LF_ONEMETHOD: case LF_ONEMETHOD_ST: {
            uint16_t attr = cur_u16(&c);
            uint32_t mt = cur_u32(&c);
            unsigned mprop = (attr >> 2) & 7;
            uint32_t vbo = 0;
            int has = mprop == MP_INTRO || mprop == MP_PUREINTRO;
            if (has) vbo = cur_u32(&c);
            const char *name = cur_name(&c, st, &x->tmp);
            if (pass == 1) method_decl(x, attr, mt, vbo, has, name);
            break;
        }
        case LF_METHOD: case LF_METHOD_ST: {
            uint16_t count = cur_u16(&c);
            uint32_t ml = cur_u32(&c);
            const char *name = cur_name(&c, st, &x->tmp);
            if (pass != 1) break;
            sb nm = {0};
            sb_set(&nm, name);
            pdb_type lt;
            if (!pdb_type_get(p, ml, &lt) || lt.kind != LF_METHODLIST) {
                sb_printf(out, "    // %s: %u overloads, method list 0x%X missing\n", sb_str(&nm), count, ml);
                sb_free(&nm);
                break;
            }
            pdb_cur mc = {lt.data, lt.data + lt.len, 0};
            for (unsigned i = 0; i < count && mc.p < mc.end && !mc.bad; i++) {
                uint16_t attr = cur_u16(&mc);
                cur_u16(&mc);
                uint32_t mt = cur_u32(&mc);
                unsigned mprop = (attr >> 2) & 7;
                uint32_t vbo = 0;
                int has = mprop == MP_INTRO || mprop == MP_PUREINTRO;
                if (has) vbo = cur_u32(&mc);
                method_decl(x, attr, mt, vbo, has, sb_str(&nm));
            }
            sb_free(&nm);
            break;
        }
        case LF_NESTTYPE: case LF_NESTTYPE_ST: case LF_NESTTYPEEX: case LF_NESTTYPEEX_ST: {
            uint16_t attr = cur_u16(&c);
            uint32_t nt = cur_u32(&c);
            const char *name = cur_name(&c, st, &x->tmp);
            if (pass != 1) break;
            if (k == LF_NESTTYPEEX || k == LF_NESTTYPEEX_ST) set_access(x, attr);
            pdb_udt u;
            if (pdb_udt_read(p, nt, &u)) {
                const char *kw = u.kind == LF_ENUM ? "enum" : u.kind == LF_UNION ? "union" :
                                 u.kind == LF_STRUCTURE ? "struct" : u.kind == LF_INTERFACE ? "__interface" : "class";
                size_t nl = strlen(name), ul = strlen(u.name);
                int nested = ul > nl + 2 && strcmp(u.name + ul - nl, name) == 0 && u.name[ul - nl - 1] == ':';
                if (nested)
                    sb_printf(out, "    %s %s; // nested %s\n", kw, name, u.name);
                else {
                    sb_puts(out, "    typedef ");
                    pdb_fmt_decl(p, nt, name, out);
                    sb_puts(out, "; // nested typedef\n");
                }
                pdb_udt_free(&u);
            } else {
                sb_puts(out, "    typedef ");
                pdb_fmt_decl(p, nt, name, out);
                sb_puts(out, "; // nested typedef\n");
            }
            break;
        }
        case LF_FRIENDCLS: {
            cur_u16(&c);
            uint32_t ft = cur_u32(&c);
            if (pass == 1) {
                sb_puts(out, "    friend ");
                pdb_udt u;
                if (pdb_udt_read(p, ft, &u)) {
                    sb_puts(out, u.kind == LF_STRUCTURE ? "struct " : u.kind == LF_UNION ? "union " : "class ");
                    pdb_udt_free(&u);
                }
                pdb_fmt_decl(p, ft, "", out);
                sb_puts(out, ";\n");
            }
            break;
        }
        case LF_FRIENDFCN: case LF_FRIENDFCN_ST: {
            cur_u16(&c);
            uint32_t ft = cur_u32(&c);
            const char *name = cur_name(&c, st, &x->tmp);
            if (pass == 1) {
                sb_puts(out, "    friend ");
                pdb_fmt_decl(p, ft, name, out);
                sb_puts(out, ";\n");
            }
            break;
        }
        case LF_ENUMERATE: case LF_ENUMERATE_ST: {
            cur_u16(&c);
            int sg;
            uint64_t v = cur_numeric(&c, &sg);
            const char *name = cur_name(&c, st, &x->tmp);
            if (pass == 1) {
                sb_printf(out, "    %s = ", name);
                put_num(out, v, sg);
                sb_puts(out, ",\n");
            }
            break;
        }
        default:
            if (pass == 1) sb_printf(out, "    /* <unknown leaf 0x%04X>; rest of field list skipped */\n", k);
            return;
        }
    }
    if (c.bad && pass == 1) sb_puts(out, "    /* field list truncated */\n");
}

void pdb_print_udt(pdb_file *p, uint32_t ti, sb *out)
{
    pdb_udt u;
    if (!pdb_udt_read(p, ti, &u)) {
        sb_printf(out, "// type 0x%X is not a class, struct, union or enum\n", ti);
        return;
    }
    pdb_type t;
    pdb_type_get(p, ti, &t);
    udt_ctx x = {0};
    x.p = p;
    x.out = out;
    x.cls_short = short_name(u.name);

    const char *kn = pdb_leaf_name(t.kind);
    sb_printf(out, "// %s 0x%X", kn ? kn : "?", ti);
    if (u.kind == LF_ENUM) {
        sb_puts(out, ", underlying ");
        pdb_fmt_decl(p, u.utype, "", out);
        sb_printf(out, ", size 0x%llX", (unsigned long long)pdb_type_size(p, ti));
    } else {
        sb_printf(out, ", size 0x%llX (%llu)", (unsigned long long)u.size, (unsigned long long)u.size);
    }
    sb_printf(out, ", %u members", u.count);
    if (u.unique) sb_printf(out, ", unique %s", u.unique);
    if (u.prop & PROP_PACKED) sb_puts(out, ", packed");
    if (u.prop & 0x8) sb_puts(out, ", nested");
    if (u.prop & PROP_SCOPED) sb_puts(out, ", scoped");
    if (u.prop & PROP_FWDREF) sb_puts(out, ", forward reference");
    if (u.vshape) {
        pdb_type sh;
        if (pdb_type_get(p, u.vshape, &sh) && sh.kind == LF_VTSHAPE) sb_printf(out, ", vtshape %u slots", pdb_u16(sh.data));
    }
    sb_putc(out, '\n');

    const char *kw = u.kind == LF_ENUM ? "enum" : u.kind == LF_UNION ? "union" : u.kind == LF_STRUCTURE ? "struct" :
                     u.kind == LF_INTERFACE ? "__interface" : "class";
    sb_printf(out, "%s %s", kw, u.name);
    if (u.prop & PROP_FWDREF) {
        sb_puts(out, ";\n");
        pdb_udt_free(&u);
        return;
    }
    x.cur_access = u.kind == LF_CLASS ? 1 : 3;
    if (u.kind != LF_ENUM) walk_fields(&x, u.field, 0, 0);
    sb_clear(&x.tmp);
    sb_puts(out, " {\n");
    x.nfields = 0;
    walk_fields(&x, u.field, 1, 0);
    sb_puts(out, "};\n");
    sb_free(&x.tmp);
    pdb_udt_free(&u);
}

/* ---- method lookup ---- */

typedef struct mfind {
    const char *name;
    uint32_t mti;
    int exact, by_name;
    uint16_t attr, name_attr;
    uint32_t vboff, name_vboff;
    sb tmp;
} mfind;

static void mfind_one(mfind *f, uint16_t attr, uint32_t mt, uint32_t vbo, const char *name)
{
    if (strcmp(name, f->name) != 0) return;
    if (mt == f->mti && !f->exact) {
        f->exact = 1;
        f->attr = attr;
        f->vboff = vbo;
    }
    f->by_name++;
    f->name_attr = attr;
    f->name_vboff = vbo;
}

static void mfind_walk(pdb_file *p, uint32_t fl, mfind *f, int depth)
{
    pdb_type t;
    if (depth > 64 || !pdb_type_get(p, fl, &t) || t.kind != LF_FIELDLIST) return;
    pdb_cur c = {t.data, t.data + t.len, 0};
    while (c.p < c.end && !c.bad) {
        while (c.p < c.end && *c.p >= 0xF0) c.p++;
        if (c.p + 2 > c.end) break;
        uint16_t k = cur_u16(&c);
        int st = is_st_field(k);
        switch (k) {
        case LF_BCLASS: cur_u16(&c); cur_u32(&c); cur_numeric(&c, NULL); break;
        case LF_VBCLASS: case LF_IVBCLASS:
            cur_u16(&c); cur_u32(&c); cur_u32(&c); cur_numeric(&c, NULL); cur_numeric(&c, NULL);
            break;
        case LF_INDEX: cur_u16(&c); mfind_walk(p, cur_u32(&c), f, depth + 1); break;
        case LF_VFUNCTAB: cur_u16(&c); cur_u32(&c); break;
        case LF_VFUNCOFF: cur_u16(&c); cur_u32(&c); cur_u32(&c); break;
        case LF_MEMBER: case LF_MEMBER_ST:
            cur_u16(&c); cur_u32(&c); cur_numeric(&c, NULL); cur_name(&c, st, &f->tmp);
            break;
        case LF_STMEMBER: case LF_STMEMBER_ST: case LF_NESTTYPE: case LF_NESTTYPE_ST: case LF_NESTTYPEEX:
        case LF_NESTTYPEEX_ST: case LF_FRIENDFCN: case LF_FRIENDFCN_ST:
            cur_u16(&c); cur_u32(&c); cur_name(&c, st, &f->tmp);
            break;
        case LF_FRIENDCLS: cur_u16(&c); cur_u32(&c); break;
        case LF_ENUMERATE: case LF_ENUMERATE_ST: cur_u16(&c); cur_numeric(&c, NULL); cur_name(&c, st, &f->tmp); break;
        case LF_ONEMETHOD: case LF_ONEMETHOD_ST: {
            uint16_t attr = cur_u16(&c);
            uint32_t mt = cur_u32(&c);
            unsigned mprop = (attr >> 2) & 7;
            uint32_t vbo = (mprop == MP_INTRO || mprop == MP_PUREINTRO) ? cur_u32(&c) : 0;
            mfind_one(f, attr, mt, vbo, cur_name(&c, st, &f->tmp));
            break;
        }
        case LF_METHOD: case LF_METHOD_ST: {
            uint16_t count = cur_u16(&c);
            uint32_t ml = cur_u32(&c);
            const char *name = cur_name(&c, st, &f->tmp);
            if (strcmp(name, f->name) != 0) break;
            pdb_type lt;
            if (!pdb_type_get(p, ml, &lt) || lt.kind != LF_METHODLIST) break;
            pdb_cur mc = {lt.data, lt.data + lt.len, 0};
            for (unsigned i = 0; i < count && mc.p < mc.end && !mc.bad; i++) {
                uint16_t attr = cur_u16(&mc);
                cur_u16(&mc);
                uint32_t mt = cur_u32(&mc);
                unsigned mprop = (attr >> 2) & 7;
                uint32_t vbo = (mprop == MP_INTRO || mprop == MP_PUREINTRO) ? cur_u32(&mc) : 0;
                mfind_one(f, attr, mt, vbo, f->name);
            }
            break;
        }
        default: return;
        }
    }
}

int pdb_method_attr(pdb_file *p, uint32_t cls, const char *name, uint32_t mti, uint16_t *attr, uint32_t *vboff)
{
    pdb_udt u;
    if (!pdb_udt_read(p, pdb_resolve_fwd(p, cls), &u)) return 0;
    mfind f = {0};
    f.name = name;
    f.mti = mti;
    if (!(u.prop & PROP_FWDREF)) mfind_walk(p, u.field, &f, 0);
    pdb_udt_free(&u);
    sb_free(&f.tmp);
    if (f.exact) {
        if (attr) *attr = f.attr;
        if (vboff) *vboff = f.vboff;
        return 1;
    }
    if (f.by_name == 1) {
        if (attr) *attr = f.name_attr;
        if (vboff) *vboff = f.name_vboff;
        return 1;
    }
    return 0;
}
