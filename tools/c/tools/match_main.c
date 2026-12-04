// match -- the inner loop: compile units and compare their annotated functions with the retail DLL.
//   match <unit>... | --all   [--diff <name|0xVA>] [--summary] [--fresh] [--flags="..."]
// A unit whose sources and flags have not changed since the last run is not compiled again; --fresh compiles all.
// Output per function: STATUS  VA  ours/retail bytes  score  name  [note]. A function claimed by a "static" marker
// (not in the map; found in the object by the marker's name) is tagged [static]. With --diff only the selected
// function is printed, with its side-by-side disassembly. Exit 1 when a unit fails to compile, or when --diff
// selects nothing.
#include "unitrun.h"
#include "disasm.h"

#include <stdlib.h>
#include <string.h>

static void usage(void)
{
    fprintf(stderr, "usage: match <src\\...cpp>... | --all  [--diff <name|0xVA>] [--summary] [--fresh] [--flags=\"...\"]\n");
    exit(2);
}

static void show_diff(const RunContext *c, const UnitFunc *f)
{
    if (!f->res.expected) { printf("  (no compiled bytes: %s)\n", f->res.note); return; }
    InsnVec ours = {0}, retail = {0};
    disasm_x86(f->res.expected, f->res.len, f->res.va, c->map, &ours);
    int64_t off = pe_va_to_off(c->pe, f->res.va);
    uint32_t rl = f->res.retail_len > f->res.len ? f->res.retail_len : f->res.len;
    disasm_x86(c->pe->data + off, rl, f->res.va, c->map, &retail);
    printf("--- %s  ours %u bytes | retail %u bytes\n", f->res.name, f->res.len, f->res.retail_len);
    disasm_print_diff(stdout, &ours, &retail);
    VEC_FREE(ours);
    VEC_FREE(retail);
}

int main(int argc, char **argv)
{
    set_tool_name("match");
    StrVec units = {0};
    const char *diff = NULL, *flags = NULL;
    bool all = false, summary = false, fresh = false;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--all")) all = true;
        else if (!strcmp(argv[i], "--summary")) summary = true;
        else if (!strcmp(argv[i], "--fresh")) fresh = true;
        else if (!strcmp(argv[i], "--diff") && i + 1 < argc) diff = argv[++i];
        else if (starts_with(argv[i], "--flags=")) check_flags("--flags", flags = argv[i] + 8);
        else if (argv[i][0] == '-') usage();
        else VEC_PUSH(units, path_norm(argv[i]));
    }
    Project p;
    project_load(&p);
    if (all) project_units(&p, &units);
    if (!units.len) usage();
    PeImage pe;
    MapFile map;
    project_load_retail(&p, &pe, &map);
    disasm_set_image(&pe);
    // Compiles go to this run's own folder, so that two match runs on one unit do not collide; the object and the
    // log are then moved to build\match.
    char *bdir = project_path(&p, "build\\match");
    RunContext c;
    runctx_init(&c, &p, &pe, &map, bdir);
    c.work_dir = run_dir(bdir);
    c.extra_flags = flags;
    c.reuse = !fresh;
    uint32_t diff_va = 0;
    bool diff_by_va = diff && parse_hex_u32(diff, &diff_va) && (diff[0] == '0');
    int counts[4] = {0}, claimed = 0, claimed_match = 0, compile_fail = 0, hits = 0;
    static UnitRun runs[UNIT_WINDOW];
    for (size_t i = 0; i < units.len; i++) {
        if (i % UNIT_WINDOW == 0) unit_run_window(&c, &units, i, runs);
        UnitRun u = runs[i % UNIT_WINDOW];
        if (u.compile_code) {
            compile_fail++;
            printf("COMPILE-ERROR %s (log %s)\n", u.unit, u.log_path);
            if (u.log_text) printf("%.4000s\n", u.log_text);
        }
        for (size_t k = 0; k < u.funcs.len; k++) {
            UnitFunc *f = &u.funcs.data[k];
            counts[f->res.status]++;
            bool is_claim = f->ann.kind == ANN_FUNCTION;
            claimed += is_claim;
            claimed_match += is_claim && f->res.status == CMP_MATCH;
            bool hit = diff && (diff_by_va ? f->res.va == diff_va
                                           : (f->res.name && (strstr(f->res.name, diff) != NULL)));
            hits += hit;
            // --diff shows the selected function alone; --summary drops the functions that match.
            if (diff ? !hit : (summary && f->res.status == CMP_MATCH)) continue;
            printf("%-7s %08x %4u/%-4u %5.1f%% %s%s%s%s%s%s%s\n", cmp_status_name(f->res.status), f->res.va, f->res.len,
                   f->res.retail_len, func_result_score(&f->res), f->res.name ? f->res.name : "?",
                   f->ann.static_name ? " [static]" : "", f->ann.kind == ANN_STUB ? " [stub]" : "",
                   f->ann.pending ? " [MATCH-PENDING]" : "",
                   f->owner_mismatch ? " [map owner: " : "", f->owner_mismatch ? f->owner : "",
                   f->owner_mismatch ? "]" : "");
            if (*f->res.note && f->res.status != CMP_MATCH) printf("        %s\n", f->res.note);
            if (hit) show_diff(&c, f);
        }
        unit_run_free(&u);
    }
    if (diff) {
        if (!hits && !compile_fail) {
            fprintf(stderr, "match: no annotated function of %s matches \"%s\"\n",
                    units.len == 1 ? units.data[0] : "these units", diff);
            return 1;
        }
        return compile_fail ? 1 : 0;
    }
    printf("units %zu, functions %d: MATCH %d, DIFF %d, MISSING %d, ERROR %d; claimed %d (%d matching)\n", units.len,
           counts[0] + counts[1] + counts[2] + counts[3], counts[0], counts[1], counts[2], counts[3], claimed,
           claimed_match);
    return compile_fail ? 1 : 0;
}
