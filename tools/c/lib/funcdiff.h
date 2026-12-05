// funcdiff.h -- one compiled function against its retail copy, instruction by instruction.
//
// Both sides are decoded (capstone) and normalised, so that these do not count as differences: the frame size, the
// offsets of locals, branch distances, and relocated addresses. Call and data targets are compared by the retail
// address they resolve to: ours through the object's relocations and the map, retail's through the operand and the
// incremental-linking table. The two sequences are then aligned (a weighted longest common subsequence), so a
// difference early in the function does not hide the calls that only one side makes.
#pragma once
#include "coff.h"
#include "image.h"

typedef enum {
    FD_SAME,            // no difference at this level (what is left is a referent, a funclet or a table: see match)
    FD_FRAME,           // the instructions agree and the frame sizes differ
    FD_SLOTS,           // the instructions and the frame size agree; locals sit at other offsets
    FD_CALLS,           // the first difference is a call that only one side makes
    FD_OPERAND,         // the same instructions; a member offset, an immediate or a referent differs
    FD_SHAPE,           // anything else
    FD_NCLASS
} FdClass;

const char *fd_class_name(FdClass c);

// A number or an address in an operand.
typedef enum {
    FV_NONE,
    FV_NUM,             // a plain number
    FV_LOCAL,           // an address inside the function (a label or a jump table)
    FV_VA,              // a retail address: a map symbol, plus an offset
    FV_NAME,            // ours: a symbol the map does not have (it decorates differently, or is not retail's)
    FV_ANON,            // ours: unnamed or file-static data or code, which the map does not list
} FvKind;

typedef struct {
    FvKind kind;
    int64_t num;        // the number, or an offset from the function's start (FV_LOCAL)
    uint32_t va;        // FV_VA; a function's own address, never its thunk's
    const char *name;   // FV_NAME, FV_ANON: the object's symbol
} FdVal;

typedef struct {
    uint32_t off;       // from the function's start
    uint16_t id;        // capstone's instruction id
    uint8_t size;
    bool call, jump;
    bool slot;          // a memory operand is a local of the frame
    int32_t slot_off;   // its offset from ebp (or esp)
    uint16_t base;      // the memory operand's base register, when it is not a local
    FdVal disp, imm;    // the memory operand's displacement (not a local's), and the immediate
    uint32_t shape;     // hash: mnemonic, operand kinds, sizes and registers
    uint32_t loose;     // the same without the registers
    uint16_t reg_dst, reg_src;  // a register the instruction loads, or stores to memory or a local (0: none)
    char text[72];
} FdInsn;

typedef struct {
    VEC(FdInsn) ins;    // without the instruction that allocates the frame and the "mov esp,ebp" that drops it
    int32_t frame;      // bytes of locals the prologue reserves; -1 when it was not recognised
    bool framed;        // push ebp; mov ebp,esp
    bool aligned;       // and esp,-N
} FdCode;

// An object whose functions are read: the extent of each, and the map address of each symbol once it was looked up.
typedef struct {
    const CoffObj *obj;
    const MapFile *map;
    const char *owner;      // the unit's object in the map (for anonymous namespaces)
    uint32_t *end;          // per symbol: where its function ends in the section; 0 when it is not a function
    uint32_t *va;           // per symbol: its map address; 0 none, 0xffffffff not looked up yet
} FdObj;

void fd_obj_init(FdObj *f, const CoffObj *o, const MapFile *map, const char *owner);
void fd_obj_free(FdObj *f);
// The symbol's map address, or 0.
uint32_t fd_sym_va(FdObj *f, uint32_t sym);

// Decodes the object's function at symbol index sym.
void fd_decode_ours(FdObj *f, uint32_t sym, FdCode *out);
// Decodes retail's function at va.
void fd_decode_retail(const PeImage *pe, const MapFile *map, uint32_t va, FdCode *out);
// Decodes bytes that carry no relocations and no map (a check's own code); va is where they would sit.
void fd_decode_raw(const uint8_t *code, uint32_t size, FdCode *out);
void fd_code_free(FdCode *c);

// One step of the alignment: an instruction of ours (a) and of retail (b); -1 when the other side has none.
typedef struct {
    int32_t a, b;
    uint8_t kind;       // FdPair
} FdStep;
typedef enum { FP_EQUAL, FP_VALUE, FP_LOOSE, FP_ONLY } FdPair; // equal; same shape but a value differs; other registers;
                                                               // on one side only

typedef struct {
    FdClass cls;
    VEC(FdStep) steps;
    uint32_t same;      // instructions paired as FP_EQUAL
    int32_t first;      // the first step that differs, or -1
    uint32_t slots_moved; // paired locals whose offsets differ once the frame-size difference is taken off
    bool branch;        // every instruction agrees, but a branch goes elsewhere
} FdDiff;

void fd_compare(const FdCode *ours, const FdCode *retail, FdDiff *out);
void fd_diff_free(FdDiff *d);

// True when two operand values name the same thing.
bool fd_val_equal(const FdVal *ours, const FdVal *retail);
// "0x71", "gGame", "?Foo@TBar@@...": for messages. Returns buf.
const char *fd_val_text(const FdVal *v, const MapFile *map, char *buf, size_t n);
// Only the frame of our function at sym (instructions stay empty).
void fd_ours_frame(FdObj *f, uint32_t sym, FdCode *out);
