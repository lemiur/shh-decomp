// image.c -- see image.h.
#include "image.h"

#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static uint16_t rd16(const uint8_t *p) { return (uint16_t)(p[0] | p[1] << 8); }
static uint32_t rd32(const uint8_t *p) { return (uint32_t)(p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24); }

static int cmp_u64(const void *a, const void *b)
{
    uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b;
    return x < y ? -1 : x > y;
}

void pe_load(PeImage *pe, const char *path)
{
    memset(pe, 0, sizeof(*pe));
    pe->data = read_file(path, &pe->size);
    if (!pe->data) die("cannot read %s", path);
    if (pe->size < 0x200 || pe->data[0] != 'M' || pe->data[1] != 'Z') die("%s: not a PE file", path);
    uint32_t o = rd32(pe->data + 0x3c);
    if (o + 0x200 > pe->size || memcmp(pe->data + o, "PE\0\0", 4)) die("%s: bad PE header", path);
    pe->machine = rd16(pe->data + o + 4);
    pe->nsec = rd16(pe->data + o + 6);
    pe->timestamp = rd32(pe->data + o + 8);
    uint16_t optsz = rd16(pe->data + o + 20);
    const uint8_t *opt = pe->data + o + 24;
    if (rd16(opt) != 0x10b) die("%s: not PE32", path);
    pe->image_base = rd32(opt + 28);
    uint32_t reloc_rva = rd32(opt + 96 + 5 * 8), reloc_size = rd32(opt + 96 + 5 * 8 + 4);
    pe->sec = xcalloc((size_t)pe->nsec, sizeof(PeSection));
    const uint8_t *s = opt + optsz;
    for (int i = 0; i < pe->nsec; i++, s += 40) {
        memcpy(pe->sec[i].name, s, 8);
        pe->sec[i].vsize = rd32(s + 8);
        pe->sec[i].va = pe->image_base + rd32(s + 12);
        pe->sec[i].raw_size = rd32(s + 16);
        pe->sec[i].raw_off = rd32(s + 20);
        pe->sec[i].flags = rd32(s + 36);
    }
    if (reloc_rva && reloc_size) {
        int64_t off = pe_va_to_off(pe, pe->image_base + reloc_rva);
        if (off < 0) die("%s: .reloc not in file", path);
        VEC(uint32_t) v = {0};
        const uint8_t *p = pe->data + off, *end = p + reloc_size;
        while (p + 8 <= end) {
            uint32_t page = rd32(p), bsize = rd32(p + 4);
            if (bsize < 8) break;
            for (uint32_t k = 8; k + 2 <= bsize; k += 2) {
                uint16_t e = rd16(p + k);
                if ((e >> 12) == 3) VEC_PUSH(v, pe->image_base + page + (e & 0xfff));
            }
            p += bsize;
        }
        sort_u32(v.data, v.len);
        pe->reloc_va = v.data;
        pe->nreloc = v.len;
    }
    // Incremental-linking thunks: consecutive E9 rel32 at the start of the first code section.
    for (int i = 0; i < pe->nsec; i++) {
        // the first code section with bytes (an incremental link puts an empty .textbss first)
        if (!(pe->sec[i].flags & 0x20000000u) || !pe->sec[i].raw_size) continue;
        VEC(uint64_t) t = {0};
        const uint8_t *code = pe->data + pe->sec[i].raw_off;
        uint32_t first = 0;
        while (first < pe->sec[i].raw_size && code[first] == 0xcc) first++; // the table follows int3 padding
        for (uint32_t k = first; k + 5 <= pe->sec[i].raw_size && code[k] == 0xe9; k += 5) {
            uint32_t thunk = pe->sec[i].va + k, target = thunk + 5 + rd32(code + k + 1);
            VEC_PUSH(t, ((uint64_t)target << 32) | thunk);
        }
        // sort by target (high word); the first thunk per target is kept
        qsort(t.data, t.len, sizeof(uint64_t), cmp_u64);
        pe->ilt_target = xmalloc((t.len + 1) * sizeof(uint32_t));
        pe->ilt_thunk = xmalloc((t.len + 1) * sizeof(uint32_t));
        for (size_t a = 0; a < t.len; a++) {
            uint32_t tg = (uint32_t)(t.data[a] >> 32);
            if (pe->nilt && pe->ilt_target[pe->nilt - 1] == tg) continue;
            pe->ilt_target[pe->nilt] = tg;
            pe->ilt_thunk[pe->nilt] = (uint32_t)t.data[a];
            pe->nilt++;
        }
        pe->ilt_start = t.len ? pe->sec[i].va + first : 0;
        pe->ilt_end = pe->ilt_start + (uint32_t)t.len * 5;
        VEC_FREE(t);
        break;
    }
}

uint32_t pe_thunk_for(const PeImage *pe, uint32_t target)
{
    size_t lo = 0, hi = pe->nilt;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (pe->ilt_target[mid] < target) lo = mid + 1;
        else if (pe->ilt_target[mid] > target) hi = mid;
        else return pe->ilt_thunk[mid];
    }
    return 0;
}

uint32_t pe_thunk_target(const PeImage *pe, uint32_t va)
{
    if (va < pe->ilt_start || va >= pe->ilt_end || (va - pe->ilt_start) % 5) return 0;
    int64_t off = pe_va_to_off(pe, va);
    return off < 0 ? 0 : va + 5 + rd32(pe->data + off + 1);
}

