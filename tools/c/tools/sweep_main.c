// sweep -- a compiler-flag sweep: compile the given units once per flag variant and compare every annotated
// function (FUNCTION and STUB markers) with the retail DLL, to see which flags a unit was built with.
//   sweep <unit>... | --all  --variant "<flags>" [--variant "<flags>"]...
//         [--replace-unit-flags] [--per-function] [-j N]
// A variant's flags follow the contract cflags and the unit's own "// flags:" line on the command line, so they
// win where they conflict. --replace-unit-flags drops the unit's line for the sweep. Objects go to
// build\sweep\<variant-index>\ (compiled in a folder of the run's own first, so two sweeps do not collide). One row per variant: exact matches, functions at or above 90%, mean score, units
// that failed to compile. --per-function lists what each variant gains or loses against variant 0.
#include "unitrun.h"

#include <windows.h>
#include <stdlib.h>
#include <string.h>

static const char *label(const char *flags) { return *flags ? flags : "(none)"; }

static void usage(void)
{
    fprintf(stderr, "usage: sweep <src\\...cpp>... | --all  --variant \"<flags>\" [--variant \"<flags>\"]...\n"
                    "             [--replace-unit-flags] [--per-function] [-j N]\n");
    exit(2);
}

typedef struct {
    int funcs, exact, near90, failed;
    double sum;
} Tally;

