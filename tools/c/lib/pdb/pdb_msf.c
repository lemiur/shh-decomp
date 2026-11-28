/* MSF container, PDB info stream, /names, DBI module list and the TPI record index. */
#include "pdb.h"

#include <windows.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char kMsfMagic[] = "Microsoft C/C++ MSF 7.00\r\n\x1a" "DS\0\0\0";

static int fail(char *err, size_t errsz, const char *msg)
{
    if (err && errsz) snprintf(err, errsz, "%s", msg);
    return -1;
}

uint32_t pdb_stream_size(const pdb_file *p, uint32_t s)
{
    if (s >= p->num_streams) return 0;
    uint32_t n = pdb_u32(p->stream_sizes + 4 * s);
    return n == 0xFFFFFFFFu ? 0 : n;
}

static const uint8_t *block_ptr(const pdb_file *p, uint32_t blk)
{
    if (blk >= p->num_blocks) return NULL;
    uint64_t off = (uint64_t)blk * p->block_size;
    if (off + p->block_size > p->size) return NULL;
    return p->base + off;
}

uint32_t pdb_stream_read(const pdb_file *p, uint32_t s, uint32_t off, uint32_t len, void *dst)
{
    uint32_t size = pdb_stream_size(p, s);
    if (off >= size) return 0;
    if (len > size - off) len = size - off;
    uint8_t *d = (uint8_t *)dst;
    uint32_t done = 0;
    const uint8_t *blocks = p->stream_blocks[s];
    while (done < len) {
        uint32_t pos = off + done;
        uint32_t bi = pos / p->block_size, bo = pos % p->block_size;
        uint32_t take = p->block_size - bo;
        if (take > len - done) take = len - done;
        const uint8_t *src = block_ptr(p, pdb_u32(blocks + 4 * bi));
        if (!src) break;
        memcpy(d + done, src + bo, take);
        done += take;
    }
    return done;
}

const uint8_t *pdb_stream_get(pdb_file *p, uint32_t s, uint32_t *size)
{
    if (size) *size = 0;
    if (s >= p->num_streams) return NULL;
    uint32_t n = pdb_stream_size(p, s);
    if (size) *size = n;
    if (p->stream_cache[s]) return p->stream_cache[s];
    if (n == 0) return NULL;
    uint32_t nb = (n + p->block_size - 1) / p->block_size;
    const uint8_t *blocks = p->stream_blocks[s];
    uint32_t first = pdb_u32(blocks);
    int contiguous = 1;
    for (uint32_t i = 1; i < nb; i++)
        if (pdb_u32(blocks + 4 * i) != first + i) {
            contiguous = 0;
            break;
        }
    if (contiguous && block_ptr(p, first) && (uint64_t)first * p->block_size + n <= p->size) {
        p->stream_cache[s] = p->base + (size_t)first * p->block_size;
        return p->stream_cache[s];
    }
    uint8_t *buf = (uint8_t *)malloc(n);
    if (!buf) return NULL;
    if (pdb_stream_read(p, s, 0, n, buf) != n) {
        free(buf);
        return NULL;
    }
    p->stream_cache[s] = buf;
    p->stream_owned[s] = 1;
    return buf;
}

void pdb_stream_release(pdb_file *p, uint32_t s)
{
    if (s >= p->num_streams) return;
    if (p->stream_owned[s]) free((void *)p->stream_cache[s]);
    p->stream_cache[s] = NULL;
    p->stream_owned[s] = 0;
}

const char *pdb_names_str(const pdb_file *p, uint32_t off)
{
    if (!p->names || off >= p->names_size) return NULL;
    if (!memchr(p->names + off, 0, p->names_size - off)) return NULL;
    return (const char *)p->names + off;
}

uint32_t pdb_rva(const pdb_file *p, uint16_t sect, uint32_t off)
{
    if (sect == 0 || sect > p->num_sects) return 0;
    return p->sect_va[sect - 1] + off;
}

