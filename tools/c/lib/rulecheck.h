// rulecheck.h -- the rule checker's checks (decomp-code-rules), shared by `rules` and `report`.
// [match] findings make the function they fall in MATCH-PENDING:
//   R1  a type defined in more than one file
//   R2  an extern variable declared in a unit (.cpp), or in more than one header
//   R4  offset casts: (char*)this + N, *(T*)((char*)p + N), reinterpret_cast<char*>(this)
//   R17 fake code: volatile (unless the line says "// hardware"), #pragma optimize
//   R18 assembly bodies: __asm, _asm, _emit
// Advisory (open work, not a failed match): R7 placeholder names (unk, field_, sub_, FUN_, local_, var_, param_, DAT_).
// R13 (real vtables) is not checked mechanically yet.
#pragma once
#include "project.h"

typedef struct {
    char *file;             // repo-relative
    int line;
    const char *rule;       // "R4"
    bool match_tier;        // false: advisory
    char *msg;
} RuleFinding;

typedef struct {
    char *file;
    int line;
} RuleWhere;

typedef struct {
    VEC(RuleFinding) findings;  // in the order the files were checked
    AnnVec anns;                // every marker of every file (rulecheck_project)
    StrMap types, externs;      // R1 and R2: name -> index into where (the first definition seen)
    VEC(RuleWhere) where;
} RuleCheck;                    // zero-initialise

// Checks one file and appends its findings. R1 and R2 compare against the files checked before it.
void rulecheck_file(RuleCheck *rc, const Project *p, const char *rel, bool advisory);
// Checks every header and every unit, and scans their markers into rc->anns.
void rulecheck_project(RuleCheck *rc, const Project *p, bool advisory);
// The function a finding falls in: the last FUNCTION or STUB marker at or above it in the same file, or NULL
// (file scope).
const Annotation *rulecheck_function(const RuleCheck *rc, const RuleFinding *f);
// The claimed functions that have a [match] finding: keys "0x<va>" (8 hex digits), value 1.
void rulecheck_flagged(const RuleCheck *rc, StrMap *out);