int main(int argc, char **argv)
{
    set_tool_name("sweep");
    StrVec units = {0}, variants = {0};
    bool all = false, replace = false, per_function = false;
    int jobs = 0;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--all")) all = true;
        else if (!strcmp(argv[i], "--replace-unit-flags")) replace = true;
        else if (!strcmp(argv[i], "--per-function")) per_function = true;
        else if (!strcmp(argv[i], "--variant")) {
            // An empty variant is the baseline. Shells may drop an empty argument, so a value that is not compiler
            // flags ("/..." or "-...") means that too, and is left for the next round.
            const char *v = i + 1 < argc ? argv[i + 1] : "";
            // A drive path that is not a unit is a flag Git Bash rewrote ("/O2" -> "C:/Program Files/Git/O2").
            if (!ends_with_ci(v, ".cpp") && !ends_with_ci(v, ".c")) check_flags("--variant", v);
            bool flags = v[0] == '/' || (v[0] == '-' && v[1] != '-' && v[1] != 'j');
            if (flags || (i + 1 < argc && !*v)) i++;
            VEC_PUSH(variants, flags ? argv[i] : "");
        } else if (starts_with(argv[i], "--variant=")) {
            check_flags("--variant", argv[i] + 10);
            VEC_PUSH(variants, argv[i] + 10);
        }
        else if (!strcmp(argv[i], "-j") && i + 1 < argc) jobs = atoi(argv[++i]);
        else if (starts_with(argv[i], "-j") && argv[i][2]) jobs = atoi(argv[i] + 2);
        else if (argv[i][0] == '-') usage();
        else VEC_PUSH(units, path_norm(argv[i]));
    }
    Project p;
    project_load(&p);
    if (all) project_units(&p, &units);
    if (!units.len || !variants.len) usage();
    if (jobs < 1) jobs = cpu_count();
    PeImage pe;
    MapFile map;
    project_load_retail(&p, &pe, &map);

    // Every compile goes to this run's own folder (build\sweep\run-<pid>\<variant-index>), so that two sweeps do not
    // collide; the objects and logs are then moved to build\sweep\<variant-index>.
    char *sweep_dir = project_path(&p, "build\\sweep");
    char *work_dir = run_dir(sweep_dir);
    size_t nv = variants.len, nu = units.len;
    // One context per variant: the same project and header markers, its own build folder and flags.
    RunContext base;
    runctx_init(&base, &p, &pe, &map, sweep_dir);
    RunContext *ctx = xcalloc(nv, sizeof(RunContext));
    UnitRun *runs = xcalloc(nv * nu, sizeof(UnitRun));
    UnitJob *job = xcalloc(nv * nu, sizeof(UnitJob));
    for (size_t v = 0; v < nv; v++) {
        ctx[v] = base;
        char sub[16];
        snprintf(sub, sizeof(sub), "%zu", v);
        ctx[v].build_dir = path_join(sweep_dir, sub);
        ctx[v].work_dir = path_join(work_dir, sub);
        ctx[v].extra_flags = variants.data[v];
        ctx[v].skip_unit_flags = replace;
        for (size_t u = 0; u < nu; u++) {
            UnitJob j = {&ctx[v], units.data[u], &runs[v * nu + u]};
            job[v * nu + u] = j;
        }
    }
    ULONGLONG t0 = GetTickCount64();
    unit_run_jobs(job, nv * nu, jobs);
    double secs = (double)(GetTickCount64() - t0) / 1000.0;

    Tally *tally = xcalloc(nv, sizeof(Tally));
    for (size_t v = 0; v < nv; v++)
        for (size_t u = 0; u < nu; u++) {
            const UnitRun *r = &runs[v * nu + u];
            tally[v].failed += r->compile_code != 0;
            for (size_t k = 0; k < r->funcs.len; k++) {
                const FuncResult *f = &r->funcs.data[k].res;
                double s = func_result_score(f);
                tally[v].funcs++;
                tally[v].exact += f->status == CMP_MATCH;
                tally[v].near90 += f->status == CMP_MATCH || s >= 90.0;
                tally[v].sum += s;
            }
        }
    printf("sweep: %zu unit(s), %d function(s), %zu variant(s), %zu compile(s) on %d thread(s), %.1f s; unit flags %s\n",
           nu, tally[0].funcs, nv, nv * nu, jobs, secs, replace ? "replaced" : "kept");
    printf("%3s %7s %7s %8s %7s  %s\n", "#", "exact", ">=90%", "mean", "failed", "flags");
    for (size_t v = 0; v < nv; v++)
        printf("%3zu %7d %7d %7.2f%% %7d  %s\n", v, tally[v].exact, tally[v].near90,
               tally[v].funcs ? tally[v].sum / tally[v].funcs : 0.0, tally[v].failed,
               label(variants.data[v]));
    for (size_t v = 0; v < nv; v++)
        for (size_t u = 0; u < nu; u++) {
            const UnitRun *r = &runs[v * nu + u];
            if (r->compile_code) printf("variant %zu: COMPILE-ERROR %s (log %s)\n", v, r->unit, r->log_path);
        }
    if (per_function)
        for (size_t v = 1; v < nv; v++) {
            int gains = 0, losses = 0;
            for (int pass = 0; pass < 2; pass++) {
                // Pass 0 counts, pass 1 prints: the heading carries the totals.
                if (pass) printf("variant %zu (%s) against variant 0 (%s): gains %d, loses %d\n", v,
                                 label(variants.data[v]), label(variants.data[0]), gains, losses);
                for (size_t u = 0; u < nu; u++) {
                    const UnitRun *r0 = &runs[u], *r = &runs[v * nu + u];
                    for (size_t k = 0; k < r->funcs.len && k < r0->funcs.len; k++) {
                        const UnitFunc *a = &r0->funcs.data[k], *b = &r->funcs.data[k];
                        bool m0 = a->res.status == CMP_MATCH, m1 = b->res.status == CMP_MATCH;
                        if (m0 == m1) continue;
                        if (!pass) { gains += m1; losses += m0; continue; }
                        const char *name = b->res.name ? b->res.name : a->res.name ? a->res.name : "?";
                        printf("  %-5s %08x %5.1f%% -> %5.1f%% %s%s (%s)\n", m1 ? "gain" : "loss", b->ann.va,
                               func_result_score(&a->res), func_result_score(&b->res), name,
                               b->ann.kind == ANN_STUB ? " [stub]" : "", r->unit);
                    }
                }
            }
        }
    return 0;
}
