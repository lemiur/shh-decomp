// ledger.h -- config/ledger.tsv, the versioned record of every annotated function's score: now, the best for
// its current source text, and the best ever with the commit that reached it. One row per function, sorted by
// VA, so that merges conflict per row:
//   va  unit  name  kind  status  current  best  historical  historical_rev  body_hash
#pragma once
#include "project.h"
#include "compare.h"

#define LEDGER_HEADER "va\tunit\tname\tkind\tstatus\tcurrent\tbest\thistorical\thistorical_rev\tbody_hash"
#define LEDGER_EXACT 10000      // scores are hundredths of a percent

typedef struct {
    uint32_t va;
    char *unit;             // the unit that compiles the function, repo-relative with forward slashes
    char *name;             // decorated name
    char *kind;             // FUNCTION | STUB
    char *status;           // MATCH | PENDING (exact bytes, fails a [match] rule) | DIFF | MISSING | ERROR |
                            // ABSENT (no marker in this tree any more)
    int current;            // the score of this run
    int best;               // the best score of the current body_hash; starts again when the hash changes
    int historical;         // the best score ever
    char *historical_rev;   // the commit at which historical was reached ("<rev>+dirty": uncommitted source)
    char *body_hash;        // 16 hex digits; "-" when ABSENT
    bool seen;              // recorded by this run (not stored)
    bool is_new;            // created by this run (not stored)
} LedgerRow;

typedef struct {
    VEC(LedgerRow) rows;
    StrMap by_va;           // "%08x" -> row index
} Ledger;                   // zero-initialise

// One function as this run saw it.
typedef struct {
    uint32_t va;
    const char *unit, *name, *kind, *status;
    int score;
    const char *body_hash;
} LedgerObs;

// Reads the ledger; a missing file is an empty ledger. Dies on a malformed row, a repeated VA or a leftover
// merge-conflict marker, naming the line.
void ledger_load(Ledger *l, const char *path);
// Writes the header and every row, sorted by VA.
bool ledger_save(Ledger *l, const char *path);
LedgerRow *ledger_find(Ledger *l, uint32_t va);
// Records one function: sets current, restarts or raises best, raises historical (stamping rev). Returns false,
// keeping the better of the two, when this run already recorded the VA.
bool ledger_record(Ledger *l, const LedgerObs *o, const char *rev);
// After every function is recorded: rows this run did not see become ABSENT (current and best 0). Their
// historical score stays, so a deleted function that once matched is a lost match. Returns their count.
size_t ledger_finish(Ledger *l);

// A comparison result as a ledger score: LEDGER_EXACT only for MATCH; anything else is capped at 9999.
int ledger_score(const FuncResult *r);
// The run's revision stamp: HEAD, with "+dirty" when src, include or the contract have uncommitted changes.
char *ledger_rev(const Project *p);

// Scans one file's markers into anns and gives each a body hash (hashes[i] belongs to anns[i]): SHA-256, cut to
// 16 hex digits, of the source text from the marker's line to the next marker's line or the end of the file,
// with the marker comments themselves and all whitespace outside string and character literals removed. So moving
// a function, re-laying it out or changing STUB to FUNCTION keeps its hash.
void ledger_body_hashes(const Project *p, const char *rel, AnnVec *anns, StrVec *hashes);
