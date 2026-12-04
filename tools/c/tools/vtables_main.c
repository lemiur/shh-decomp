// vtables -- rule R13: the vtables our units emit against retail's.
//   vtables <unit>... [--class <Name>] [--slots] [--flags="..."]
//   vtables --retail <Class>...
// Compiles each unit (in a folder of the run's own; the object and log end up in build\vtables\) and compares every ??_7 vtable the object defines, and the PC map lists,
// with the table in the retail image: the slot count, each slot's function (by address, through the map and the
// incremental-linking thunks), and the RTTI locator pointer before the table. One line per vtable, OK or MISMATCH,
// with the differing slots under it. Exit 1 when a vtable mismatches or a unit fails to compile.
// --retail prints retail's vtable for a class: the evidence to write the class from.
#include "unitrun.h"
#include "vtable.h"
#include "symbolpair.h"

#include <stdlib.h>
#include <string.h>

static void usage(void)
{
    fprintf(stderr, "usage: vtables <unit>... [--class <Name>] [--slots] [--flags=\"...\"]\n"
                    "       vtables --retail <Class>...\n");
    exit(2);
}

// "Outer::Inner" -> "Inner@Outer", the class part of a decorated name. A name without "::" is returned as it is,
// so a decorated template name ("?$TArray@H") can be passed directly.
static char *decorate_class(const char *cls)
{
    StrVec parts = {0};
    const char *s = cls;
    for (const char *q; (q = strstr(s, "::")) != NULL; s = q + 2) VEC_PUSH(parts, xstrndup(s, (size_t)(q - s)));
    VEC_PUSH(parts, xstrdup(s));
    size_t n = 1;
    for (size_t i = 0; i < parts.len; i++) n += strlen(parts.data[i]) + 1;
    char *out = xcalloc(n, 1);
    for (size_t i = parts.len; i-- > 0;) {
        strcat(out, parts.data[i]);
        if (i) strcat(out, "@");
        free(parts.data[i]);
    }
    VEC_FREE(parts);
    return out;
}

static bool wanted(const char *sym, const StrVec *classes)
{
    if (!classes->len) return true;
    for (size_t i = 0; i < classes->len; i++)
        if (!strcmp(sym, classes->data[i]) || vtable_is_of_class(sym, classes->data[i])) return true;
    return false;
}

static int show_retail(const PeImage *pe, const MapFile *map, const StrVec *classes)
{
    size_t found = 0;
    for (size_t i = 0; i < map->nsym; i++) {
        const MapSym *ms = &map->sym[i];
        if (!vtable_is_symbol(ms->name) || !wanted(ms->name, classes)) continue;
        found++;
        Vtable v;
        vtable_from_retail(pe, map, ms, &v);
        printf("%s  %08x  %zu slots  rtti %s  (%s)\n", ms->name, ms->va, v.slots.len, v.rtti ? v.rtti : "none",
               ms->owner);
        for (size_t k = 0; k < v.slots.len; k++)
            printf("    slot %3zu  %s  %08x\n", k, v.slots.data[k].name ? v.slots.data[k].name : "(unnamed)",
                   v.slots.data[k].target);
        vtable_free(&v);
    }
    if (!found) { fprintf(stderr, "vtables: no ??_7 symbol of that class in the map\n"); return 1; }
    return 0;
}

