// layout -- does a header lay a class out as the X360 PDB records it? Nothing is run.
//   layout <Class>... --include <header>[,<header>...] [--flags="..."] [--members] [--types] [--bases] [--no-nested]
// For each class (and its nested classes) the PDB gives sizeof, every data member's offset, the bases and the vfptr.
// Ours come from one VC8 compile of a probe unit that includes the headers (lib/probe.h): sizeof and offsetof
// constants read from the object, plus the object's own /Z7 debug types, which also give bitfield positions, the
// base list, the vtable's slot count and the members the PDB lacks.
// One line per class: "matches the X360 PDB" or "differs from the X360 PDB", with each difference under it. The X360
// build is evidence, not truth: a difference is a question for the PC bytes, not an error in the header.
// Exit 1 when a class differs, 2 when the headers do not compile.
#include "probe.h"
#include "pdb.h"

#include <windows.h>
#include <stdlib.h>
#include <string.h>

// ---- a class's layout, read from type records ----------------------------------------------------------------

typedef struct {
    char *name, *decl;
    uint32_t off;
    bool bitfield;
    uint8_t bit, width;
    bool paired;            // found on the other side
} LMember;

typedef struct {
    char *name;
    uint32_t off, size;
    bool is_virtual;
    bool has_first;         // its lowest data member (its own or inherited), offset relative to the base
    char *first;
    uint32_t first_off;
    bool paired;
} LBase;

typedef struct {
    char *name;
    bool found;
    uint32_t size;
    VEC(LMember) members;
    VEC(LBase) bases;
    StrVec nested;          // nested classes, structs and unions, by qualified name
    bool own_vfptr;         // the class introduces a vfptr (at +0)
    int vslots;             // slots of its primary vtable, -1 when it has none
    const char *keyword;    // "struct", "class" or "union" as recorded
} LClass;

// The type records whose bitfield positions are big-endian (the X360 PDB), or NULL.
static const pdb_file *big_endian_types;

static bool is_st_field(uint16_t k)
{
    return k == LF_MEMBER_ST || k == LF_STMEMBER_ST || k == LF_METHOD_ST || k == LF_NESTTYPE_ST ||
           k == LF_ONEMETHOD_ST || k == LF_NESTTYPEEX_ST || k == LF_ENUMERATE_ST || k == LF_FRIENDFCN_ST;
}

static void lclass_read(pdb_file *p, uint32_t ti, LClass *c);

static void lclass_free(LClass *c)
{
    for (size_t i = 0; i < c->members.len; i++) { free(c->members.data[i].name); free(c->members.data[i].decl); }
    for (size_t i = 0; i < c->bases.len; i++) { free(c->bases.data[i].name); free(c->bases.data[i].first); }
    for (size_t i = 0; i < c->nested.len; i++) free(c->nested.data[i]);
    VEC_FREE(c->members);
    VEC_FREE(c->bases);
    VEC_FREE(c->nested);
    free(c->name);
    memset(c, 0, sizeof(*c));
}

// The lowest data member of a class, its own or one inherited through a non-virtual base.
static bool first_member(pdb_file *p, uint32_t ti, int depth, char **name, uint32_t *off)
{
    if (depth > 16) return false;
    LClass c;
    lclass_read(p, ti, &c);
    bool have = false;
    for (size_t i = 0; i < c.members.len; i++) {
        const LMember *m = &c.members.data[i];
        if (m->bitfield || (have && m->off >= *off)) continue;
        free(have ? *name : NULL);
        *name = xstrdup(m->name);
        *off = m->off;
        have = true;
    }
    for (size_t i = 0; i < c.bases.len; i++) {
        const LBase *b = &c.bases.data[i];
        if (!b->has_first || (have && b->off + b->first_off >= *off)) continue;
        free(have ? *name : NULL);
        *name = xstrdup(b->first);
        *off = b->off + b->first_off;
        have = true;
    }
    lclass_free(&c);
    return have;
}