/* ---- open ---- */

static int read_msf(pdb_file *p, char *err, size_t errsz)
{
    if (p->size < 56 || memcmp(p->base, kMsfMagic, 32) != 0) return fail(err, errsz, "not an MSF 7.00 file");
    p->block_size = pdb_u32(p->base + 32);
    p->num_blocks = pdb_u32(p->base + 40);
    uint32_t dir_bytes = pdb_u32(p->base + 44);
    uint32_t map_addr = pdb_u32(p->base + 52);
    if (p->block_size != 512 && p->block_size != 1024 && p->block_size != 2048 && p->block_size != 4096)
        return fail(err, errsz, "bad MSF block size");
    if ((uint64_t)p->num_blocks * p->block_size > p->size + p->block_size)
        return fail(err, errsz, "MSF block count exceeds the file");
    const uint8_t *map = block_ptr(p, map_addr);
    if (!map) return fail(err, errsz, "bad MSF block map address");
    uint32_t ndir = (dir_bytes + p->block_size - 1) / p->block_size;
    /* the block map is an array of u32 starting at its block, continuing into the next blocks */
    if ((uint64_t)map_addr * p->block_size + 4ull * ndir > p->size) return fail(err, errsz, "MSF block map truncated");
    p->dir = (uint8_t *)malloc((size_t)ndir * p->block_size + 4);
    if (!p->dir) return fail(err, errsz, "out of memory");
    for (uint32_t i = 0; i < ndir; i++) {
        const uint8_t *b = block_ptr(p, pdb_u32(map + 4 * i));
        if (!b) return fail(err, errsz, "bad MSF directory block");
        memcpy(p->dir + (size_t)i * p->block_size, b, p->block_size);
    }
    if (dir_bytes < 4) return fail(err, errsz, "empty MSF directory");
    p->num_streams = pdb_u32(p->dir);
    if ((uint64_t)4 + 4ull * p->num_streams > dir_bytes) return fail(err, errsz, "bad MSF stream count");
    p->stream_sizes = p->dir + 4;
    p->stream_blocks = (const uint8_t **)calloc(p->num_streams, sizeof *p->stream_blocks);
    p->stream_cache = (const uint8_t **)calloc(p->num_streams, sizeof *p->stream_cache);
    p->stream_owned = (uint8_t *)calloc(p->num_streams, 1);
    if (!p->stream_blocks || !p->stream_cache || !p->stream_owned) return fail(err, errsz, "out of memory");
    uint64_t pos = 4 + 4ull * p->num_streams;
    for (uint32_t s = 0; s < p->num_streams; s++) {
        uint32_t n = pdb_stream_size(p, s);
        uint32_t nb = (n + p->block_size - 1) / p->block_size;
        if (pos + 4ull * nb > dir_bytes) return fail(err, errsz, "MSF directory truncated");
        p->stream_blocks[s] = p->dir + pos;
        pos += 4ull * nb;
    }
    return 0;
}

static void read_info(pdb_file *p)
{
    p->names_stream = 0xFFFFFFFFu;
    uint32_t n;
    const uint8_t *d = pdb_stream_get(p, 1, &n);
    if (!d || n < 28) return;
    p->pdb_version = pdb_u32(d);
    p->pdb_age = pdb_u32(d + 8);
    memcpy(p->guid, d + 12, 16);
    pdb_cur c = {d + 28, d + n, 0};
    uint32_t strsz = cur_u32(&c);
    const uint8_t *strs = c.p;
    cur_skip(&c, strsz);
    cur_u32(&c); /* size */
    uint32_t cap = cur_u32(&c);
    uint32_t pw = cur_u32(&c);
    const uint8_t *present = c.p;
    cur_skip(&c, 4ull * pw);
    uint32_t dw = cur_u32(&c);
    cur_skip(&c, 4ull * dw);
    for (uint32_t i = 0; i < cap && !c.bad; i++) {
        if (i / 32 >= pw) break;
        if (!(pdb_u32(present + 4 * (i / 32)) & (1u << (i % 32)))) continue;
        uint32_t key = cur_u32(&c), val = cur_u32(&c);
        if (key < strsz && memchr(strs + key, 0, strsz - key) && strcmp((const char *)strs + key, "/names") == 0)
            p->names_stream = val;
    }
    if (p->names_stream == 0xFFFFFFFFu) return;
    d = pdb_stream_get(p, p->names_stream, &n);
    if (!d || n < 12 || pdb_u32(d) != 0xEFFEEFFEu) return;
    uint32_t bufsz = pdb_u32(d + 8);
    if (bufsz > n - 12) bufsz = n - 12;
    p->names = d + 12;
    p->names_size = bufsz;
}

