// coff.h -- x86 COFF object files as VC8's cl writes them (the classic header; /bigobj is rejected).
#pragma once
#include "util.h"

enum {
    REL_I386_DIR32 = 0x06,
    REL_I386_DIR32NB = 0x07,
    REL_I386_SECTION = 0x0a,
    REL_I386_SECREL = 0x0b,
    REL_I386_REL32 = 0x14,
};

typedef struct {
    uint32_t va;            // offset in the section
    uint32_t sym;           // symbol table index
    uint16_t type;
} CoffReloc;

typedef struct {
    char *name;
    uint32_t size, flags;
    const uint8_t *data;    // NULL for uninitialised data
    CoffReloc *rel;         // sorted by offset in the section
    uint32_t nrel;
    uint8_t comdat_sel;     // from the section symbol's aux record; 0 when not COMDAT
} CoffSection;

typedef struct {
    char *name;
    uint32_t value;
    int16_t section;        // 1-based; 0 undefined, -1 absolute, -2 debug
    uint16_t type;
    uint8_t storage;        // IMAGE_SYM_CLASS_*
    uint8_t naux;
    int64_t weak_default;   // a weak external's default symbol (table index), else -1
} CoffSym;

typedef struct {
    uint8_t *data;
    size_t size;
    CoffSection *sec;       // index 0 is section 1
    int nsec;
    CoffSym *sym;           // one entry per table slot; aux slots have name NULL
    uint32_t nsym;
} CoffObj;

bool coff_load(CoffObj *o, const char *path, char *err, size_t errsize);
void coff_free(CoffObj *o);
bool coff_sym_is_func(const CoffSym *s);   // complex type "function"
// Finds a defined symbol by name; returns its index or -1.
int64_t coff_find(const CoffObj *o, const char *name);
// The relocation that patches offset va of a section, or NULL.
const CoffReloc *coff_reloc_at(const CoffSection *s, uint32_t va);
// Index of the first relocation at or after va, or nrel.
uint32_t coff_reloc_lower_bound(const CoffSection *s, uint32_t va);
// The initial value of a defined 32-bit variable. False when the symbol is missing or lies in uninitialised data.
bool coff_sym_u32(const CoffObj *o, const char *name, uint32_t *out);
