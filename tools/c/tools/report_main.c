// report -- the project's two numbers, from a full build (every unit, as `match --all`) and the rule checker:
//   matched under the rules   FUNCTION-claimed functions that are MATCH, have no [match] finding and no
//                             "// MATCH-PENDING:" marker
//   bytes matched             every FUNCTION-claimed function that is MATCH, with the byte count
// plus the STUB counts, a row per unit, and the lost matches of config/ledger.tsv (lib/ledger.h).
//   report [--write] [-j N]      --write updates the ledger
// The numbers come from the comparator; only `gate` on a committed tree banks them. Exit 1 when a unit fails to
// compile.
#include "unitrun.h"
#include "rulecheck.h"
#include "ledger.h"

#include <stdlib.h>
#include <string.h>

typedef struct {
    int claimed, matched, pending, stubs, stubs_matched;
} Tally;

// The markers of one source file with their body hashes.
typedef struct {
    AnnVec anns;
    StrVec hashes;
} FileHashes;

static StrMap g_file_index;
static VEC(FileHashes) g_files;

static const char *body_hash_of(const Project *p, const Annotation *a)
{
    int64_t i;
    if (!strmap_get(&g_file_index, a->file, &i)) {
        FileHashes fh = {0};
        ledger_body_hashes(p, a->file, &fh.anns, &fh.hashes);
        VEC_PUSH(g_files, fh);
        i = (int64_t)g_files.len - 1;
        strmap_put(&g_file_index, a->file, i);
    }
    const FileHashes *fh = &g_files.data[i];
    for (size_t k = 0; k < fh->anns.len; k++)
        if (fh->anns.data[k].line == a->line && fh->anns.data[k].va == a->va) return fh->hashes.data[k];
    die("%s:%d: marker 0x%08x not found again", a->file, a->line, a->va);
    return NULL;
}

// The decorated name: the one found in the object, else the map's symbol at the VA (a unit that failed to compile),
// or the name a static marker gives.
static const char *func_name(const MapFile *map, const UnitFunc *f)
{
    if (f->res.name) return f->res.name;
    if (f->ann.static_name) return f->ann.static_name;
    int64_t mi = map_find_va(map, f->ann.va);
    return mi >= 0 ? map->sym[mi].name : "?";
}

static char *slashed(const char *path)
{
    char *s = xstrdup(path);
    for (char *c = s; *c; c++)
        if (*c == '\\') *c = '/';
    return s;
}

static void print_row(const LedgerRow *r, int a, const char *a_name, int b, const char *b_name, bool show_rev)
{
    printf("  0x%08x  %s %3d.%02d  %s %3d.%02d", r->va, a_name, a / 100, a % 100, b_name, b / 100, b % 100);
    if (show_rev) printf(" @ %.12s%s", r->historical_rev, strstr(r->historical_rev, "+dirty") ? "+dirty" : "");
    printf("  %s (%s)%s\n", r->name, r->unit, !strcmp(r->status, "ABSENT") ? " [no marker now]" : "");
}

