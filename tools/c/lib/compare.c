// compare.c -- see compare.h.
#include "compare.h"
#include "codegap.h"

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

void func_result_free(FuncResult *r)
{
    free(r->expected);
    r->expected = NULL;
    free(r->name_buf);
    r->name = r->name_buf = NULL;
}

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

// Compares the function at symbol index si with retail's bytes at va. r is initialised and names the function.
static void compare_at(const CoffObj *o, const PeImage *pe, const MapFile *map, const StaticClaims *statics,
                       uint32_t va, int64_t si, bool is_static, FuncResult *r)
{
    const CoffSym *fs = &o->sym[si];
    const CoffSection *sec = &o->sec[fs->section - 1];
    uint32_t start = fs->value, end = func_end(o, fs->section, start);
    if (!sec->data) { r->status = CMP_ERROR; note(r, "function in a section without data"); return; }
    while (end > start + 1 && sec->data[end - 1] == 0xcc) end--;
    r->len = end - start;
    // Retail extent: the map gap, padding stripped. Statics are not in the map, so this is an upper bound. A static
    // itself starts inside a gap: its extent is the function a sweep finds at the VA.
    uint32_t next = map_next_va(map, va);
    int64_t roff = pe_va_to_off(pe, va);
    if (roff < 0) { r->status = CMP_ERROR; note(r, "retail VA has no file bytes"); return; }
    const uint8_t *retail = pe->data + roff;
    uint32_t avail = (uint32_t)((int64_t)pe->size - roff);
    uint32_t gap = next > va ? next - va : r->len;
    if (gap > avail) gap = avail;
    r->retail_len = gap;
    while (r->retail_len > 1 && retail[r->retail_len - 1] == 0xcc) r->retail_len--;
    if (is_static) {
        bool sure;
        uint32_t ext = codegap_extent(pe, map, va, &sure);
        if (ext && ext <= avail) r->retail_len = ext;
    }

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
        // 1. by name: a file-static function that a marker of the unit places. Retail calls it directly; a thunk is
        // accepted when retail's operand goes through one.
        for (size_t c = 0; statics && c < statics->len && !resolved; c++) {
            if (statics->data[c].sym != rel->sym) continue;
            target = statics->data[c].va + addend;
            uint32_t thunk = pe_thunk_for(pe, statics->data[c].va);
            if (thunk && off + 4 <= avail) {
                uint32_t rv = rd32(retail + off);
                uint32_t rtarget = rel->type == REL_I386_REL32 ? site + 4 + rv
                                   : rel->type == REL_I386_DIR32NB ? rv + pe->image_base : rv;
                if (rtarget == thunk + addend) target = rtarget;
            }
            resolved = true;
            r->by_name++;
        }
        // 1. by name, through the map
        bool is_section_sym = ts->storage == 3 && ts->value == 0 && ts->section > 0 &&
                              !strcmp(ts->name, o->sec[ts->section - 1].name);
        if (!resolved && !is_section_sym && ts->name && ts->name[0] != '$') {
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

void compare_function(const CoffObj *o, const PeImage *pe, const MapFile *map, const StaticClaims *statics,
                      uint32_t va, FuncResult *r)
{
    memset(r, 0, sizeof(*r));
    r->va = va;
    r->first_diff = -1;
    int64_t mi = map_find_va(map, va);
    if (mi < 0) {
        r->status = CMP_ERROR;
        snprintf(r->note, sizeof(r->note), "no map symbol at 0x%08x (a file-static function takes a \"static <name>\" "
                 "marker)", va);
        return;
    }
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
    compare_at(o, pe, map, statics, va, si, false, r);
}

// ---- file-static functions -----------------------------------------------------------------------------------------

// The undecorated, qualified name of a decorated function name, for the simple cases a file-static function has:
// "?Permute@STD_UNIQUEID_MD4@@YAXPAKPBE@Z" -> "STD_UNIQUEID_MD4::Permute", and the C forms "_name", "_name@8",
// "@name@8" -> "name". An anonymous namespace ("?A0x...") is left out. Returns NULL for anything else (operators,
// templates, local scopes): those are named by their decorated name.
static char *undecorate_simple(const char *d)
{
    if (d[0] == '?') {
        if (d[1] == '?') return NULL;
        StrVec parts = {0};
        const char *q = d + 1;
        bool ok = true;
        for (;;) {
            const char *at = strchr(q, '@');
            if (!at) { ok = false; break; }
            if (at == q) break; // "@@": the end of the qualified name
            char *part = xstrndup(q, (size_t)(at - q));
            q = at + 1;
            if (part[0] == '?' && part[1] == 'A') { free(part); continue; } // anonymous namespace
            if (part[0] == '?' || part[0] == '$') { free(part); ok = false; break; }
            if (part[0] >= '0' && part[0] <= '9' && !part[1]) {
                // A back-reference to an earlier name ("?Foo@0@@...": Foo::Foo).
                size_t ref = (size_t)(part[0] - '0');
                free(part);
                if (ref >= parts.len) { ok = false; break; }
                part = xstrdup(parts.data[ref]);
            }
            VEC_PUSH(parts, part);
        }
        char *res = NULL;
        if (ok && parts.len) {
            size_t n = 1;
            for (size_t i = 0; i < parts.len; i++) n += strlen(parts.data[i]) + 2;
            res = xcalloc(n, 1);
            for (size_t i = parts.len; i-- > 0;) {
                strcat(res, parts.data[i]);
                if (i) strcat(res, "::");
            }
        }
        for (size_t i = 0; i < parts.len; i++) free(parts.data[i]);
        VEC_FREE(parts);
        return res;
    }
    if (d[0] == '_' || d[0] == '@') {
        const char *at = strrchr(d + 1, '@');
        bool sized = at && at[1];
        for (const char *c = at ? at + 1 : ""; *c; c++)
            if (*c < '0' || *c > '9') sized = false;
        if (d[0] == '@' && !sized) return NULL;
        return sized ? xstrndup(d + 1, (size_t)(at - d - 1)) : xstrdup(d + 1);
    }
    return NULL;
}

// True when `name` is the decorated name, the qualified name, or the qualified name's last components.
static bool static_name_is(const char *decorated, const char *name)
{
    if (!strcmp(decorated, name)) return true;
    char *u = undecorate_simple(decorated);
    if (!u) return false;
    size_t ul = strlen(u), nl = strlen(name);
    bool hit = nl <= ul && !strcmp(u + ul - nl, name) &&
               (nl == ul || (ul - nl >= 2 && !strncmp(u + ul - nl - 2, "::", 2)));
    free(u);
    return hit;
}

int64_t coff_find_static(const CoffObj *o, const char *name, char *why, size_t n)
{
    int64_t found = -1, external = -1;
    int hits = 0;
    why[0] = 0;
    for (uint32_t i = 0; i < o->nsym; i++) {
        const CoffSym *s = &o->sym[i];
        if (!s->name || s->section <= 0 || s->section > o->nsec || !coff_sym_is_func(s)) continue;
        if (!sec_is_code(&o->sec[s->section - 1]) || !static_name_is(s->name, name)) continue;
        if (s->storage != 3) { external = i; continue; }
        if (hits == 0) found = i;
        else {
            if (hits == 1)
                snprintf(why, n, "several static functions of the object are named %s: %s", name, o->sym[found].name);
            size_t len = strlen(why);
            if (len < n) snprintf(why + len, n - len, ", %s", s->name);
        }
        hits++;
    }
    if (hits == 1) return found;
    if (hits > 1) {
        size_t len = strlen(why);
        if (len < n) snprintf(why + len, n - len, " (name the one meant with its namespace, or by its decorated name)");
        return -1;
    }
    if (external >= 0)
        snprintf(why, n, "%s has external linkage in the object (%s): it is not a file-static function, use the normal "
                 "marker", name, o->sym[external].name);
    else
        snprintf(why, n, "no static function named %s is defined by the object", name);
    return -1;
}

void compare_static_function(const CoffObj *o, const PeImage *pe, const MapFile *map, const StaticClaims *statics,
                             uint32_t va, int64_t sym, FuncResult *r)
{
    memset(r, 0, sizeof(*r));
    r->va = va;
    r->first_diff = -1;
    r->name = r->name_buf = xstrdup(o->sym[sym].name);
    char why[400];
    if (!codegap_check(pe, map, va, why, sizeof(why))) {
        r->status = CMP_ERROR;
        snprintf(r->note, sizeof(r->note), "static marker refused: %s", why);
        return;
    }
    compare_at(o, pe, map, statics, va, sym, true, r);
}
