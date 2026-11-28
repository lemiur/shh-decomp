/* shhpdb: a reader for MSF 7.00 program databases (the Xbox 360 evidence PDB).
 * Self-contained: C17, the C library and Win32 only. All PDB structures are little-endian. */
#ifndef SHH_PDB_H
#define SHH_PDB_H

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

/* ---- string builder (always NUL-terminated) ------------------------------------------------ */
typedef struct sb {
    char *p;
    size_t n, cap;
} sb;

void sb_free(sb *b);
void sb_clear(sb *b);
void sb_reserve(sb *b, size_t extra);
void sb_putn(sb *b, const char *s, size_t n);
void sb_puts(sb *b, const char *s);
void sb_putc(sb *b, char c);
void sb_printf(sb *b, const char *fmt, ...);
void sb_vprintf(sb *b, const char *fmt, va_list ap);
const char *sb_str(sb *b);
void sb_set(sb *b, const char *s);

/* ---- little-endian reads -------------------------------------------------------------------- */
static inline uint16_t pdb_u16(const uint8_t *p) { return (uint16_t)(p[0] | (p[1] << 8)); }
static inline uint32_t pdb_u32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

/* A bounded cursor over a record. Reads past the end yield zero and set `bad`. */
typedef struct pdb_cur {
    const uint8_t *p, *end;
    int bad;
} pdb_cur;

uint8_t cur_u8(pdb_cur *c);
uint16_t cur_u16(pdb_cur *c);
uint32_t cur_u32(pdb_cur *c);
/* A CodeView numeric leaf. Returns the value; *is_signed tells how to print it. */
uint64_t cur_numeric(pdb_cur *c, int *is_signed);
/* A NUL-terminated name, or a length-prefixed one when `st` is set. Copies into tmp only when
 * the name is not terminated inside the record or is length-prefixed. */
const char *cur_name(pdb_cur *c, int st, sb *tmp);
void cur_skip(pdb_cur *c, size_t n);

/* ---- the PDB ------------------------------------------------------------------------------- */
typedef struct pdb_module {
    uint32_t index;       /* 0-based DBI module index */
    uint16_t sym_stream;  /* 0xFFFF: none */
    uint32_t sym_bytes;   /* symbols, including the 4-byte signature */
    uint32_t c11_bytes;
    uint32_t c13_bytes;
    uint16_t contrib_section;
    uint32_t contrib_offset, contrib_size;
    const char *name; /* module name (the .obj path, or the import name) */
    const char *obj;  /* obj file name (the .lib path for library members) */
} pdb_module;

typedef struct pdb_udt_hash_entry {
    const char *key;
    uint32_t ti;
} pdb_udt_hash_entry;

typedef struct pdb_file {
    /* the mapped file */
    void *hfile, *hmap;
    const uint8_t *base;
    size_t size;
    /* MSF */
    uint32_t block_size, num_blocks;
    uint8_t *dir;
    uint32_t num_streams;
    const uint8_t *stream_sizes;   /* u32[num_streams] inside dir */
    const uint8_t **stream_blocks; /* per stream: u32[] inside dir */
    const uint8_t **stream_cache;  /* full stream contents, loaded on demand */
    uint8_t *stream_owned;
    /* PDB info */
    uint32_t pdb_version, pdb_age;
    uint8_t guid[16];
    uint32_t names_stream;
    const uint8_t *names; /* /names string buffer */
    uint32_t names_size;
    /* DBI */
    uint16_t machine;
    uint16_t gsym_stream, psym_stream, symrec_stream;
    pdb_module *mods;
    uint32_t num_mods;
    uint32_t num_sects;
    uint32_t *sect_va; /* section virtual addresses, from the section header stream */
    /* TPI */
    const uint8_t *tpi;      /* the whole TPI stream */
    uint32_t tpi_size;
    uint32_t ti_begin, ti_end;
    uint32_t *ti_off;        /* record offset (of the length field) per type index */
    pdb_udt_hash_entry *udt_hash;
    uint32_t udt_hash_cap;
} pdb_file;

/* Opens and maps the PDB, reads the MSF directory, PDB info, /names, DBI and the TPI index.
 * Returns 0 on success; on failure writes a message into err. */
int pdb_open(pdb_file *p, const wchar_t *path, char *err, size_t errsz);
void pdb_close(pdb_file *p);

