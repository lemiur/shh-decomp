// vtable.c -- see vtable.h.
#include "vtable.h"
#include "symbolpair.h"

#include <stdlib.h>
#include <string.h>

static uint32_t rd32(const uint8_t *p) { return (uint32_t)(p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24); }

bool vtable_is_symbol(const char *name) { return name && starts_with(name, "??_7") && strstr(name, "@@6B"); }

bool vtable_is_of_class(const char *name, const char *cls)
{
    if (!vtable_is_symbol(name)) return false;
    size_t n = strlen(cls);
    return !strncmp(name + 4, cls, n) && starts_with(name + 4 + n, "@@6B");
}

// The VA the map gives a symbol of ours; a weak external without a map entry is tried through its default.
static uint32_t map_va_of(const CoffObj *o, uint32_t sym, const MapFile *map, const char *owner)
{
    for (int hop = 0; hop < 4 && sym < o->nsym && o->sym[sym].name; hop++) {
        bool ambiguous;
        const MapSym *ms = map_find_coff_symbol(map, o, owner, sym, &ambiguous);
        if (ms) return ms->va;
        if (ambiguous || o->sym[sym].weak_default < 0) break;
        sym = (uint32_t)o->sym[sym].weak_default;
    }
    return 0;
}

void vtable_from_object(const CoffObj *o, uint32_t sym, const MapFile *map, const char *owner, Vtable *out)
{
    memset(out, 0, sizeof(*out));
    const CoffSym *y = &o->sym[sym];
    out->name = y->name;
    if (y->section <= 0 || y->section > o->nsec) return;
    const CoffSection *s = &o->sec[y->section - 1];
    // The table runs to the end of its COMDAT section, or to the next public symbol in it.
    uint32_t end = s->size;
    for (uint32_t i = 0; i < o->nsym; i++) {
        const CoffSym *t = &o->sym[i];
        if (t->name && t->section == y->section && t->storage == 2 && t->value > y->value && t->value < end)
            end = t->value;
    }
    for (uint32_t off = y->value; off + 4 <= end; off += 4) {
        const CoffReloc *r = coff_reloc_at(s, off);
        VtSlot slot = {0};
        if (r && r->sym < o->nsym) {
            slot.name = o->sym[r->sym].name;
            slot.target = map_va_of(o, r->sym, map, owner);
        }
        VEC_PUSH(out->slots, slot);
    }
    if (y->value >= 4) {
        const CoffReloc *r = coff_reloc_at(s, y->value - 4);
        if (r && r->sym < o->nsym && o->sym[r->sym].name && starts_with(o->sym[r->sym].name, "??_R4")) {
            const MapSym *ms = map_find_coff_symbol(map, o, owner, r->sym, NULL);
            out->rtti = ms ? ms->name : o->sym[r->sym].name;
        }
    }
}

void vtable_from_retail(const PeImage *pe, const MapFile *map, const MapSym *ms, Vtable *out)
{
    memset(out, 0, sizeof(*out));
    out->name = ms->name;
    out->va = ms->va;
    const PeSection *sec = pe_section_of(pe, ms->va);
    if (!sec) return;
    uint32_t limit = map_next_va(map, ms->va), sec_end = sec->va + sec->raw_size;
    if (!limit || limit > sec_end) limit = sec_end;
    for (uint32_t a = ms->va; a + 4 <= limit; a += 4) {
        int64_t off = pe_va_to_off(pe, a);
        if (off < 0 || !pe_has_reloc(pe, a)) break;
        VtSlot slot = {0};
        slot.raw = rd32(pe->data + off);
        if (!pe_is_code(pe, slot.raw)) break;
        uint32_t t = pe_thunk_target(pe, slot.raw);
        slot.target = t ? t : slot.raw;
        const MapSym *f = map_func_at(map, slot.target);
        if (!f) {
            int64_t i = map_find_va(map, slot.target);
            if (i >= 0) f = &map->sym[i];
        }
        slot.name = f ? f->name : NULL;
        VEC_PUSH(out->slots, slot);
    }
    int64_t off = pe_va_to_off(pe, ms->va - 4);
    if (off >= 0 && pe_has_reloc(pe, ms->va - 4)) {
        uint32_t loc = rd32(pe->data + off);
        for (int64_t i = map_find_va(map, loc); i >= 0 && (size_t)i < map->nsym && map->sym[i].va == loc; i++)
            if (starts_with(map->sym[i].name, "??_R4")) { out->rtti = map->sym[i].name; break; }
    }
}

void vtable_free(Vtable *v)
{
    VEC_FREE(v->slots);
    memset(v, 0, sizeof(*v));
}

bool vtable_slot_agrees(const Vtable *ours, const Vtable *retail, size_t k)
{
    if (k >= ours->slots.len || k >= retail->slots.len) return false;
    uint32_t a = ours->slots.data[k].target, b = retail->slots.data[k].target;
    // Our name resolves to the function; retail may store the function itself rather than its thunk.
    return a && (a == b || a == retail->slots.data[k].raw);
}

bool vtable_compare(const Vtable *ours, const Vtable *retail, VtDiff *d)
{
    memset(d, 0, sizeof(*d));
    d->count_differs = ours->slots.len != retail->slots.len;
    size_t n = ours->slots.len < retail->slots.len ? ours->slots.len : retail->slots.len;
    for (size_t k = 0; k < n; k++) d->slots_differ += !vtable_slot_agrees(ours, retail, k);
    d->rtti_differs = (ours->rtti != NULL) != (retail->rtti != NULL) ||
                      (ours->rtti && retail->rtti && strcmp(ours->rtti, retail->rtti) != 0);
    return !d->count_differs && !d->slots_differ && !d->rtti_differs;
}

void vtable_print_slots(FILE *f, const Vtable *ours, const Vtable *retail, const MapFile *map, bool only_diff)
{
    size_t n = ours->slots.len > retail->slots.len ? ours->slots.len : retail->slots.len;
    for (size_t k = 0; k < n; k++) {
        const VtSlot *a = k < ours->slots.len ? &ours->slots.data[k] : NULL;
        const VtSlot *b = k < retail->slots.len ? &retail->slots.data[k] : NULL;
        bool same = vtable_slot_agrees(ours, retail, k);
        if (same && only_diff) continue;
        fprintf(f, "    slot %3zu  %s  ", k, same ? "==" : "!=");
        if (same) {
            fprintf(f, "%s  %08x", a->name, a->target);
            // The same address under another name: say so, so the reader does not take it for a difference.
            if (b->name && strcmp(a->name, b->name) != 0 && !map_find_name(map, a->name))
                fprintf(f, "  (retail: %s)", b->name);
            fputc('\n', f);
            continue;
        }
        if (!a) fprintf(f, "ours (no slot)");
        else if (!a->name) fprintf(f, "ours (no relocation)");
        else if (!a->target) fprintf(f, "ours %s (not in the map)", a->name);
        else fprintf(f, "ours %s %08x", a->name, a->target);
        if (!b) fprintf(f, "  |  retail (no slot)\n");
        else fprintf(f, "  |  retail %s %08x\n", b->name ? b->name : "(unnamed)", b->target);
    }
}