static void walk_fields(pdb_file *p, uint32_t fl, LClass *c, int depth)
{
    pdb_type t;
    if (depth > 64 || !pdb_type_get(p, fl, &t) || t.kind != LF_FIELDLIST) return;
    pdb_cur cur = {t.data, t.data + t.len, 0};
    sb tmp = {0};
    while (cur.p < cur.end && !cur.bad) {
        while (cur.p < cur.end && *cur.p >= 0xF0) cur.p++;
        if (cur.p + 2 > cur.end) break;
        uint16_t k = cur_u16(&cur);
        int st = is_st_field(k);
        switch (k) {
        case LF_BCLASS: case LF_VBCLASS: case LF_IVBCLASS: {
            cur_u16(&cur);
            uint32_t bt = cur_u32(&cur);
            LBase b = {0};
            if (k == LF_BCLASS) b.off = (uint32_t)cur_numeric(&cur, NULL);
            else {
                cur_u32(&cur);
                cur_numeric(&cur, NULL);
                cur_numeric(&cur, NULL);
                b.is_virtual = true;
            }
            if (k == LF_IVBCLASS) break;
            sb nm = {0};
            pdb_fmt_decl(p, bt, "", &nm);
            b.name = xstrdup(sb_str(&nm));
            sb_free(&nm);
            uint32_t def = pdb_resolve_fwd(p, bt);
            b.size = (uint32_t)pdb_type_size(p, def);
            if (!b.is_virtual) b.has_first = first_member(p, def, depth + 1, &b.first, &b.first_off);
            VEC_PUSH(c->bases, b);
            break;
        }
        case LF_INDEX: cur_u16(&cur); walk_fields(p, cur_u32(&cur), c, depth + 1); break;
        case LF_VFUNCTAB: cur_u16(&cur); cur_u32(&cur); c->own_vfptr = true; break;
        case LF_VFUNCOFF: cur_u16(&cur); cur_u32(&cur); cur_u32(&cur); break;
        case LF_MEMBER: case LF_MEMBER_ST: {
            cur_u16(&cur);
            uint32_t mt = cur_u32(&cur);
            LMember m = {0};
            m.off = (uint32_t)cur_numeric(&cur, NULL);
            const char *name = cur_name(&cur, st, &tmp);
            m.name = xstrdup(name);
            pdb_type bt;
            if (pdb_type_get(p, mt, &bt) && bt.kind == LF_BITFIELD) {
                m.bitfield = true;
                m.width = bt.data[4];
                m.bit = bt.data[5];
                // PowerPC allocates a storage unit's bitfields from its top bit, x86 from bit 0: renumber.
                uint32_t unit = 8 * (uint32_t)pdb_type_size(p, pdb_u32(bt.data));
                if (p == big_endian_types && unit >= (uint32_t)m.bit + m.width) m.bit = (uint8_t)(unit - m.bit - m.width);
            }
            sb d = {0};
            pdb_fmt_decl(p, mt, "", &d);
            m.decl = xstrdup(sb_str(&d));
            sb_free(&d);
            VEC_PUSH(c->members, m);
            break;
        }
        case LF_STMEMBER: case LF_STMEMBER_ST: case LF_FRIENDFCN: case LF_FRIENDFCN_ST:
            cur_u16(&cur); cur_u32(&cur); cur_name(&cur, st, &tmp);
            break;
        case LF_NESTTYPE: case LF_NESTTYPE_ST: case LF_NESTTYPEEX: case LF_NESTTYPEEX_ST: {
            cur_u16(&cur);
            uint32_t nt = cur_u32(&cur);
            const char *name = cur_name(&cur, st, &tmp);
            // A nested class is recorded under "<Outer>::<name>"; anything else is a nested typedef.
            pdb_udt u;
            if (!pdb_udt_read(p, nt, &u)) break;
            char *q = xsprintf("%s::%s", c->name, name);
            if (u.kind != LF_ENUM && !strcmp(u.name, q) && !strchr(name, '<') && !strstr(name, "__unnamed"))
                VEC_PUSH(c->nested, q);
            else free(q);
            pdb_udt_free(&u);
            break;
        }
        case LF_FRIENDCLS: cur_u16(&cur); cur_u32(&cur); break;
        case LF_ENUMERATE: case LF_ENUMERATE_ST:
            cur_u16(&cur); cur_numeric(&cur, NULL); cur_name(&cur, st, &tmp);
            break;
        case LF_ONEMETHOD: case LF_ONEMETHOD_ST: {
            uint16_t attr = cur_u16(&cur);
            cur_u32(&cur);
            unsigned mprop = (attr >> 2) & 7;
            if (mprop == 4 || mprop == 6) cur_u32(&cur); // an introducing virtual carries its vtable offset
            cur_name(&cur, st, &tmp);
            break;
        }
        case LF_METHOD: case LF_METHOD_ST: cur_u16(&cur); cur_u32(&cur); cur_name(&cur, st, &tmp); break;
        default: sb_free(&tmp); return; // an unknown leaf: the rest of the list cannot be walked
        }
    }
    sb_free(&tmp);
}

