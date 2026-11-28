// compare.c -- see compare.h.
#include "compare.h"

#include <stdlib.h>
#include <string.h>

static uint32_t rd32(const uint8_t *p) { return (uint32_t)(p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24); }
static void wr32(uint8_t *p, uint32_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24); }

const char *cmp_status_name(CmpStatus s)
{
    switch (s) {
    case CMP_MATCH: return "MATCH";
    case CMP_DIFF: return "DIFF";
    case CMP_MISSING: return "MISSING";
    default: return "ERROR";
    }
}

void func_result_free(FuncResult *r) { free(r->expected); r->expected = NULL; }

double func_result_score(const FuncResult *r)
{
    if (r->status == CMP_MATCH) return 100.0;
    uint32_t m = r->len > r->retail_len ? r->len : r->retail_len;
    return m ? 100.0 * r->equal_bytes / m : 0.0;
}

static void note(FuncResult *r, const char *msg)
{
    size_t n = strlen(r->note);
    if (n + strlen(msg) + 3 < sizeof(r->note)) snprintf(r->note + n, sizeof(r->note) - n, "%s%s", n ? "; " : "", msg);
}

// End of a function inside its section: the next symbol that starts code (a function, or any external), else the
// section's end.
static uint32_t func_end(const CoffObj *o, int sec, uint32_t start)
{
    uint32_t end = o->sec[sec - 1].size;
    for (uint32_t i = 0; i < o->nsym; i++) {
        const CoffSym *s = &o->sym[i];
        if (!s->name || s->section != sec || s->value <= start || s->value >= end) continue;
        if (s->name[0] == '$') continue; // $LN labels, $SG strings
        if (coff_sym_is_func(s) || s->storage == 2) end = s->value;
    }
    return end;
}

static bool sec_is_code(const CoffSection *s) { return (s->flags & 0x20) != 0; }