int main(int argc, char **argv)
{
    set_tool_name("vtables");
    StrVec units = {0}, classes = {0};
    const char *flags = NULL;
    bool slots = false, retail = false;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--class") && i + 1 < argc) VEC_PUSH(classes, decorate_class(argv[++i]));
        else if (!strcmp(argv[i], "--retail")) retail = true;
        else if (!strcmp(argv[i], "--slots")) slots = true;
        else if (starts_with(argv[i], "--flags=")) check_flags("--flags", flags = argv[i] + 8);
        else if (argv[i][0] == '-') usage();
        else if (retail) VEC_PUSH(classes, decorate_class(argv[i]));
        else VEC_PUSH(units, path_norm(argv[i]));
    }
    if (retail ? !classes.len : !units.len) usage();
    Project p;
    project_load(&p);
    PeImage pe;
    MapFile map;
    project_load_retail(&p, &pe, &map);
    if (retail) return show_retail(&pe, &map, &classes);

    char *bdir = project_path(&p, "build\\vtables");
    RunContext c;
    runctx_init(&c, &p, &pe, &map, bdir);
    c.work_dir = run_dir(bdir); // this run's own folder: two runs on one unit do not collide
    c.extra_flags = flags;
    c.reuse = true;
    int ok = 0, bad = 0, skipped = 0, compile_fail = 0;
    // A unit is named relative to the checkout; accept an absolute path under it.
    size_t rn = strlen(p.root);
    for (size_t i = 0; i < units.len; i++)
        if (!_strnicmp(units.data[i], p.root, rn) && units.data[i][rn] == '\\') units.data[i] += rn + 1;
    static UnitRun runs[UNIT_WINDOW];
    for (size_t i = 0; i < units.len; i++) {
        const char *unit = units.data[i];
        if (i % UNIT_WINDOW == 0) unit_run_window(&c, &units, i, runs);
        UnitRun u = runs[i % UNIT_WINDOW];
        if (u.compile_code) {
            compile_fail++;
            printf("COMPILE-ERROR %s (log %s)\n", u.unit, u.log_path);
            if (u.log_text) printf("%.4000s\n", u.log_text);
            unit_run_free(&u);
            continue;
        }
        char *objname = unit_obj_name(unit);
        for (uint32_t k = 0; k < u.obj.nsym; k++) {
            const CoffSym *y = &u.obj.sym[k];
            if (!vtable_is_symbol(y->name) || y->section <= 0) continue;
            bool ambiguous;
            const MapSym *ms = map_find_coff_symbol(&map, &u.obj, objname, k, &ambiguous);
            if (!wanted(y->name, &classes) && !(ms && wanted(ms->name, &classes))) continue;
            if (ambiguous) {
                bad++;
                printf("MISMATCH %s  ambiguous anonymous-namespace symbol  (%s)\n", y->name, u.unit);
                continue;
            }
            if (!ms) {
                skipped++;
                printf("NOT-IN-MAP %s  (%s)\n", y->name, u.unit);
                continue;
            }
            Vtable ours, theirs;
            vtable_from_object(&u.obj, k, &map, objname, &ours);
            vtable_from_retail(&pe, &map, ms, &theirs);
            VtDiff d;
            vtable_compare(&ours, &theirs, &d);
            // The linker keeps the largest copy of a vtable, so one object built with /GR gives retail's table its
            // RTTI pointer. Ours without one is wrong only when the map names this unit's object as the owner.
            bool other_copy = d.rtti_differs && !ours.rtti && _stricmp(ms->owner, objname) != 0;
            bool same = !d.count_differs && !d.slots_differ && (!d.rtti_differs || other_copy);
            same ? ok++ : bad++;
            if (same) printf("OK       %s  %08x  %zu slots  (%s)\n", y->name, ms->va, ours.slots.len, u.unit);
            else {
                printf("MISMATCH %s  %08x  slots ours %zu, retail %zu", y->name, ms->va, ours.slots.len,
                       theirs.slots.len);
                if (d.slots_differ) printf("; %u differ", d.slots_differ);
                printf("  (%s)\n", u.unit);
            }
            vtable_print_slots(stdout, &ours, &theirs, &map, !slots);
            if (d.rtti_differs && other_copy)
                printf("    rtti: ours none  |  retail %s  (the linked copy is %s's, built with /GR; not a mismatch)\n",
                       theirs.rtti, ms->owner);
            else if (d.rtti_differs)
                printf("    rtti: ours %s  |  retail %s%s\n", ours.rtti ? ours.rtti : "none",
                       theirs.rtti ? theirs.rtti : "none",
                       !theirs.rtti ? "  (no object with this vtable was built with /GR)"
                                    : !ours.rtti ? "  (this unit was built with /GR)" : "");
            vtable_free(&ours);
            vtable_free(&theirs);
        }
        free(objname);
        unit_run_free(&u);
    }
    printf("units %zu, vtables %d: OK %d, MISMATCH %d; not in the map %d\n", units.len, ok + bad, ok, bad, skipped);
    if (classes.len && !ok && !bad && !compile_fail) {
        fprintf(stderr, "vtables: no unit emits a vtable of that class that the map lists\n");
        return 1;
    }
    return (bad || compile_fail) ? 1 : 0;
}