// Reads the class, struct or union at ti (a definition, or a forward reference to one).
static void lclass_read(pdb_file *p, uint32_t ti, LClass *c)
{
    memset(c, 0, sizeof(*c));
    c->vslots = -1;
    pdb_udt u;
    if (!pdb_udt_read(p, pdb_resolve_fwd(p, ti), &u)) return;
    c->name = xstrdup(u.name);
    if (u.kind != LF_ENUM && !(u.prop & PROP_FWDREF)) {
        c->found = true;
        c->keyword = u.kind == LF_UNION ? "union" : u.kind == LF_CLASS ? "class" : "struct";
        c->size = (uint32_t)u.size;
        pdb_type sh;
        if (u.vshape && pdb_type_get(p, u.vshape, &sh) && sh.kind == LF_VTSHAPE) c->vslots = pdb_u16(sh.data);
        walk_fields(p, u.field, c, 0);
    }
    pdb_udt_free(&u);
}

static void lclass_by_name(pdb_file *p, const char *name, LClass *c)
{
    uint32_t ti = pdb_udt_by_name(p, name);
    if (ti) lclass_read(p, ti, c);
    else {
        memset(c, 0, sizeof(*c));
        c->vslots = -1;
    }
    if (!c->name) c->name = xstrdup(name);
}

// ---- our object's debug types, read through the PDB library --------------------------------------------------

// A .debug$T section holds the same records as a PDB's TPI stream, after a 4-byte signature, with type indices
// from 0x1000 in record order.
static bool debug_types_open(const CoffObj *o, pdb_file *f)
{
    memset(f, 0, sizeof(*f));
    for (int i = 0; i < o->nsec; i++) {
        const CoffSection *s = &o->sec[i];
        if (strcmp(s->name, ".debug$T") || !s->data || s->size < 8) continue;
        uint32_t count = 0;
        for (uint32_t pos = 4; pos + 4 <= s->size;) {
            uint16_t len = pdb_u16(s->data + pos);
            if (len < 2 || pos + 2 + len > s->size) break;
            count++;
            pos += 2u + len;
        }
        if (!count) continue;
        f->tpi = s->data;
        f->tpi_size = s->size;
        f->ti_begin = 0x1000;
        f->ti_end = 0x1000 + count;
        f->ti_off = xmalloc((count + 1) * sizeof(*f->ti_off));
        uint32_t pos = 4;
        for (uint32_t k = 0; k < count; k++) {
            f->ti_off[k] = pos;
            pos += 2u + pdb_u16(s->data + pos);
        }
        return true;
    }
    return false;
}

static void debug_types_close(pdb_file *f)
{
    free(f->ti_off);
    free(f->udt_hash);
    memset(f, 0, sizeof(*f));
}

// ---- the comparison ------------------------------------------------------------------------------------------

typedef struct {
    LClass pdb, ours;
    int type;                   // probe indices
    int size_item;
    VEC(int) member_item;       // per pdb member, -1 for a bitfield
    VEC(int) base_type, base_size_item, base_first_item; // per pdb base, -1 when not probed
} Subject;

typedef VEC(Subject) SubjectVec;

typedef struct {
    bool members, types;
    int diffs, unchecked;       // per class, reset by compare()
    sb out;                     // the class's detail lines
} Report;

static void note(Report *r, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    sb_puts(&r->out, "    ");
    sb_vprintf(&r->out, fmt, ap);
    sb_putc(&r->out, '\n');
    va_end(ap);
}

