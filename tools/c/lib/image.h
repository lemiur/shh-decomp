// image.h -- the retail PE image (sections, VA mapping, base relocations) and its MSVC .map file.
#pragma once
#include "util.h"

typedef struct {
    char name[9];
    uint32_t va, vsize, raw_off, raw_size, flags;
} PeSection;

typedef struct {
    uint8_t *data;          // the whole file
    size_t size;
    uint32_t image_base, timestamp;
    uint16_t machine;
    PeSection *sec;
    int nsec;
    uint32_t *reloc_va;     // sorted VAs of HIGHLOW base relocations
    size_t nreloc;
    // The incremental-linking table: "jmp rel32" thunks at the start of the first code section. Every call and every
    // address of a function goes through its thunk. Sorted by target.
    uint32_t *ilt_target, *ilt_thunk;
    size_t nilt;
    uint32_t ilt_start, ilt_end;   // the table's VA range
} PeImage;

void pe_load(PeImage *pe, const char *path);
// File offset of a VA, or -1 when the VA has no file bytes.
int64_t pe_va_to_off(const PeImage *pe, uint32_t va);
const PeSection *pe_section_of(const PeImage *pe, uint32_t va);
bool pe_has_reloc(const PeImage *pe, uint32_t va);
// The thunk that jumps to a function, or 0 when it has none.
uint32_t pe_thunk_for(const PeImage *pe, uint32_t target);
// The function a thunk jumps to, or 0 when va is not a thunk.
uint32_t pe_thunk_target(const PeImage *pe, uint32_t va);
bool pe_is_code(const PeImage *pe, uint32_t va);

// One public symbol of the map ("Publics by Value").
typedef struct {
    uint32_t va;
    char *name;             // decorated name as the map prints it
    char *owner;            // "lib:obj" or "obj"
    bool is_func, is_inline;
} MapSym;

typedef struct {
    MapSym *sym;            // sorted by VA, then by file order
    size_t nsym;
    StrMap by_name;         // name -> index of its first entry
    uint32_t timestamp, base;
} MapFile;

void map_load(MapFile *m, const char *path);
// Index of the first symbol at va, or -1.
int64_t map_find_va(const MapFile *m, uint32_t va);
// Index of the last symbol with VA <= va, or -1.
int64_t map_floor(const MapFile *m, uint32_t va);
const MapSym *map_find_name(const MapFile *m, const char *name);
// The function symbol at va (the first one marked 'f'), or NULL.
const MapSym *map_func_at(const MapFile *m, uint32_t va);
// The VA where the next symbol after va starts (the end of va's gap), or 0.
uint32_t map_next_va(const MapFile *m, uint32_t va);
// True when the owner has no "lib:" prefix: an object linked directly, i.e. the game's own code.
bool map_owner_is_game(const char *owner);
// The byte extent of the function symbol at index i: the gap to the next symbol, trailing int3 padding removed.
// An upper bound, because file-static functions are not in the map.
uint32_t map_func_extent(const MapFile *m, const PeImage *pe, size_t i);
