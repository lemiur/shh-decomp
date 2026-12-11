// compare.c -- see compare.h.
#include "compare.h"
#include "symbolpair.h"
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

typedef struct CodeRange {
    int section;
    uint32_t start, end, va;
    const struct CodeRange *parent;
} CodeRange;

typedef struct {
    int section;
    uint32_t start, va;
} ContentVisit;

typedef struct {
    const CoffObj *obj;
    const PeImage *pe;
    const MapFile *map;
    const char *owner;
    const StaticClaims *statics;
    const char *retail_owner;   // the map's object for the compared function's VA
    bool mask_stamps;           // compare __DATE__ and __TIME__ string referents by shape (compare.h)
    VEC(ContentVisit) visited;
    uint32_t checked_bytes;
    char why[256];
} RelocCheck;

typedef enum { TARGET_BAD, TARGET_NAME, TARGET_LABEL, TARGET_CONTENT, TARGET_UNVERIFIED } TargetKind;

enum { CONTENT_MAX_DEPTH = 32, CONTENT_MAX_BYTES = 1024 * 1024, CONTENT_MAX_OBJECTS = 4096 };

static bool section_symbol(const CoffSym *s, const CoffSection *sec)
{
    return s->name && s->storage == 3 && s->value == 0 && !strcmp(s->name, sec->name);
}

// COFF has no general data-symbol size. Data definitions (including VC8's static EH records and $SG
// strings) partition a shared section. For section-relative references, find the object containing S + A.
static void data_extent(const CoffObj *o, int section, uint32_t off, uint32_t *start, uint32_t *end)
{
    const CoffSection *sec = &o->sec[section - 1];
    *start = 0;
    *end = sec->size;
    for (uint32_t i = 0; i < o->nsym; i++) {
        const CoffSym *s = &o->sym[i];
        if (s->section != section || !s->name || (s->storage != 2 && s->storage != 3) || section_symbol(s, sec))
            continue;
        if (s->value <= off && s->value > *start) *start = s->value;
        if (s->value > off && s->value < *end) *end = s->value;
    }
}

static bool supported_reloc(uint16_t type)
{
    return type == REL_I386_DIR32 || type == REL_I386_REL32 || type == REL_I386_DIR32NB;
}

static uint32_t reloc_target(const PeImage *pe, uint16_t type, uint32_t site, uint32_t word)
{
    if (type == REL_I386_REL32) return site + 4 + word;
    if (type == REL_I386_DIR32NB) return pe->image_base + word;
    return word;
}

static uint32_t reloc_word(const PeImage *pe, uint16_t type, uint32_t site, uint32_t target)
{
    if (type == REL_I386_REL32) return target - (site + 4);
    if (type == REL_I386_DIR32NB) return target - pe->image_base;
    return target;
}

static TargetKind resolve_target(RelocCheck *check, const CodeRange *code, uint32_t sym, uint32_t addend,
                                 uint32_t retail_target, unsigned depth, bool from_data, uint32_t *target);