static void diff(Report *r, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    sb_puts(&r->out, "    ");
    sb_vprintf(&r->out, fmt, ap);
    sb_putc(&r->out, '\n');
    va_end(ap);
    r->diffs++;
}

static LMember *find_member(LClass *c, const char *name)
{
    for (size_t i = 0; i < c->members.len; i++)
        if (!c->members.data[i].paired && !strcmp(c->members.data[i].name, name)) return &c->members.data[i];
    return NULL;
}

static LBase *find_base(LClass *c, const char *name)
{
    for (size_t i = 0; i < c->bases.len; i++)
        if (!c->bases.data[i].paired && !strcmp(c->bases.data[i].name, name)) return &c->bases.data[i];
    return NULL;
}

static void compare_members(Subject *s, const Probe *pr, Report *r)
{
    LClass *P = &s->pdb, *O = &s->ours;
    const char *cn = P->name;
    for (size_t i = 0; i < P->members.len; i++) {
        LMember *m = &P->members.data[i];
        LMember *o = O->found ? find_member(O, m->name) : NULL;
        if (o) o->paired = true;
        int item = s->member_item.data[i];
        const ProbeItem *it = item >= 0 ? &pr->items.data[item] : NULL;
        // Our offset: the offsetof constant, else the object's debug types (bitfields, default-private members).
        bool have = false;
        uint32_t ours = 0;
        if (it && it->status == PROBE_OK) { ours = it->value; have = true; }
        else if (o) { ours = o->off; have = true; }

        if (!have && ((it && it->status == PROBE_MISSING) || O->found))
            diff(r, "%s::%s not in header, PDB +0x%x", cn, m->name, m->off);
        else if (!have && it && it->status == PROBE_BITFIELD)
            diff(r, "%s::%s is a bitfield only in the header, PDB +0x%x", cn, m->name, m->off);
        else if (!have) {
            r->unchecked++;
            note(r, "%s::%s not checked: %s, PDB +0x%x", cn, m->name,
                 it ? probe_status_text(it->status) : "a bitfield, and the object has no debug types", m->off);
        } else if (o && m->bitfield && !o->bitfield)
            diff(r, "%s::%s ours +0x%x PDB +0x%x bit %u width %u (a bitfield only in the PDB)", cn, m->name, ours,
                 m->off, m->bit, m->width);
        else if (o && !m->bitfield && o->bitfield)
            diff(r, "%s::%s ours +0x%x bit %u width %u PDB +0x%x (a bitfield only in the header)", cn, m->name, ours,
                 o->bit, o->width, m->off);
        else if (m->bitfield && (ours != m->off || o->bit != m->bit || o->width != m->width))
            diff(r, "%s::%s ours +0x%x bit %u width %u PDB +0x%x bit %u width %u", cn, m->name, ours, o->bit, o->width,
                 m->off, m->bit, m->width);
        else if (!m->bitfield && ours != m->off) diff(r, "%s::%s ours +0x%x PDB +0x%x", cn, m->name, ours, m->off);
        else if (r->members && m->bitfield)
            note(r, "+0x%03x bit %u width %u  %s (%s)", m->off, m->bit, m->width, m->name, m->decl);
        else if (r->members) note(r, "+0x%03x  %s %s", m->off, m->decl, m->name);

        // The two sources of our offset must agree; when they do not, the tool is at fault, not the header.
        if (it && it->status == PROBE_OK && o && !o->bitfield && o->off != it->value)
            diff(r, "%s::%s: offsetof gives +0x%x, the object's debug types +0x%x (tool fault)", cn, m->name, it->value,
                 o->off);
        if (r->types && o && strcmp(o->decl, m->decl) != 0)
            note(r, "%s::%s type: ours %s, PDB %s", cn, m->name, o->decl, m->decl);
    }
    for (size_t i = 0; i < O->members.len; i++) {
        const LMember *o = &O->members.data[i];
        if (!o->paired) diff(r, "%s::%s ours +0x%x, not in the PDB", cn, o->name, o->off);
    }
}

