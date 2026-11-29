// coff.c -- see coff.h.
#include "coff.h"

#include <stdlib.h>
#include <string.h>

static uint16_t rd16(const uint8_t *p) { return (uint16_t)(p[0] | p[1] << 8); }
static uint32_t rd32(const uint8_t *p) { return (uint32_t)(p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24); }

static int cmp_reloc_va(const void *a, const void *b)
{
    uint32_t x = ((const CoffReloc *)a)->va, y = ((const CoffReloc *)b)->va;
    return x < y ? -1 : x > y;
}

bool coff_load(CoffObj *o, const char *path, char *err, size_t errsize)
{
    memset(o, 0, sizeof(*o));
    o->data = read_file(path, &o->size);
    if (!o->data) { snprintf(err, errsize, "cannot read %s", path); return false; }
    const uint8_t *d = o->data;
    if (o->size < 20) { snprintf(err, errsize, "%s: too small", path); return false; }
    uint16_t machine = rd16(d);
    if (machine != 0x14c) { snprintf(err, errsize, "%s: machine 0x%x is not i386 (bigobj?)", path, machine); return false; }
    o->nsec = rd16(d + 2);
    uint32_t symoff = rd32(d + 8);
    o->nsym = rd32(d + 12);
    uint16_t optsz = rd16(d + 16);
    if (symoff + (uint64_t)o->nsym * 18 > o->size) { snprintf(err, errsize, "%s: bad symbol table", path); return false; }
    const char *strtab = (const char *)d + symoff + o->nsym * 18;
    o->sec = xcalloc((size_t)o->nsec, sizeof(CoffSection));
    const uint8_t *sh = d + 20 + optsz;
    for (int i = 0; i < o->nsec; i++, sh += 40) {
        CoffSection *s = &o->sec[i];
        char nm[9] = {0};
        memcpy(nm, sh, 8);
        s->name = nm[0] == '/' ? xstrdup(strtab + atoi(nm + 1)) : xstrdup(nm);
        s->size = rd32(sh + 16);
        uint32_t raw = rd32(sh + 20), relp = rd32(sh + 24);
        s->nrel = rd16(sh + 32);
        s->flags = rd32(sh + 36);
        s->data = raw ? d + raw : NULL;
        if (s->nrel == 0xffff && (s->flags & 0x01000000)) { snprintf(err, errsize, "%s: extended relocations", path); return false; }
        s->rel = xcalloc(s->nrel, sizeof(CoffReloc));
        for (uint32_t k = 0; k < s->nrel; k++) {
            const uint8_t *r = d + relp + 10 * k;
            s->rel[k].va = rd32(r);
            s->rel[k].sym = rd32(r + 4);
            s->rel[k].type = rd16(r + 8);
        }
        if (s->nrel > 1) qsort(s->rel, s->nrel, sizeof(*s->rel), cmp_reloc_va);
    }
    o->sym = xcalloc(o->nsym, sizeof(CoffSym));
    for (uint32_t i = 0; i < o->nsym; i++) {
        const uint8_t *e = d + symoff + 18 * i;
        CoffSym *s = &o->sym[i];
        if (rd32(e) == 0) s->name = xstrdup(strtab + rd32(e + 4));
        else { char nm[9] = {0}; memcpy(nm, e, 8); s->name = xstrdup(nm); }
        s->value = rd32(e + 8);
        s->section = (int16_t)rd16(e + 12);
        s->type = rd16(e + 14);
        s->storage = e[16];
        s->naux = e[17];
        // A weak external (IMAGE_SYM_CLASS_WEAK_EXTERNAL) names its default in the aux record's TagIndex.
        s->weak_default = (s->storage == 105 && s->naux && rd32(e + 18) < o->nsym) ? (int64_t)rd32(e + 18) : -1;
        // A section definition's aux record carries the COMDAT selection.
        if (s->storage == 3 && s->naux && s->section > 0 && s->section <= o->nsec && s->value == 0) {
            const uint8_t *aux = e + 18;
            if (o->sec[s->section - 1].flags & 0x1000) o->sec[s->section - 1].comdat_sel = aux[14];
        }
        i += s->naux; // aux slots stay zeroed (name NULL)
    }
    return true;
}

void coff_free(CoffObj *o)
{
    for (int i = 0; i < o->nsec; i++) { free(o->sec[i].name); free(o->sec[i].rel); }
    for (uint32_t i = 0; i < o->nsym; i++) free(o->sym[i].name);
    free(o->sec);
    free(o->sym);
    free(o->data);
    memset(o, 0, sizeof(*o));
}

bool coff_sym_is_func(const CoffSym *s) { return ((s->type >> 4) & 3) == 2; }

int64_t coff_find(const CoffObj *o, const char *name)
{
    for (uint32_t i = 0; i < o->nsym; i++)
        if (o->sym[i].name && o->sym[i].section > 0 && !strcmp(o->sym[i].name, name)) return i;
    return -1;
}

const CoffReloc *coff_reloc_at(const CoffSection *s, uint32_t va)
{
    uint32_t i = coff_reloc_lower_bound(s, va);
    return i < s->nrel && s->rel[i].va == va ? &s->rel[i] : NULL;
}

uint32_t coff_reloc_lower_bound(const CoffSection *s, uint32_t va)
{
    uint32_t lo = 0, hi = s->nrel;
    while (lo < hi) {
        uint32_t mid = lo + (hi - lo) / 2;
        if (s->rel[mid].va < va) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

bool coff_sym_u32(const CoffObj *o, const char *name, uint32_t *out)
{
    int64_t i = coff_find(o, name);
    if (i < 0) return false;
    const CoffSym *y = &o->sym[i];
    if (y->section > o->nsec) return false;
    const CoffSection *s = &o->sec[y->section - 1];
    if (!s->data || (uint64_t)y->value + 4 > s->size) return false;
    *out = rd32(s->data + y->value);
    return true;
}