void compare_function(const CoffObj *o, const PeImage *pe, const MapFile *map, uint32_t va, FuncResult *r)
{
    memset(r, 0, sizeof(*r));
    r->va = va;
    r->first_diff = -1;
    int64_t mi = map_find_va(map, va);
    if (mi < 0) { r->status = CMP_ERROR; snprintf(r->note, sizeof(r->note), "no map symbol at 0x%08x", va); return; }
    int64_t si = -1;
    for (size_t k = (size_t)mi; k < map->nsym && map->sym[k].va == va; k++) {
        si = coff_find(o, map->sym[k].name);
        if (si >= 0 && sec_is_code(&o->sec[o->sym[si].section - 1])) { r->name = map->sym[k].name; break; }
        si = -1;
    }
    if (si < 0) {
        r->status = CMP_MISSING;
        r->name = map->sym[mi].name;
        snprintf(r->note, sizeof(r->note), "%s not defined by the object", map->sym[mi].name);
        return;
    }
    const CoffSym *fs = &o->sym[si];
    const CoffSection *sec = &o->sec[fs->section - 1];
    uint32_t start = fs->value, end = func_end(o, fs->section, start);
    if (!sec->data) { r->status = CMP_ERROR; note(r, "function in a section without data"); return; }
    while (end > start + 1 && sec->data[end - 1] == 0xcc) end--;
    r->len = end - start;
    // Retail extent: the map gap, padding stripped. Statics are not in the map, so this is an upper bound.
    uint32_t next = map_next_va(map, va);
    int64_t roff = pe_va_to_off(pe, va);
    if (roff < 0) { r->status = CMP_ERROR; note(r, "retail VA has no file bytes"); return; }
    const uint8_t *retail = pe->data + roff;
    uint32_t avail = (uint32_t)((int64_t)pe->size - roff);
    uint32_t gap = next > va ? next - va : r->len;
    if (gap > avail) gap = avail;
    r->retail_len = gap;
    while (r->retail_len > 1 && retail[r->retail_len - 1] == 0xcc) r->retail_len--;

    r->expected = xmalloc(r->len);
    memcpy(r->expected, sec->data + start, r->len);
    bool referent_bad = false;
    VEC(uint32_t) our_abs = {0};
    for (uint32_t k = 0; k < sec->nrel; k++) {
        const CoffReloc *rel = &sec->rel[k];
        if (rel->va < start || rel->va >= end) continue;
        uint32_t off = rel->va - start;
        if (off + 4 > r->len) { note(r, "relocation past the end"); referent_bad = true; continue; }
        uint32_t site = va + off;
        uint32_t addend = rd32(r->expected + off);
        const CoffSym *ts = &o->sym[rel->sym];
        if (rel->type != REL_I386_DIR32 && rel->type != REL_I386_REL32 && rel->type != REL_I386_DIR32NB) {
            char m[96];
            snprintf(m, sizeof(m), "relocation type 0x%x at +0x%x", rel->type, off);
            note(r, m);
            referent_bad = true;
            continue;
        }
        if (rel->type == REL_I386_DIR32) VEC_PUSH(our_abs, site);
        bool resolved = false;
        uint32_t target = 0;
        // 1. by name
        bool is_section_sym = ts->storage == 3 && ts->value == 0 && ts->section > 0 &&
                              !strcmp(ts->name, o->sec[ts->section - 1].name);
        if (!is_section_sym && ts->name && ts->name[0] != '$') {
            const MapSym *ms = map_find_name(map, ts->name);
            if (ms) {
                // Incremental linking: calls and function addresses go through the function's thunk.
                uint32_t thunk = pe_thunk_for(pe, ms->va);
                target = (thunk ? thunk : ms->va) + addend;
                resolved = true;
                r->by_name++;
            }
        }
        // 2. inside this function
        if (!resolved && ts->section == fs->section) {
            uint32_t tgt_off = ts->value + addend;
            if (tgt_off >= start && tgt_off < end) { target = va + (tgt_off - start); resolved = true; r->by_self++; }
        }
        if (resolved) {
            uint32_t v = rel->type == REL_I386_REL32 ? target - (site + 4)
                         : rel->type == REL_I386_DIR32NB ? target - pe->image_base : target;
            wr32(r->expected + off, v);
            continue;
        }
        // 3. by content: take the retail operand, check what it points at.
        if (ts->section <= 0) {
            char m[600];
            snprintf(m, sizeof(m), "unresolved external %s at +0x%x", ts->name ? ts->name : "?", off);
            note(r, m);
            referent_bad = true;
            continue;
        }
        if (off + 4 > avail) { referent_bad = true; continue; }
        uint32_t rv = rd32(retail + off);
        uint32_t rtarget = rel->type == REL_I386_REL32 ? site + 4 + rv
                           : rel->type == REL_I386_DIR32NB ? rv + pe->image_base : rv;
        const CoffSection *tsec = &o->sec[ts->section - 1];
        uint32_t our_off = ts->value + addend; // the address an operand points at is S + A for every type
        if (tsec->data && !sec_is_code(tsec) && our_off < tsec->size) {
            uint32_t n = tsec->size - our_off;
            if (n > 16) n = 16;
            int64_t toff = pe_va_to_off(pe, rtarget);
            if (toff < 0 || (size_t)toff + n > pe->size || memcmp(pe->data + toff, tsec->data + our_off, n)) {
                char m[160];
                snprintf(m, sizeof(m), "referent at +0x%x: retail 0x%08x does not hold our %s bytes", off, rtarget,
                         tsec->name);
                note(r, m);
                referent_bad = true;
            } else
                r->by_content++;
        } else
            r->unverified++;
        wr32(r->expected + off, rv);
    }
    // Absolute addresses: the retail base relocations inside our extent must be exactly our DIR32 sites.
    sort_u32(our_abs.data, our_abs.len);
    for (size_t k = 0; k < our_abs.len; k++)
        if (!pe_has_reloc(pe, our_abs.data[k])) {
            char m[96];
            snprintf(m, sizeof(m), "absolute address at +0x%x where retail has none", our_abs.data[k] - va);
            note(r, m);
            referent_bad = true;
        }
    for (uint32_t a = va; a + 4 <= va + r->len; a++)
        if (pe_has_reloc(pe, a) && !bsearch_u32(our_abs.data, our_abs.len, a)) {
            char m[96];
            snprintf(m, sizeof(m), "retail absolute address at +0x%x that ours lacks", a - va);
            note(r, m);
            referent_bad = true;
        }
    VEC_FREE(our_abs);

    uint32_t n = r->len < avail ? r->len : avail;
    for (uint32_t k = 0; k < n; k++) {
        if (r->expected[k] == retail[k]) r->equal_bytes++;
        else if (r->first_diff < 0) r->first_diff = k;
    }
    if (r->first_diff < 0 && n < r->len) r->first_diff = n;
    // What follows our end in retail must be alignment padding (or the next function).
    bool tail_ok = true;
    if (next && va + r->len > next) tail_ok = false;
    for (uint32_t a = va + r->len; tail_ok && (a & 15) && a < va + avail; a++)
        if (next && a >= next) break;
        else if (retail[a - va] != 0xcc) tail_ok = false;
    if (!tail_ok) note(r, "retail continues past our end (ours too short or too long)");
    r->status = (r->first_diff < 0 && tail_ok && !referent_bad) ? CMP_MATCH : CMP_DIFF;
}