uint32_t pdb_stream_size(const pdb_file *p, uint32_t s);
/* Copies [off, off+len) of stream s into dst; returns the number of bytes copied. */
uint32_t pdb_stream_read(const pdb_file *p, uint32_t s, uint32_t off, uint32_t len, void *dst);
/* The whole stream, mapped directly when its blocks are contiguous, else assembled once. */
const uint8_t *pdb_stream_get(pdb_file *p, uint32_t s, uint32_t *size);
/* Drops an assembled copy of a stream (for one-pass scans over many streams). */
void pdb_stream_release(pdb_file *p, uint32_t s);

/* A string from the /names stream, or NULL. */
const char *pdb_names_str(const pdb_file *p, uint32_t off);
/* RVA of section:offset, or 0 when unknown. */
uint32_t pdb_rva(const pdb_file *p, uint16_t sect, uint32_t off);

/* ---- types (TPI) --------------------------------------------------------------------------- */
enum {
    LF_VTSHAPE = 0x000a,
    LF_LABEL = 0x000e,
    LF_ENUMERATE_ST = 0x0403,
    LF_MODIFIER = 0x1001,
    LF_POINTER = 0x1002,
    LF_ARRAY_ST = 0x1003,
    LF_CLASS_ST = 0x1004,
    LF_STRUCTURE_ST = 0x1005,
    LF_UNION_ST = 0x1006,
    LF_ENUM_ST = 0x1007,
    LF_PROCEDURE = 0x1008,
    LF_MFUNCTION = 0x1009,
    LF_ARGLIST = 0x1201,
    LF_FIELDLIST = 0x1203,
    LF_DERIVED = 0x1204,
    LF_BITFIELD = 0x1205,
    LF_METHODLIST = 0x1206,
    LF_BCLASS = 0x1400,
    LF_VBCLASS = 0x1401,
    LF_IVBCLASS = 0x1402,
    LF_FRIENDFCN_ST = 0x1403,
    LF_INDEX = 0x1404,
    LF_MEMBER_ST = 0x1405,
    LF_STMEMBER_ST = 0x1406,
    LF_METHOD_ST = 0x1407,
    LF_NESTTYPE_ST = 0x1408,
    LF_VFUNCTAB = 0x1409,
    LF_FRIENDCLS = 0x140a,
    LF_ONEMETHOD_ST = 0x140b,
    LF_VFUNCOFF = 0x140c,
    LF_NESTTYPEEX_ST = 0x140d,
    LF_ENUMERATE = 0x1502,
    LF_ARRAY = 0x1503,
    LF_CLASS = 0x1504,
    LF_STRUCTURE = 0x1505,
    LF_UNION = 0x1506,
    LF_ENUM = 0x1507,
    LF_FRIENDFCN = 0x150c,
    LF_MEMBER = 0x150d,
    LF_STMEMBER = 0x150e,
    LF_METHOD = 0x150f,
    LF_NESTTYPE = 0x1510,
    LF_ONEMETHOD = 0x1511,
    LF_NESTTYPEEX = 0x1512,
    LF_INTERFACE = 0x1519,
    LF_VFTABLE = 0x151d,
};

/* CV_prop_t */
enum { PROP_PACKED = 0x1, PROP_FWDREF = 0x80, PROP_SCOPED = 0x100, PROP_UNIQUENAME = 0x200 };

/* A type record: kind and the bytes after the kind field. */
typedef struct pdb_type {
    uint16_t kind;
    const uint8_t *data;
    uint32_t len;
} pdb_type;

int pdb_type_get(const pdb_file *p, uint32_t ti, pdb_type *out);
const char *pdb_leaf_name(uint16_t kind);

/* A class, structure, interface, union or enum header. */
typedef struct pdb_udt {
    uint32_t ti;
    uint16_t kind; /* LF_CLASS, LF_STRUCTURE, LF_INTERFACE, LF_UNION or LF_ENUM (ST forms mapped) */
    uint16_t count, prop;
    uint32_t field, derived, vshape, utype;
    uint64_t size;
    const char *name, *unique;
    sb tmp_name, tmp_unique; /* owned only for ST names */
} pdb_udt;

/* Fills u when ti is a UDT or enum; returns 0 otherwise. Free with pdb_udt_free. */
int pdb_udt_read(const pdb_file *p, uint32_t ti, pdb_udt *u);
void pdb_udt_free(pdb_udt *u);
/* The definition of a forward reference (or ti itself). */
uint32_t pdb_resolve_fwd(pdb_file *p, uint32_t ti);
/* Size of a type in bytes, 0 when unknown. */
uint64_t pdb_type_size(pdb_file *p, uint32_t ti);
/* Appends "TYPE INNER" spelled as a C++ declaration (INNER may be empty for an abstract type). */
void pdb_fmt_decl(pdb_file *p, uint32_t ti, const char *inner, sb *out);
/* Appends the parameter list of an LF_ARGLIST, without parentheses. */
void pdb_fmt_args(pdb_file *p, uint32_t arglist, sb *out);
/* A primitive type's spelling, or NULL. */
const char *pdb_prim_name(uint32_t ti);

