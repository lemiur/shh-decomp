// rulecheck.h -- the rule checker's checks (decomp-code-rules), shared by `rules` and `report`.
// [match] findings make the function they fall in MATCH-PENDING:
//   R1  a type defined in more than one file
//   R2  an extern variable declared in a unit (.cpp), or in more than one header
//   R4  offset casts: (char*)this + N, *(T*)((char*)p + N), reinterpret_cast<char*>(this)
//   R17 fake code: volatile (unless the line says "// hardware"), #pragma optimize
//   R18 assembly bodies: __asm, _asm, _emit
// Advisory (open work, not a failed match): R7 placeholder names (unk, field_, sub_, FUN_, local_, var_, param_, DAT_).
// R13 (real vtables) is checked by `vtables`, not here.
//
// Vendored third-party files (owner ruling 2026-11-28, "check only our changes"): config\vendored.tsv names each
// one with its upstream reference, a file below the main checkout ("ref\lzo-2.02\minilzo\minilzo.c") or a git
// object ("git:ref\tremor@a2e192f:codebook.c": repository below the main checkout, revision, path). Such a file
// is checked like any other, then compared line by line with its reference: a finding on a line that upstream has
// unchanged goes to `upstream` instead of `findings`, so it flags no function. A reference that cannot be read
// suppresses nothing: every finding stays, and a warning names the file.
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
    char *src;              // repo-relative, "\"-separated
    char *reference;        // as config\vendored.tsv spells it
} RuleVendored;

typedef struct {
    VEC(RuleFinding) findings;  // in the order the files were checked
    AnnVec anns;                // every marker of every file (rulecheck_project)
    StrMap types, externs;      // R1 and R2: name -> index into where (the first definition seen)
    VEC(RuleWhere) where;
    VEC(RuleFinding) upstream;  // findings on lines a vendored file has unchanged from its reference: not reported
    StrVec warnings;            // one per vendored file whose reference could not be used
    VEC(RuleVendored) vendored; // config\vendored.tsv, read on first use
    bool vendored_read;
    bool check_references;      // set before checking: read every vendored file's reference, not only those a
                                // finding hangs on, so that each unusable one gets its warning
} RuleCheck;                    // zero-initialise, then set check_references if wanted

// Checks one file and appends its findings. R1 and R2 compare against the files checked before it.
void rulecheck_file(RuleCheck *rc, const Project *p, const char *rel, bool advisory);
// Checks every header and every unit, and scans their markers into rc->anns.
void rulecheck_project(RuleCheck *rc, const Project *p, bool advisory);
// The function a finding falls in: the last FUNCTION or STUB marker at or above it in the same file, or NULL
// (file scope).
const Annotation *rulecheck_function(const RuleCheck *rc, const RuleFinding *f);
// The claimed functions that have a [match] finding: keys "0x<va>" (8 hex digits), value 1.
void rulecheck_flagged(const RuleCheck *rc, StrMap *out);
