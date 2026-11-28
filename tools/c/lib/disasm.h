// disasm.h -- x86-32 disassembly (capstone) with map symbol names for branch and memory targets.
#pragma once
#include "image.h"

typedef struct {
    uint32_t va;
    uint8_t size;
    uint8_t bytes[16];
    char text[160];         // "mnemonic operands  ; symbol"
    uint32_t target;        // branch target or absolute memory operand, else 0
} Insn;

typedef VEC(Insn) InsnVec;

// The image whose incremental-linking thunks are named after their targets (optional).
void disasm_set_image(const PeImage *pe);
// Disassembles size bytes at va. Symbol names come from map (may be NULL).
void disasm_x86(const uint8_t *code, uint32_t size, uint32_t va, const MapFile *map, InsnVec *out);
// Prints "va: bytes  text" lines.
void disasm_print(FILE *f, const InsnVec *v);
// Side by side: ours (left) against retail (right), '|' marking differing rows. Returns the differing row count.
int disasm_print_diff(FILE *f, const InsnVec *ours, const InsnVec *retail);