static int read_dbi(pdb_file *p, char *err, size_t errsz)
{
    uint32_t n;
    const uint8_t *d = pdb_stream_get(p, 3, &n);
    if (!d || n < 64) return fail(err, errsz, "no DBI stream");
    if ((int32_t)pdb_u32(d) != -1) return fail(err, errsz, "old-format DBI header is not supported");
    p->gsym_stream = pdb_u16(d + 12);
    p->psym_stream = pdb_u16(d + 16);
    p->symrec_stream = pdb_u16(d + 20);
    uint32_t modi = pdb_u32(d + 24), secc = pdb_u32(d + 28), secm = pdb_u32(d + 32), srci = pdb_u32(d + 36);
    uint32_t tsm = pdb_u32(d + 40), dbgh = pdb_u32(d + 48), ec = pdb_u32(d + 52);
    p->machine = pdb_u16(d + 58);
    if ((uint64_t)64 + modi > n) return fail(err, errsz, "DBI module info truncated");

    /* count, then fill */
    uint32_t cap = 256;
    p->mods = (pdb_module *)malloc(cap * sizeof *p->mods);
    if (!p->mods) return fail(err, errsz, "out of memory");
    uint32_t pos = 0;
    const uint8_t *mi = d + 64;
    while (pos + 64 <= modi) {
        const uint8_t *r = mi + pos;
        if (p->num_mods == cap) {
            cap *= 2;
            pdb_module *nm = (pdb_module *)realloc(p->mods, cap * sizeof *p->mods);
            if (!nm) return fail(err, errsz, "out of memory");
            p->mods = nm;
        }
        pdb_module *m = &p->mods[p->num_mods];
        memset(m, 0, sizeof *m);
        m->index = p->num_mods;
        m->contrib_section = pdb_u16(r + 4);
        m->contrib_offset = pdb_u32(r + 8);
        m->contrib_size = pdb_u32(r + 12);
        m->sym_stream = pdb_u16(r + 34);
        m->sym_bytes = pdb_u32(r + 36);
        m->c11_bytes = pdb_u32(r + 40);
        m->c13_bytes = pdb_u32(r + 44);
        uint32_t q = pos + 64;
        const uint8_t *z = (const uint8_t *)memchr(mi + q, 0, modi - q);
        if (!z) break;
        m->name = (const char *)mi + q;
        q = (uint32_t)(z - mi) + 1;
        z = (const uint8_t *)memchr(mi + q, 0, modi - q);
        if (!z) break;
        m->obj = (const char *)mi + q;
        q = (uint32_t)(z - mi) + 1;
        pos = (q + 3) & ~3u;
        p->num_mods++;
    }

    /* section headers via the optional debug header */
    uint64_t dh = 64ull + modi + secc + secm + srci + tsm + ec;
    if (dbgh >= 12 && dh + dbgh <= n) {
        uint16_t sh = pdb_u16(d + dh + 10);
        if (sh != 0xFFFF) {
            uint32_t shn;
            const uint8_t *s = pdb_stream_get(p, sh, &shn);
            if (s && shn >= 40) {
                p->num_sects = shn / 40;
                p->sect_va = (uint32_t *)malloc(p->num_sects * sizeof *p->sect_va);
                if (p->sect_va)
                    for (uint32_t i = 0; i < p->num_sects; i++) p->sect_va[i] = pdb_u32(s + 40 * i + 12);
                else
                    p->num_sects = 0;
            }
        }
    }
    return 0;
}