/* Prints a C++ declaration of the UDT or enum at ti. */
void pdb_print_udt(pdb_file *p, uint32_t ti, sb *out);
/* Formats a function type (LF_PROCEDURE / LF_MFUNCTION) as a signature named `name`. */
void pdb_fmt_signature(pdb_file *p, uint32_t ti, const char *name, sb *out);

/* ---- symbols ------------------------------------------------------------------------------- */
enum {
    S_END = 0x0006,
    S_FRAMEPROC = 0x1012,
    S_OBJNAME = 0x1101,
    S_THUNK32 = 0x1102,
    S_BLOCK32 = 0x1103,
    S_LABEL32 = 0x1105,
    S_REGISTER = 0x1106,
    S_CONSTANT = 0x1107,
    S_UDT = 0x1108,
    S_BPREL32 = 0x110b,
    S_LDATA32 = 0x110c,
    S_GDATA32 = 0x110d,
    S_PUB32 = 0x110e,
    S_LPROC32 = 0x110f,
    S_GPROC32 = 0x1110,
    S_REGREL32 = 0x1111,
    S_LTHREAD32 = 0x1112,
    S_GTHREAD32 = 0x1113,
    S_COMPILE2 = 0x1116,
    S_PROCREF = 0x1125,
    S_DATAREF = 0x1126,
    S_LPROCREF = 0x1127,
    S_SEPCODE = 0x1132,
    S_COMPILE3 = 0x113c,
    S_LOCAL = 0x113e,
    S_LPROC32_ID = 0x1146,
    S_GPROC32_ID = 0x1147,
    S_INLINESITE = 0x114d,
    S_INLINESITE_END = 0x114e,
    S_PROC_ID_END = 0x114f,
    /* the _ST forms (length-prefixed names) */
    S_REGISTER_ST = 0x1001,
    S_CONSTANT_ST = 0x1002,
    S_UDT_ST = 0x1003,
    S_BPREL32_ST = 0x1006,
    S_LDATA32_ST = 0x1007,
    S_GDATA32_ST = 0x1008,
    S_PUB32_ST = 0x1009,
    S_LPROC32_ST = 0x100a,
    S_GPROC32_ST = 0x100b,
    S_REGREL32_ST = 0x100c,
    S_BLOCK32_ST = 0x0207,
};

const char *pdb_sym_kind_name(uint16_t kind);
/* Iterates the records of a symbol buffer: *pos is the offset of the record (its length field). */
int pdb_sym_next(const uint8_t *buf, uint32_t size, uint32_t *pos, uint16_t *kind, const uint8_t **rec,
                 uint32_t *reclen);
/* PowerPC CodeView register name. */
const char *pdb_reg_name(uint16_t reg, char *tmp, size_t tmpsz);

/* ---- C13 line information ------------------------------------------------------------------ */
enum { DEBUG_S_SYMBOLS = 0xf1, DEBUG_S_LINES = 0xf2, DEBUG_S_STRINGTABLE = 0xf3, DEBUG_S_FILECHKSMS = 0xf4 };

typedef struct pdb_c13 {
    const uint8_t *data;
    uint32_t size;
    const uint8_t *chk; /* the file checksum subsection */
    uint32_t chk_size;
    uint8_t *owned;
} pdb_c13;

/* Reads a module's C13 line bytes. Returns 0 when there are none. */
int pdb_c13_load(const pdb_file *p, const pdb_module *m, pdb_c13 *c);
void pdb_c13_free(pdb_c13 *c);
/* Iterates subsections. */
int pdb_c13_next(const pdb_c13 *c, uint32_t *pos, uint32_t *type, const uint8_t **data, uint32_t *len);
/* The source file name for a checksum-subsection offset, or NULL. */
const char *pdb_c13_file(const pdb_file *p, const pdb_c13 *c, uint32_t chk_off);

/* ---- a small regex (ERE subset: . [] [^] * + ? {m,n} | () ^ $ \d \w \s, escapes) ---------- */
typedef struct pdb_rx pdb_rx;
pdb_rx *pdb_rx_compile(const char *pat, int icase);
int pdb_rx_search(const pdb_rx *rx, const char *s);
void pdb_rx_free(pdb_rx *rx);

#endif
