// vtable.h -- virtual function tables, in a compiled object and in the retail image (rule R13).
//
// Ours: a ??_7 symbol sits in a COMDAT .rdata section; every slot is four zero bytes with one DIR32 relocation that
// names the function. With /GR the section starts with a pointer to the RTTI complete object locator (??_R4), and
// the ??_7 symbol's value is 4.
//
// Retail: the data at the map's VA. Every slot holds the address of a function's incremental-linking thunk, and has
// a base relocation. The table ends at the first of:
//   - the next map symbol;
//   - a dword that is not a relocated pointer into code (alignment padding, or the ??_R4 pointer that precedes the
//     next vtable: that pointer has no map symbol of its own).
// The dword before the table is the RTTI pointer when it is a relocated pointer to a ??_R4 map symbol. A vtable
// COMDAT built with /GR has the selection "pick largest", so one /GR object among those that emit a class's vtable
// gives the linked table its RTTI pointer; the map's owner column names that object.
#pragma once
#include "coff.h"
#include "image.h"

typedef struct {
    const char *name;       // ours: the relocation's symbol. Retail: the first map symbol at the target, or NULL
    uint32_t target;        // the function's VA (ours: through the map; 0 when the map has no such name)
    uint32_t raw;           // retail: the slot's content (a thunk, or the function itself)
} VtSlot;

typedef struct {
    const char *name;       // the ??_7 symbol
    uint32_t va;            // retail only
    VEC(VtSlot) slots;
    const char *rtti;       // the ??_R4 symbol before the table, or NULL
} Vtable;

// True for a vtable symbol: "??_7<Class>@@6B@", or "??_7<Class>@@6B<Base>@@@" under multiple inheritance.
bool vtable_is_symbol(const char *name);
// True when the symbol is the vtable of the class (decorated class part equal, e.g. "TGO" or "?$TArray@H").
bool vtable_is_of_class(const char *name, const char *cls);

// Our vtable at symbol index sym. Slot targets are resolved through the map by name; a weak external (the vector
// deleting destructor ??_E, when the unit has no vector delete) falls back to its default symbol (??_G).
void vtable_from_object(const CoffObj *o, uint32_t sym, const MapFile *map, const char *owner, Vtable *out);
// Retail's vtable at a map symbol.
void vtable_from_retail(const PeImage *pe, const MapFile *map, const MapSym *ms, Vtable *out);
void vtable_free(Vtable *v);

typedef struct {
    bool count_differs;     // different slot counts
    bool rtti_differs;      // one side has an RTTI locator and the other has none, or they name different locators
    uint32_t slots_differ;  // slots present on both sides whose targets differ
} VtDiff;

// True when slot k agrees: both targets are known and equal. Names may differ (identical COMDAT folding, or the
// ??_E/??_G pair): the address decides.
bool vtable_slot_agrees(const Vtable *ours, const Vtable *retail, size_t k);
// Returns true when the tables agree in every respect.
bool vtable_compare(const Vtable *ours, const Vtable *retail, VtDiff *d);
// One line per slot: index, our target, retail's target, and "!=" where they differ. only_diff limits it to those.
void vtable_print_slots(FILE *f, const Vtable *ours, const Vtable *retail, const MapFile *map, bool only_diff);