static size_t base_reloc_lower_bound(const PeImage *pe, uint32_t va)
{
    size_t lo = 0, hi = pe->nreloc;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (pe->reloc_va[mid] < va) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

static bool same_bytes(RelocCheck *check, const CoffSym *sym, const uint8_t *ours, const uint8_t *retail,
                       uint32_t begin, uint32_t end)
{
    if (!memcmp(ours + begin, retail + begin, end - begin)) return true;
    while (ours[begin] == retail[begin]) begin++;
    snprintf(check->why, sizeof(check->why), "%s bytes differ at +0x%x", sym->name, begin);
    return false;
}

static bool compare_contents(RelocCheck *check, const CodeRange *code, const CoffSym *sym,
                             uint32_t start, uint32_t end, uint32_t va, unsigned depth)
{
    const PeImage *pe = check->pe;
    const CoffSection *sec = &check->obj->sec[sym->section - 1];
    bool is_code = sec_is_code(sec);
    uint32_t size = end - start;
    for (size_t i = 0; i < check->visited.len; i++) {
        const ContentVisit *seen = &check->visited.data[i];
        if (seen->section != sym->section || seen->start != start) continue;
        if (seen->va == va) return true; // already compared, or the active comparison will verify this cycle
        snprintf(check->why, sizeof(check->why), "%s also points to 0x%08x, expected the same object at 0x%08x",
                 sym->name, va, seen->va);
        return false;
    }
    if (depth >= CONTENT_MAX_DEPTH || size > CONTENT_MAX_BYTES - check->checked_bytes ||
        check->visited.len >= CONTENT_MAX_OBJECTS) {
        snprintf(check->why, sizeof(check->why), "content comparison limit at %s (retail 0x%08x)", sym->name, va);
        return false;
    }
    const PeSection *retail_sec = pe_section_of(pe, va);
    int64_t retail_off = pe_va_to_off(pe, va);
    uint32_t next = map_next_va(check->map, va);
    if (!retail_sec || retail_off < 0 || (uint64_t)retail_off + size > pe->size ||
        (uint64_t)(va - retail_sec->va) + size > retail_sec->raw_size ||
        (retail_sec->vsize && (uint64_t)(va - retail_sec->va) + size > retail_sec->vsize) ||
        (next && size > next - va) || pe_is_code(pe, va) != is_code) {
        snprintf(check->why, sizeof(check->why), "%s object %s (size 0x%x) exceeds retail range at 0x%08x",
                 sec->name, sym->name, size, va);
        return false;
    }
    ContentVisit node = {sym->section, start, va};
    VEC_PUSH(check->visited, node);
    check->checked_bytes += size;
    CodeRange fragment = {sym->section, start, end, va, code};
    if (is_code) code = &fragment;

    const uint8_t *ours = sec->data + start, *retail = pe->data + retail_off;
    uint32_t off = 0, k = coff_reloc_lower_bound(sec, start);
    size_t base = base_reloc_lower_bound(pe, va);
    if ((k && start - sec->rel[k - 1].va < 4) ||
        (base && va - pe->reloc_va[base - 1] < 4)) {
        snprintf(check->why, sizeof(check->why), "relocation overlaps the start of %s", sym->name);
        return false;
    }
    for (; k < sec->nrel && sec->rel[k].va < end; k++) {
        const CoffReloc *rel = &sec->rel[k];
        uint32_t at = rel->va - start, site = va + at;
        if (at < off || size - at < 4 || !supported_reloc(rel->type)) {
            snprintf(check->why, sizeof(check->why), "invalid relocation in %s at +0x%x", sym->name, at);
            return false;
        }
        if (!same_bytes(check, sym, ours, retail, off, at)) return false;
        if (base < pe->nreloc && pe->reloc_va[base] <= site) {
            if (rel->type != REL_I386_DIR32 || pe->reloc_va[base] != site) break;
            base++;
        } else if (rel->type == REL_I386_DIR32) {
            snprintf(check->why, sizeof(check->why), "%s lacks a retail base relocation at +0x%x", sym->name, at);
            return false;
        }
        uint32_t actual = reloc_target(pe, rel->type, site, rd32(retail + at)), target;
        TargetKind kind = resolve_target(check, code, rel->sym, rd32(ours + at), actual, depth + 1, !is_code, &target);
        if (kind == TARGET_BAD) return false;
        if (target != actual) {
            snprintf(check->why, sizeof(check->why), "%s +0x%x points to 0x%08x, expected %s at 0x%08x",
                     sym->name, at, actual, check->obj->sym[rel->sym].name, target);
            return false;
        }
        off = at + 4;
    }
    if (base < pe->nreloc && pe->reloc_va[base] - va < size) {
        snprintf(check->why, sizeof(check->why), "%s has an extra retail base relocation at +0x%x",
                 sym->name, pe->reloc_va[base] - va);
        return false;
    }
    return same_bytes(check, sym, ours, retail, off, size);
}

// Preserve the old prefix check for direct references to a differently named pooled string. A table
// slot or EH record takes the full comparison path, even when its target is a pooled string.
static bool legacy_literal_prefix(const RelocCheck *check, const CoffSym *sym, const CoffSection *sec,
                                  uint32_t off, uint32_t end, uint32_t va)
{
    if (!starts_with(sym->name, "??_C@") || off >= end || sec->nrel) return false;
    int64_t i = map_find_va(check->map, va);
    if (i < 0 || !starts_with(check->map->sym[i].name, "??_C@")) return false;
    int64_t retail_off = pe_va_to_off(check->pe, va);
    uint32_t size = end - off;
    if (size > 16) size = 16;
    return retail_off >= 0 && (uint64_t)retail_off + size <= check->pe->size &&
           !memcmp(sec->data + off, check->pe->data + retail_off, size);
}

// An EH funclet can refer to a local static's guard. Its .bss bytes cannot establish identity, but
// the parent's own operands for the same symbol supply its address, including any relocation addends.
static bool matches_parent_storage(const RelocCheck *check, const CodeRange *code, uint32_t sym,
                                    uint32_t addend, uint32_t retail_target)
{
    while (code->parent) code = code->parent;
    const CoffSection *sec = &check->obj->sec[code->section - 1];
    const PeImage *pe = check->pe;
    bool found = false;
    for (uint32_t k = coff_reloc_lower_bound(sec, code->start); k < sec->nrel && sec->rel[k].va < code->end; k++) {
        const CoffReloc *rel = &sec->rel[k];
        if (rel->sym != sym || code->end - rel->va < 4 || !supported_reloc(rel->type)) continue;
        uint32_t site = code->va + (rel->va - code->start);
        int64_t off = pe_va_to_off(pe, site);
        if (off < 0 || (uint64_t)off + 4 > pe->size || (rel->type == REL_I386_DIR32) != pe_has_reloc(pe, site))
            return false;
        uint32_t actual = reloc_target(pe, rel->type, site, rd32(pe->data + off));
        if (actual - rd32(sec->data + rel->va) != retail_target - addend) return false;
        found = true;
    }
    return found;
}

// The function symbol whose body holds offset off of a code section, with its extent; -1 when none does.
static int64_t containing_func(const CoffObj *o, int section, uint32_t off, uint32_t *start, uint32_t *end)
{
    int64_t best = -1;
    for (uint32_t i = 0; i < o->nsym; i++) {
        const CoffSym *s = &o->sym[i];
        if (!s->name || s->section != section || !coff_sym_is_func(s) || s->value > off) continue;
        if (best < 0 || s->value > o->sym[best].value) best = i;
    }
    if (best < 0) return -1;
    *start = o->sym[best].value;
    *end = func_end(o, section, *start);
    return off < *end ? best : -1;
}

// True when our code bytes [start, end) equal retail's at va everywhere but the relocation fields, and retail's
// function there ends where ours does: alignment padding follows, or the next map symbol.
static bool same_outside_relocs(const PeImage *pe, const MapFile *map, const CoffSection *sec, uint32_t start,
                                uint32_t end, uint32_t va)
{
    uint32_t size = end - start, next = map_next_va(map, va);
    int64_t roff = pe_va_to_off(pe, va);
    if (roff < 0 || !next || next - va < size || (uint64_t)roff + (next - va) > pe->size) return false;
    const uint8_t *ours = sec->data + start, *retail = pe->data + roff;
    for (uint32_t a = va + size; (a & 15) && a < next; a++)
        if (retail[a - va] != 0xcc) return false;
    uint32_t off = 0;
    for (uint32_t k = coff_reloc_lower_bound(sec, start); k < sec->nrel && sec->rel[k].va < end; k++) {
        uint32_t at = sec->rel[k].va - start;
        if (at < off || size - at < 4 || memcmp(ours + off, retail + off, at - off)) return false;
        off = at + 4;
    }
    return !memcmp(ours + off, retail + off, size - off);
}

// A pointer in initialised data to a static in uninitialised data (.bss). The static has no bytes, so its identity
// comes from retail's code: the functions of the object that the map names in the compared function's object, whose
// bytes equal retail's outside relocations, and that address the same symbol. Each one's retail operand, less our
// addend at that site, is retail's address of the symbol. There must be at least one, all must agree, and the
// pointer must hold that address plus its own addend: both sides then name the same symbol and offset.
static bool matches_object_storage(RelocCheck *check, uint32_t sym, uint32_t addend, uint32_t retail_target)
{
    const CoffObj *o = check->obj;
    const PeImage *pe = check->pe;
    const char *name = o->sym[sym].name;
    uint32_t base = retail_target - addend;
    unsigned anchors = 0;
    if (!check->retail_owner || pe_is_code(pe, retail_target)) {
        snprintf(check->why, sizeof(check->why), "%s: retail 0x%08x is code, or the function has no object in the map",
                 name, retail_target);
        return false;
    }
    for (int si = 1; si <= o->nsec; si++) {
        const CoffSection *sec = &o->sec[si - 1];
        if (!sec_is_code(sec) || !sec->data) continue;
        for (uint32_t k = 0; k < sec->nrel; k++) {
            const CoffReloc *rel = &sec->rel[k];
            if (rel->sym != sym || !supported_reloc(rel->type)) continue;
            uint32_t start, end;
            int64_t f = containing_func(o, si, rel->va, &start, &end);
            if (f < 0) continue;
            while (end > start + 1 && sec->data[end - 1] == 0xcc) end--;
            bool ambiguous;
            const MapSym *ms = map_find_coff_symbol(check->map, o, check->owner, (uint32_t)f, &ambiguous);
            if (!ms || ambiguous || !ms->is_func || _stricmp(ms->owner, check->retail_owner) ||
                end - rel->va < 4 || !same_outside_relocs(pe, check->map, sec, start, end, ms->va))
                continue;
            uint32_t site = ms->va + (rel->va - start);
            int64_t off = pe_va_to_off(pe, site);
            if (off < 0 || (uint64_t)off + 4 > pe->size || (rel->type == REL_I386_DIR32) != pe_has_reloc(pe, site)) {
                snprintf(check->why, sizeof(check->why), "%s: %s +0x%x has no matching retail relocation", name,
                         ms->name, rel->va - start);
                return false;
            }
            uint32_t placed = reloc_target(pe, rel->type, site, rd32(pe->data + off)) - rd32(sec->data + rel->va);
            if (placed != base) {
                snprintf(check->why, sizeof(check->why), "%s is at 0x%08x in %s, but the pointer holds 0x%08x - 0x%x",
                         name, placed, ms->name, retail_target, addend);
                return false;
            }
            anchors++;
        }
    }
    if (!anchors)
        snprintf(check->why, sizeof(check->why), "no comparable bytes for %s (retail 0x%08x), and no function of the "
                 "object that the map names and that equals retail places it", name, retail_target);
    return anchors > 0;
}

// __DATE__ ("Mmm dd yyyy", the day padded with a space) and __TIME__ ("hh:mm:ss"), with their terminating NUL.
static bool is_digit(uint8_t c) { return c >= '0' && c <= '9'; }
static bool is_date_stamp(const uint8_t *s, uint32_t n)
{
    static const char months[] = "JanFebMarAprMayJunJulAugSepOctNovDec";
    bool month = false;
    for (int m = 0; m < 12 && n == 12 && !month; m++) month = !memcmp(s, months + 3 * m, 3);
    return month && s[3] == ' ' && (s[4] == ' ' || is_digit(s[4])) && is_digit(s[5]) && s[6] == ' ' &&
           is_digit(s[7]) && is_digit(s[8]) && is_digit(s[9]) && is_digit(s[10]) && !s[11];
}
static bool is_time_stamp(const uint8_t *s, uint32_t n)
{
    return n == 9 && is_digit(s[0]) && is_digit(s[1]) && s[2] == ':' && is_digit(s[3]) && is_digit(s[4]) &&
           s[5] == ':' && is_digit(s[6]) && is_digit(s[7]) && !s[8];
}

// A function listed for the build-stamp mask (compare.h) refers to a string literal [off, end) whose bytes differ
// from retail's: it still matches when retail's referent is a pooled string the map lists, of the same length, and
// both are __DATE__ strings or both are __TIME__ strings.
static bool stamp_literal_pair(const RelocCheck *check, const CoffSym *sym, const CoffSection *sec, uint32_t off,
                               uint32_t end, uint32_t va)
{
    if (!check->mask_stamps || !starts_with(sym->name, "??_C@") || sec->nrel || off >= end) return false;
    int64_t i = map_find_va(check->map, va);
    if (i < 0 || !starts_with(check->map->sym[i].name, "??_C@")) return false;
    uint32_t size = end - off, next = map_next_va(check->map, va);
    int64_t roff = pe_va_to_off(check->pe, va);
    if (roff < 0 || (uint64_t)roff + size > check->pe->size || (next && next - va < size)) return false;
    const uint8_t *ours = sec->data + off, *retail = check->pe->data + roff;
    return (is_date_stamp(ours, size) && is_date_stamp(retail, size)) ||
           (is_time_stamp(ours, size) && is_time_stamp(retail, size));
}

static TargetKind resolve_target(RelocCheck *check, const CodeRange *code, uint32_t sym, uint32_t addend,
                                 uint32_t retail_target, unsigned depth, bool from_data, uint32_t *target)
{
    const CoffObj *o = check->obj;
    const PeImage *pe = check->pe;
    if (sym >= o->nsym || !o->sym[sym].name) {
        snprintf(check->why, sizeof(check->why), "invalid relocation symbol %u", sym);
        return TARGET_BAD;
    }
    const CoffSym *ts = &o->sym[sym];
    const CoffSection *sec = ts->section > 0 && ts->section <= o->nsec ? &o->sec[ts->section - 1] : NULL;

    // A placed file-static function can be addressed directly or through its incremental-linking thunk.
    const StaticClaims *statics = check->statics;
    for (size_t c = 0; statics && c < statics->len; c++) {
        if (statics->data[c].sym != sym) continue;
        uint32_t va = statics->data[c].va;
        *target = pe_thunk_target(pe, retail_target - addend) == va ? retail_target : va + addend;
        return TARGET_NAME;
    }
    bool is_section = sec && section_symbol(ts, sec);
    if (ts->name[0] != '$' && !is_section) {
        bool ambiguous;
        const MapSym *ms = map_find_coff_symbol(check->map, o, check->owner, sym, &ambiguous);
        if (ambiguous) {
            snprintf(check->why, sizeof(check->why), "ambiguous anonymous-namespace referent %s", ts->name);
            return TARGET_BAD;
        }
        if (ms) {
            uint32_t thunk = pe_thunk_for(pe, ms->va);
            *target = (thunk ? thunk : ms->va) + addend;
            // A nested code pointer may name the same function by its entry or by any of its thunks. A direct
            // reference may also use any of its thunks: aliased names on one body (??_E and ??_G) each get their
            // own incremental-linking thunk, and pe_thunk_for returns only one of them.
            if ((depth && retail_target - addend == ms->va) ||
                pe_thunk_target(pe, retail_target - addend) == ms->va)
                *target = retail_target;
            return TARGET_NAME;
        }
    }

    uint32_t off = ts->value + addend;
    for (const CodeRange *range = code; range; range = range->parent) {
        if (ts->section == range->section && off >= range->start && off < range->end) {
            *target = range->va + (off - range->start);
            return TARGET_LABEL;
        }
    }
    if (!sec) {
        snprintf(check->why, sizeof(check->why), "unresolved external %s", ts->name);
        return TARGET_BAD;
    }

    bool is_code = sec_is_code(sec);
    bool check_code = coff_sym_is_func(ts) &&
                      (depth || starts_with(ts->name, "__ehhandler$") || !strcmp(sec->name, ".text$x"));
    uint32_t object_off = is_section ? off : ts->value;
    *target = retail_target;
    if (sec->data && object_off < sec->size && (!is_code || check_code)) {
        uint32_t start, end;
        if (is_code) {
            start = ts->value;
            end = func_end(o, ts->section, start);
            while (end > start + 1 && sec->data[end - 1] == 0xcc) end--;
        } else {
            data_extent(o, ts->section, object_off, &start, &end);
        }
        // Subtract the full addend, including a negative bias such as an array indexed from one.
        uint32_t va = retail_target - (off - start);
        uint32_t body = is_code ? pe_thunk_target(pe, va) : 0;
        if (compare_contents(check, code, ts, start, end, body ? body : va, depth)) return TARGET_CONTENT;
        if (!depth && legacy_literal_prefix(check, ts, sec, off, end, retail_target)) return TARGET_UNVERIFIED;
        if (!depth && off == start && stamp_literal_pair(check, ts, sec, off, end, retail_target))
            return TARGET_UNVERIFIED;
        return TARGET_BAD;
    }
    if (!depth && (!sec->data || !sec->size || is_code)) return TARGET_UNVERIFIED;
    if (depth && (!sec->data || !sec->size) && matches_parent_storage(check, code, sym, addend, retail_target))
        return TARGET_LABEL;
    if (from_data && !sec->data && (sec->flags & 0x80))   // IMAGE_SCN_CNT_UNINITIALIZED_DATA
        return matches_object_storage(check, sym, addend, retail_target) ? TARGET_CONTENT : TARGET_BAD;
    snprintf(check->why, sizeof(check->why), "no comparable bytes for %s (retail 0x%08x)", ts->name, retail_target);
    return TARGET_BAD;
}

// Compares the function at symbol index si with retail's bytes at va. r is initialised and names the function.
static void compare_at(const CoffObj *o, const PeImage *pe, const MapFile *map, const char *owner, const StaticClaims *statics,
                       uint32_t va, bool mask_stamps, int64_t si, bool is_static, FuncResult *r)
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
    // A static's object is that of the map symbol before it (unitrun.c, owner_sym).
    const MapSym *home = map_func_at(map, va);
    int64_t before = home ? -1 : map_floor(map, va);
    if (before >= 0) home = &map->sym[before];
    RelocCheck check = {.obj = o, .pe = pe, .map = map, .owner = owner, .statics = statics,
                        .retail_owner = home ? home->owner : NULL, .mask_stamps = mask_stamps};
    CodeRange code = {fs->section, start, end, va, NULL};
    for (uint32_t k = coff_reloc_lower_bound(sec, start); k < sec->nrel && sec->rel[k].va < end; k++) {
        const CoffReloc *rel = &sec->rel[k];
        uint32_t off = rel->va - start, site = va + off;
        if (r->len - off < 4 || off + 4 > avail) {
            note(r, "relocation past the end");
            referent_bad = true;
            continue;
        }
        if (!supported_reloc(rel->type)) {
            char m[96];
            snprintf(m, sizeof(m), "relocation type 0x%x at +0x%x", rel->type, off);
            note(r, m);
            referent_bad = true;
            continue;
        }
        if (rel->type == REL_I386_DIR32) VEC_PUSH(our_abs, site);

        uint32_t rv = rd32(retail + off), target;
        uint32_t actual = reloc_target(pe, rel->type, site, rv);
        check.visited.len = 0;
        check.checked_bytes = 0;
        TargetKind kind = resolve_target(&check, &code, rel->sym, rd32(sec->data + rel->va), actual, 0, false, &target);
        switch (kind) {
        case TARGET_NAME: r->by_name++; break;
        case TARGET_LABEL: r->by_self++; break;
        case TARGET_CONTENT: r->by_content++; break;
        case TARGET_UNVERIFIED: r->unverified++; break;
        case TARGET_BAD: {
            char m[320];
            snprintf(m, sizeof(m), "referent at +0x%x (retail 0x%08x): %s", off, actual, check.why);
            note(r, m);
            referent_bad = true;
            // Preserve the byte score when the only difference is a known operand's referent.
            if (rel->sym < o->nsym && o->sym[rel->sym].section > 0) wr32(r->expected + off, rv);
            continue;
        }
        }
        wr32(r->expected + off, reloc_word(pe, rel->type, site, target));
    }
    VEC_FREE(check.visited);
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

void compare_function(const CoffObj *o, const PeImage *pe, const MapFile *map, const char *owner, const StaticClaims *statics,
                      uint32_t va, bool mask_stamps, FuncResult *r)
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
    // Try exact names for every alias at the VA before trying anonymous-namespace pairs.
    for (int anonymous = 0; anonymous < 2 && si < 0; anonymous++)
        for (size_t k = (size_t)mi; k < map->nsym && map->sym[k].va == va; k++) {
            const MapSym *ms = &map->sym[k];
            si = anonymous ? coff_find_anonymous_symbol(o, map, owner, ms) : coff_find(o, ms->name);
            if (si >= 0 && sec_is_code(&o->sec[o->sym[si].section - 1])) { r->name = ms->name; break; }
            si = -1;
        }
    if (si < 0) {
        r->status = CMP_MISSING;
        r->name = map->sym[mi].name;
        snprintf(r->note, sizeof(r->note), "%s not defined by the object", map->sym[mi].name);
        return;
    }
    compare_at(o, pe, map, owner, statics, va, mask_stamps, si, false, r);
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

void compare_static_function(const CoffObj *o, const PeImage *pe, const MapFile *map, const char *owner, const StaticClaims *statics,
                             uint32_t va, bool mask_stamps, int64_t sym, FuncResult *r)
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
    compare_at(o, pe, map, owner, statics, va, mask_stamps, sym, true, r);
}