static void compare_bases(Subject *s, const Probe *pr, Report *r)
{
    LClass *P = &s->pdb, *O = &s->ours;
    const char *cn = P->name;
    for (size_t i = 0; i < P->bases.len; i++) {
        LBase *b = &P->bases.data[i];
        LBase *o = O->found ? find_base(O, b->name) : NULL;
        if (o) o->paired = true;
        if (O->found && !o) { diff(r, "base %s of %s not in header, PDB +0x%x", b->name, cn, b->off); continue; }
        if (!o && pr->types.data[s->base_type.data[i]].status != PROBE_OK) {
            diff(r, "base %s of %s not defined by the headers, PDB +0x%x", b->name, cn, b->off);
            continue;
        }
        const ProbeItem *bs = &pr->items.data[s->base_size_item.data[i]];
        const ProbeItem *bf = s->base_first_item.data[i] >= 0 ? &pr->items.data[s->base_first_item.data[i]] : NULL;
        if (o && (o->off != b->off || o->is_virtual != b->is_virtual))
            diff(r, "base %s of %s ours +0x%x%s PDB +0x%x%s", b->name, cn, o->off, o->is_virtual ? " virtual" : "",
                 b->off, b->is_virtual ? " virtual" : "");
        if (bs->status == PROBE_OK && bs->value != b->size)
            diff(r, "sizeof(%s), base of %s, ours 0x%x PDB 0x%x", b->name, cn, bs->value, b->size);
        if (bf && bf->status == PROBE_OK && bf->value != b->off + b->first_off)
            diff(r, "%s::%s through %s ours +0x%x PDB +0x%x", b->name, b->first, cn, bf->value, b->off + b->first_off);
        else if (bf && bf->status == PROBE_MISSING)
            diff(r, "%s::%s through %s not in header, PDB +0x%x", b->name, b->first, cn, b->off + b->first_off);
        // What the PDB records for the base, and what we measured.
        sb *out = &r->out;
        sb_printf(out, "    base %s: PDB %s+0x%x size 0x%x", b->name, b->is_virtual ? "virtual " : "", b->off, b->size);
        if (b->has_first) sb_printf(out, ", first member %s at +0x%x", b->first, b->off + b->first_off);
        sb_puts(out, "; ours");
        if (o) sb_printf(out, " +0x%x", o->off);
        if (bs->status == PROBE_OK) sb_printf(out, " size 0x%x", bs->value);
        if (bf && bf->status == PROBE_OK) sb_printf(out, ", first member at +0x%x", bf->value);
        else if (bf) sb_printf(out, ", first member %s", probe_status_text(bf->status));
        sb_putc(out, '\n');
    }
    for (size_t i = 0; i < O->bases.len; i++) {
        const LBase *o = &O->bases.data[i];
        if (!o->paired) diff(r, "base %s of %s ours +0x%x, not in the PDB", o->name, cn, o->off);
    }
}

// Collects one class's differences and notes in r->out, and counts them.
static void compare(Subject *s, const Probe *pr, Report *r)
{
    LClass *P = &s->pdb, *O = &s->ours;
    const char *cn = P->name;
    r->diffs = r->unchecked = 0;
    sb_clear(&r->out);
    const ProbeItem *sz = &pr->items.data[s->size_item];
    if (sz->status == PROBE_OK && sz->value != P->size) diff(r, "sizeof(%s) ours 0x%x PDB 0x%x", cn, sz->value, P->size);
    compare_members(s, pr, r);
    compare_bases(s, pr, r);
    if (O->found && O->own_vfptr != P->own_vfptr)
        diff(r, "%s vfptr: ours %s, PDB %s", cn, O->own_vfptr ? "introduced at +0x0" : "none of its own",
             P->own_vfptr ? "introduced at +0x0" : "none of its own");
    if (O->found && O->vslots != P->vslots) {
        char a[16] = "none", b[16] = "none";
        if (O->vslots >= 0) snprintf(a, sizeof(a), "%d", O->vslots);
        if (P->vslots >= 0) snprintf(b, sizeof(b), "%d", P->vslots);
        diff(r, "%s vtable slots: ours %s PDB %s", cn, a, b);
    }
    if (P->vslots >= 0) {
        sb_printf(&r->out, "    vfptr: PDB %s, %d-slot vtable", P->own_vfptr ? "at +0x0 (introduced here)" : "inherited",
                  P->vslots);
        if (O->found && O->vslots >= 0)
            sb_printf(&r->out, "; ours %s, %d slots", O->own_vfptr ? "at +0x0" : "inherited", O->vslots);
        else if (O->found) sb_puts(&r->out, "; ours no vtable");
        sb_putc(&r->out, '\n');
    }
    // Not layout, but it reaches the bytes: class and struct decorate differently (?AV / ?AU, V / U).
    if (O->found && strcmp(O->keyword, P->keyword) != 0)
        note(r, "%s keyword: ours %s, PDB %s (decorated names differ)", cn, O->keyword, P->keyword);
}