const PeSection *pe_section_of(const PeImage *pe, uint32_t va)
{
    for (int i = 0; i < pe->nsec; i++) {
        uint32_t span = pe->sec[i].vsize > pe->sec[i].raw_size ? pe->sec[i].vsize : pe->sec[i].raw_size;
        if (va >= pe->sec[i].va && va - pe->sec[i].va < span) return &pe->sec[i];
    }
    return NULL;
}

int64_t pe_va_to_off(const PeImage *pe, uint32_t va)
{
    const PeSection *s = pe_section_of(pe, va);
    if (!s || va - s->va >= s->raw_size) return -1;
    return (int64_t)s->raw_off + (va - s->va);
}

bool pe_has_reloc(const PeImage *pe, uint32_t va) { return bsearch_u32(pe->reloc_va, pe->nreloc, va); }

bool pe_is_code(const PeImage *pe, uint32_t va)
{
    const PeSection *s = pe_section_of(pe, va);
    return s && (s->flags & 0x20000000u);
}

static int cmp_sym(const void *a, const void *b)
{
    const MapSym *x = a, *y = b;
    if (x->va != y->va) return x->va < y->va ? -1 : 1;
    return x < y ? -1 : (x > y);
}

void map_load(MapFile *m, const char *path)
{
    memset(m, 0, sizeof(*m));
    size_t size;
    char *text = (char *)read_file(path, &size);
    if (!text) die("cannot read %s", path);
    VEC(MapSym) v = {0};
    bool in_publics = false;
    char *line = text;
    while (line && *line) {
        char *nl = strchr(line, '\n');
        if (nl) *nl = 0;
        char *l = trim(line);
        if (starts_with(l, "Timestamp is ")) m->timestamp = (uint32_t)strtoul(l + 13, NULL, 16);
        else if (starts_with(l, "Preferred load address is ")) m->base = (uint32_t)strtoul(l + 26, NULL, 16);
        else if (strstr(l, "Publics by Value")) in_publics = true;
        else if (starts_with(l, "entry point at") || starts_with(l, "Static symbols")) in_publics = false;
        else if (in_publics && *l) {
            // "0001:00210190       ?Init@TGO@@SAXXZ           10211190 f i  GO.obj"
            char *tok[8];
            int nt = 0;
            for (char *t = strtok(l, " \t"); t && nt < 8; t = strtok(NULL, " \t")) tok[nt++] = t;
            if (nt >= 4 && strchr(tok[0], ':') && strlen(tok[2]) == 8) {
                MapSym s = {0};
                s.va = (uint32_t)strtoul(tok[2], NULL, 16);
                s.name = xstrdup(tok[1]);
                s.owner = xstrdup(tok[nt - 1]);
                for (int i = 3; i < nt - 1; i++) {
                    if (!strcmp(tok[i], "f")) s.is_func = true;
                    if (!strcmp(tok[i], "i")) s.is_inline = true;
                }
                if (s.va) VEC_PUSH(v, s);
                else { free(s.name); free(s.owner); }
            }
        }
        line = nl ? nl + 1 : NULL;
    }
    free(text);
    qsort(v.data, v.len, sizeof(MapSym), cmp_sym);
    m->sym = v.data;
    m->nsym = v.len;
    for (size_t i = m->nsym; i-- > 0;) strmap_put(&m->by_name, m->sym[i].name, (int64_t)i);
}

int64_t map_floor(const MapFile *m, uint32_t va)
{
    size_t lo = 0, hi = m->nsym;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (m->sym[mid].va <= va) lo = mid + 1;
        else hi = mid;
    }
    if (!lo) return -1;
    int64_t i = (int64_t)lo - 1;
    while (i > 0 && m->sym[i - 1].va == m->sym[i].va) i--;
    return i;
}

int64_t map_find_va(const MapFile *m, uint32_t va)
{
    int64_t i = map_floor(m, va);
    return (i >= 0 && m->sym[i].va == va) ? i : -1;
}

const MapSym *map_find_name(const MapFile *m, const char *name)
{
    int64_t i;
    return strmap_get(&m->by_name, name, &i) ? &m->sym[i] : NULL;
}

const MapSym *map_func_at(const MapFile *m, uint32_t va)
{
    int64_t i = map_find_va(m, va);
    if (i < 0) return NULL;
    for (size_t k = (size_t)i; k < m->nsym && m->sym[k].va == va; k++)
        if (m->sym[k].is_func) return &m->sym[k];
    return NULL;
}

uint32_t map_next_va(const MapFile *m, uint32_t va)
{
    int64_t i = map_floor(m, va);
    for (size_t k = i < 0 ? 0 : (size_t)i; k < m->nsym; k++)
        if (m->sym[k].va > va) return m->sym[k].va;
    return 0;
}

bool map_owner_is_game(const char *owner) { return !strchr(owner, ':') && ends_with_ci(owner, ".obj"); }

uint32_t map_func_extent(const MapFile *m, const PeImage *pe, size_t i)
{
    uint32_t va = m->sym[i].va, next = map_next_va(m, va);
    const PeSection *s = pe_section_of(pe, va);
    if (!s) return 0;
    uint32_t sec_end = s->va + s->raw_size;
    if (!next || next > sec_end) next = sec_end;
    int64_t off = pe_va_to_off(pe, va);
    if (off < 0 || next <= va) return 0;
    uint32_t n = next - va;
    while (n > 1 && pe->data[off + n - 1] == 0xcc) n--;
    return n;
}