int main(int argc, char **argv)
{
    set_tool_name("report");
    bool write = false;
    int jobs = 0;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--write")) write = true;
        else if (!strcmp(argv[i], "-j") && i + 1 < argc) jobs = atoi(argv[++i]);
        else if (starts_with(argv[i], "-j") && argv[i][2]) jobs = atoi(argv[i] + 2);
        else { fprintf(stderr, "usage: report [--write] [-j N]\n"); return 2; }
    }
    if (jobs < 1) jobs = cpu_count();
    Project p;
    project_load(&p);
    PeImage pe;
    MapFile map;
    project_load_retail(&p, &pe, &map);
    // Every unit is built afresh in this run's own folder, so that two reports do not collide; the objects and logs
    // are then moved to build\report.
    char *bdir = project_path(&p, "build\\report");
    RunContext c;
    runctx_init(&c, &p, &pe, &map, bdir);
    c.work_dir = run_dir(bdir);
    StrVec units = {0};
    project_units(&p, &units);
    UnitRun *runs = xcalloc(units.len, sizeof(UnitRun));
    UnitJob *job = xcalloc(units.len, sizeof(UnitJob));
    for (size_t i = 0; i < units.len; i++) {
        UnitJob j = {&c, units.data[i], &runs[i]};
        job[i] = j;
    }
    unit_run_jobs(job, units.len, jobs);

    // The rule checker: a claimed function with a [match] finding is MATCH-PENDING, as one with the marker is.
    RuleCheck rc = {0};
    rulecheck_project(&rc, &p, false);
    StrMap flagged = {0};
    rulecheck_flagged(&rc, &flagged);
    int match_findings = 0;
    for (size_t i = 0; i < rc.findings.len; i++) match_findings += rc.findings.data[i].match_tier;

    char *ledger_path = project_path(&p, "config\\ledger.tsv");
    Ledger ledger = {0};
    ledger_load(&ledger, ledger_path);
    size_t rows_before = ledger.rows.len;
    char *rev = ledger_rev(&p);

    size_t unit_w = 4;
    for (size_t i = 0; i < units.len; i++)
        if (strlen(units.data[i]) > unit_w) unit_w = strlen(units.data[i]);
    printf("%-*s %8s %8s %8s %8s %8s\n", (int)unit_w, "unit", "claimed", "matched", "pending", "stubs", "stub-ok");
    Tally total = {0};
    uint64_t bytes_matched = 0, bytes_clean = 0;
    int compile_fail = 0, stub_status[4] = {0};
    for (size_t i = 0; i < units.len; i++) {
        UnitRun *u = &runs[i];
        Tally t = {0};
        char *unit_slashed = slashed(u->unit);
        compile_fail += u->compile_code != 0;
        for (size_t k = 0; k < u->funcs.len; k++) {
            const UnitFunc *f = &u->funcs.data[k];
            bool claim = f->ann.kind == ANN_FUNCTION, match = f->res.status == CMP_MATCH;
            char key[32];
            snprintf(key, sizeof(key), "0x%08x", f->ann.va);
            bool pending = claim && (f->ann.pending || strmap_get(&flagged, key, NULL));
            if (claim) {
                t.claimed++;
                t.matched += match;
                t.pending += match && pending;
                if (match) bytes_matched += f->res.len;
                if (match && !pending) bytes_clean += f->res.len;
            } else {
                t.stubs++;
                t.stubs_matched += match;
                stub_status[f->res.status]++;
            }
            LedgerObs o = {f->ann.va, unit_slashed, func_name(&map, f), claim ? "FUNCTION" : "STUB",
                           match && pending ? "PENDING" : cmp_status_name(f->res.status), ledger_score(&f->res),
                           body_hash_of(&p, &f->ann)};
            if (!ledger_record(&ledger, &o, rev)) {
                printf("0x%08x is annotated twice (again at %s:%d); the ledger keeps the better score\n", f->ann.va,
                       f->ann.file, f->ann.line);
            }
        }
        printf("%-*s %8d %8d %8d %8d %8d%s\n", (int)unit_w, u->unit, t.claimed, t.matched, t.pending, t.stubs,
               t.stubs_matched, u->compile_code ? "  COMPILE-ERROR" : "");
        total.claimed += t.claimed;
        total.matched += t.matched;
        total.pending += t.pending;
        total.stubs += t.stubs;
        total.stubs_matched += t.stubs_matched;
        free(unit_slashed);
    }
    printf("%-*s %8d %8d %8d %8d %8d\n", (int)unit_w, "all", total.claimed, total.matched, total.pending, total.stubs,
           total.stubs_matched);
    for (size_t i = 0; i < units.len; i++)
        if (runs[i].compile_code) printf("COMPILE-ERROR %s (log %s)\n", runs[i].unit, runs[i].log_path);
    // Claimed functions that do not match would make the gate red: name them.
    for (size_t i = 0; i < units.len; i++)
        for (size_t k = 0; k < runs[i].funcs.len; k++) {
            const UnitFunc *f = &runs[i].funcs.data[k];
            if (f->ann.kind == ANN_FUNCTION && f->res.status != CMP_MATCH)
                printf("claimed, not matching: %-7s 0x%08x %5.1f%% %s (%s:%d)\n", cmp_status_name(f->res.status),
                       f->ann.va, func_result_score(&f->res), func_name(&map, f), f->ann.file, f->ann.line);
        }

    // Coverage: of the game's own functions (objects linked directly), by map extent, as the gate counts it.
    uint64_t game_bytes = 0;
    size_t game_funcs = 0;
    for (size_t i = 0; i < map.nsym; i++)
        if (map.sym[i].is_func && map_owner_is_game(map.sym[i].owner) && pe_is_code(&pe, map.sym[i].va) &&
            (i == 0 || map.sym[i - 1].va != map.sym[i].va)) {
            game_bytes += map_func_extent(&map, &pe, i);
            game_funcs++;
        }
    printf("\n");
    for (size_t i = 0; i < rc.warnings.len; i++) printf("rules: warning: %s\n", rc.warnings.data[i]);
    printf("rules: %d [match] finding(s)%s; %zu in unmodified upstream text (not counted)\n", match_findings,
           match_findings ? " (rules.exe lists them)" : "", rc.upstream.len);
    printf("matched under the rules: %d functions, %llu bytes (%.3f%% of game code)\n", total.matched - total.pending,
           (unsigned long long)bytes_clean, game_bytes ? 100.0 * (double)bytes_clean / (double)game_bytes : 0.0);
    printf("bytes matched:           %d functions, %llu bytes (%.3f%% of game code)\n", total.matched,
           (unsigned long long)bytes_matched, game_bytes ? 100.0 * (double)bytes_matched / (double)game_bytes : 0.0);
    printf("claimed: %d (%d MATCH-PENDING among the matched, %d not matching); game code %zu functions, %llu bytes\n",
           total.claimed, total.pending, total.claimed - total.matched, game_funcs, (unsigned long long)game_bytes);
    printf("stubs: %d (MATCH %d, DIFF %d, MISSING %d, ERROR %d)\n", total.stubs, stub_status[CMP_MATCH],
           stub_status[CMP_DIFF], stub_status[CMP_MISSING], stub_status[CMP_ERROR]);

    size_t absent = ledger_finish(&ledger), added = 0, lost = 0, regressed = 0;
    for (size_t i = 0; i < ledger.rows.len; i++) {
        const LedgerRow *r = &ledger.rows.data[i];
        added += r->is_new;
        lost += r->historical > r->best;
        regressed += r->best > r->current;
    }
    printf("\nledger: %zu row(s) (%zu before, %zu new, %zu ABSENT), revision %s\n", ledger.rows.len, rows_before, added,
           absent, rev);
    printf("lost matches (an earlier source scored better: historical > best): %zu\n", lost);
    for (size_t i = 0; i < ledger.rows.len; i++) {
        const LedgerRow *r = &ledger.rows.data[i];
        if (r->historical > r->best) print_row(r, r->best, "best", r->historical, "historical", true);
    }
    // The same source text scored better before: a header, a flag or a callee changed under it.
    printf("regressed with the same body (best > current): %zu\n", regressed);
    for (size_t i = 0; i < ledger.rows.len; i++) {
        const LedgerRow *r = &ledger.rows.data[i];
        if (r->best > r->current) print_row(r, r->current, "current", r->best, "best", false);
    }
    if (write) {
        if (!ledger_save(&ledger, ledger_path)) die("cannot write %s", ledger_path);
        printf("ledger written: %s\n", ledger_path);
    } else
        printf("ledger not written (pass --write)\n");
    return compile_fail ? 1 : 0;
}