// ---- main ----------------------------------------------------------------------------------------------------

static void usage(void)
{
    fprintf(stderr, "usage: layout <Class>... --include <header>[,<header>...] [--flags=\"...\"] [--members] [--types]\n"
                    "              [--bases] [--no-nested]\n");
    exit(2);
}

// A header path, relative to the current directory or to the checkout.
static char *resolve_header(const Project *p, const char *arg)
{
    char full[MAX_PATH];
    if (file_exists(arg) && GetFullPathNameA(arg, MAX_PATH, full, NULL)) return xstrdup(full);
    char *in_root = project_path(p, arg);
    if (file_exists(in_root)) return in_root;
    die("no header %s (looked in the current directory and in %s)", arg, p->root);
    return NULL;
}

static bool have_subject(const SubjectVec *v, const char *name)
{
    for (size_t i = 0; i < v->len; i++)
        if (!strcmp(v->data[i].pdb.name, name)) return true;
    return false;
}

int main(int argc, char **argv)
{
    set_tool_name("layout");
    StrVec names = {0}, headers = {0};
    const char *flags = NULL;
    Report rep = {0};
    bool nested = true, bases = false;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--include") && i + 1 < argc) {
            char *list = xstrdup(argv[++i]);
            for (char *t = strtok(list, ",;"); t; t = strtok(NULL, ",;")) VEC_PUSH(headers, xstrdup(trim(t)));
            free(list);
        } else if (starts_with(argv[i], "--flags=")) check_flags("--flags", flags = argv[i] + 8);
        else if (!strcmp(argv[i], "--members")) rep.members = true;
        else if (!strcmp(argv[i], "--types")) rep.types = true;
        else if (!strcmp(argv[i], "--bases")) bases = true;
        else if (!strcmp(argv[i], "--no-nested")) nested = false;
        else if (argv[i][0] == '-') usage();
        else VEC_PUSH(names, xstrdup(argv[i]));
    }
    if (!names.len || !headers.len) usage();
    Project p;
    project_load(&p);
    char *pdb_path = path_join(p.x360_dir, "Slayer_r.pdb");
    wchar_t wpdb[MAX_PATH];
    MultiByteToWideChar(CP_ACP, 0, pdb_path, -1, wpdb, MAX_PATH);
    pdb_file pdb;
    char err[512];
    if (pdb_open(&pdb, wpdb, err, sizeof(err))) die("%s: %s", pdb_path, err);
    if (pdb.machine == 0x1f2) big_endian_types = &pdb; // IMAGE_FILE_MACHINE_POWERPCBE

    // The classes asked for, then (breadth first) their nested classes and, with --bases, their bases.
    SubjectVec subjects = {0};
    int missing = 0;
    size_t asked = names.len;
    for (size_t i = 0; i < names.len; i++) {
        if (have_subject(&subjects, names.data[i])) continue;
        Subject s = {0};
        lclass_by_name(&pdb, names.data[i], &s.pdb);
        if (!s.pdb.found) {
            if (i < asked) {
                printf("%s: not a class, struct or union in the X360 PDB\n", names.data[i]);
                missing++;
            }
            lclass_free(&s.pdb);
            continue;
        }
        VEC_PUSH(subjects, s);
        for (size_t k = 0; nested && k < s.pdb.nested.len; k++) VEC_PUSH(names, xstrdup(s.pdb.nested.data[k]));
        for (size_t k = 0; bases && k < s.pdb.bases.len; k++) VEC_PUSH(names, xstrdup(s.pdb.bases.data[k].name));
    }
    if (!subjects.len) return 1;

    Probe pr = {0};
    pr.debug_types = true;
    for (size_t i = 0; i < headers.len; i++) {
        char *h = resolve_header(&p, headers.data[i]);
        probe_add_header(&pr, h);
        free(h);
    }
    for (size_t i = 0; i < subjects.len; i++) {
        Subject *s = &subjects.data[i];
        s->type = probe_add_type(&pr, s->pdb.name);
        s->size_item = probe_add_sizeof(&pr, s->type);
        for (size_t k = 0; k < s->pdb.members.len; k++) {
            const LMember *m = &s->pdb.members.data[k];
            VEC_PUSH(s->member_item, m->bitfield ? -1 : probe_add_offset(&pr, s->type, -1, m->name));
        }
        for (size_t k = 0; k < s->pdb.bases.len; k++) {
            const LBase *b = &s->pdb.bases.data[k];
            int bt = probe_add_type(&pr, b->name);
            VEC_PUSH(s->base_type, bt);
            VEC_PUSH(s->base_size_item, probe_add_sizeof(&pr, bt));
            VEC_PUSH(s->base_first_item, b->has_first ? probe_add_offset(&pr, s->type, bt, b->first) : -1);
        }
    }
    char clean[64];
    size_t n = 0;
    for (const char *c = subjects.data[0].pdb.name; *c && n < sizeof(clean) - 1; c++)
        clean[n++] = (*c >= '0' && *c <= '9') || (*c >= 'A' && *c <= 'Z') || (*c >= 'a' && *c <= 'z') ? *c : '_';
    clean[n] = 0;
    // The probe is written and compiled in this run's own folder, so that two layout runs on one class do not
    // collide; the unit, its object and its log are then moved to build\layout.
    char *bdir = project_path(&p, "build\\layout"), *pname = xsprintf("probe_%s", clean);
    bool built = probe_run(&pr, &p, run_dir(bdir), pname, flags);
    char *log = built ? NULL : (char *)read_file(pr.log_path, &n);
    probe_publish(&pr, bdir);
    if (!built) {
        printf("COMPILE-ERROR: the headers do not compile in the probe unit %s (log %s)\n", pr.src_path, pr.log_path);
        if (log) { printf("%.*s\n", (int)(n > 6000 ? 6000 : n), log); free(log); }
        return 2;
    }

    pdb_file ours;
    bool have_types = debug_types_open(&pr.obj, &ours);
    int differ = 0, match = 0;
    for (size_t i = 0; i < subjects.len; i++) {
        Subject *s = &subjects.data[i];
        const ProbeType *t = &pr.types.data[s->type];
        if (t->status != PROBE_OK) {
            printf("%s: not defined by the headers (%s)\n", s->pdb.name, t->error ? t->error : "incomplete type");
            differ++;
            continue;
        }
        if (have_types) lclass_by_name(&ours, s->pdb.name, &s->ours);
        compare(s, &pr, &rep);
        rep.diffs ? differ++ : match++;
        printf("%s: %s the X360 PDB: sizeof 0x%x, %zu members, %zu bases", s->pdb.name,
               rep.diffs ? "differs from" : "matches", s->pdb.size, s->pdb.members.len, s->pdb.bases.len);
        if (rep.diffs) printf("; %d difference%s", rep.diffs, rep.diffs == 1 ? "" : "s");
        if (rep.unchecked) printf("; %d not checked", rep.unchecked);
        if (!s->ours.found) printf("; no debug types for it in the object");
        printf("\n%s", sb_str(&rep.out));
    }
    printf("classes %zu: match %d, differ %d%s; probe %s (%d compile%s)\n", subjects.len, match, differ,
           missing ? "; some are not in the PDB" : "", pr.src_path, pr.compiles, pr.compiles == 1 ? "" : "s");
    if (have_types) debug_types_close(&ours);
    return (differ || missing) ? 1 : 0;
}