static int read_tpi(pdb_file *p, char *err, size_t errsz)
{
    uint32_t n;
    const uint8_t *d = pdb_stream_get(p, 2, &n);
    if (!d || n < 56) return fail(err, errsz, "no TPI stream");
    uint32_t hdr = pdb_u32(d + 4);
    p->ti_begin = pdb_u32(d + 8);
    p->ti_end = pdb_u32(d + 12);
    uint32_t bytes = pdb_u32(d + 16);
    if (hdr > n || bytes > n - hdr || p->ti_end < p->ti_begin) return fail(err, errsz, "bad TPI header");
    p->tpi = d;
    p->tpi_size = hdr + bytes;
    uint32_t count = p->ti_end - p->ti_begin;
    p->ti_off = (uint32_t *)malloc((count + 1) * sizeof *p->ti_off);
    if (!p->ti_off) return fail(err, errsz, "out of memory");
    uint32_t pos = hdr, i = 0;
    while (i < count && pos + 4 <= p->tpi_size) {
        uint16_t len = pdb_u16(d + pos);
        if (len < 2 || pos + 2 + len > p->tpi_size) break;
        p->ti_off[i++] = pos;
        pos += 2u + len;
    }
    p->ti_end = p->ti_begin + i;
    return 0;
}

int pdb_open(pdb_file *p, const wchar_t *path, char *err, size_t errsz)
{
    memset(p, 0, sizeof *p);
    HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_RANDOM_ACCESS, NULL);
    if (f == INVALID_HANDLE_VALUE) return fail(err, errsz, "cannot open the PDB");
    LARGE_INTEGER sz;
    if (!GetFileSizeEx(f, &sz) || sz.QuadPart == 0) {
        CloseHandle(f);
        return fail(err, errsz, "cannot size the PDB");
    }
    HANDLE m = CreateFileMappingW(f, NULL, PAGE_READONLY, 0, 0, NULL);
    if (!m) {
        CloseHandle(f);
        return fail(err, errsz, "cannot map the PDB");
    }
    const void *v = MapViewOfFile(m, FILE_MAP_READ, 0, 0, 0);
    if (!v) {
        CloseHandle(m);
        CloseHandle(f);
        return fail(err, errsz, "cannot map the PDB");
    }
    p->hfile = f;
    p->hmap = m;
    p->base = (const uint8_t *)v;
    p->size = (size_t)sz.QuadPart;
    if (read_msf(p, err, errsz) || read_dbi(p, err, errsz) || read_tpi(p, err, errsz)) {
        pdb_close(p);
        return -1;
    }
    read_info(p);
    return 0;
}

void pdb_close(pdb_file *p)
{
    if (p->stream_cache)
        for (uint32_t s = 0; s < p->num_streams; s++) pdb_stream_release(p, s);
    free((void *)p->stream_blocks);
    free((void *)p->stream_cache);
    free(p->stream_owned);
    free(p->dir);
    free(p->mods);
    free(p->sect_va);
    free(p->ti_off);
    free(p->udt_hash);
    free(p->proc_ix);
    if (p->c13_cache) {
        pdb_c13_free((pdb_c13 *)p->c13_cache);
        free(p->c13_cache);
    }
    if (p->base) UnmapViewOfFile(p->base);
    if (p->hmap) CloseHandle((HANDLE)p->hmap);
    if (p->hfile) CloseHandle((HANDLE)p->hfile);
    memset(p, 0, sizeof *p);
}
