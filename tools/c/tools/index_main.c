// index -- the retail DLL's function table, from its map.
//   index summary                  totals: game functions and bytes, library functions
//   index objs [--all]             one row per object: functions, bytes, first VA (game objects unless --all)
//   index obj <Name.obj>           the object's functions in address order: VA, extent, flags, name
//   index addr 0x<VA>              every symbol at or just below the VA
//   index find <substring>         functions whose decorated name contains the text
//   index gaps [<Name.obj>]        functions the map does not list (file-static ones), found by walking the code
//                                  after each map function (lib/codegap.h): VA, length, the map function before it.
//                                  Without an object: the count per game object.
#include "project.h"
#include "codegap.h"

#include <stdlib.h>
#include <string.h>

typedef struct {
    const char *obj;
    size_t funcs;
    uint64_t bytes;
    uint32_t first;
    size_t framed;          // functions opening with push ebp / mov ebp,esp (the /Od shape)
} ObjRow;

static int cmp_row(const void *a, const void *b)
{
    const ObjRow *x = a, *y = b;
    return x->first < y->first ? -1 : x->first > y->first;
}

static bool first_at_va(const MapFile *m, size_t i) { return i == 0 || m->sym[i - 1].va != m->sym[i].va; }

int main(int argc, char **argv)
{
    set_tool_name("index");
    if (argc < 2) {
        fprintf(stderr, "usage: index summary|objs [--all]|obj <X.obj>|addr 0x..|find <text>|gaps [<X.obj>]\n");
        return 2;
    }
    Project p;
    project_load(&p);
    PeImage pe;
    MapFile map;
    project_load_retail(&p, &pe, &map);
    const char *cmd = argv[1];
    if (!strcmp(cmd, "summary")) {
        size_t gf = 0, lf = 0;
        uint64_t gb = 0, lb = 0;
        StrMap objs = {0};
        for (size_t i = 0; i < map.nsym; i++) {
            if (!map.sym[i].is_func || !pe_is_code(&pe, map.sym[i].va) || !first_at_va(&map, i)) continue;
            uint32_t n = map_func_extent(&map, &pe, i);
            if (map_owner_is_game(map.sym[i].owner)) { gf++; gb += n; strmap_put(&objs, map.sym[i].owner, 1); }
            else { lf++; lb += n; }
        }
        printf("game: %zu functions, %llu bytes, %zu objects\nlibraries: %zu functions, %llu bytes\n", gf,
               (unsigned long long)gb, objs.len, lf, (unsigned long long)lb);
        return 0;
    }
    if (!strcmp(cmd, "objs")) {
        bool all = argc > 2 && !strcmp(argv[2], "--all");
        StrMap idx = {0};
        VEC(ObjRow) rows = {0};
        for (size_t i = 0; i < map.nsym; i++) {
            const MapSym *s = &map.sym[i];
            if (!s->is_func || !pe_is_code(&pe, s->va) || !first_at_va(&map, i)) continue;
            if (!all && !map_owner_is_game(s->owner)) continue;
            int64_t k;
            if (!strmap_get(&idx, s->owner, &k)) {
                ObjRow r = {s->owner, 0, 0, s->va, 0};
                VEC_PUSH(rows, r);
                k = (int64_t)rows.len - 1;
                strmap_put(&idx, s->owner, k);
            }
            rows.data[k].funcs++;
            rows.data[k].bytes += map_func_extent(&map, &pe, i);
            int64_t off = pe_va_to_off(&pe, s->va);
            if (off >= 0 && pe.data[off] == 0x55 && pe.data[off + 1] == 0x8b && pe.data[off + 2] == 0xec) rows.data[k].framed++;
        }
        qsort(rows.data, rows.len, sizeof(ObjRow), cmp_row);
        // framed%: share of functions with a frame-pointer prologue; a low value means the object was optimised.
        printf("first_va\tfunctions\tbytes\tframed%%\tobject\n");
        for (size_t i = 0; i < rows.len; i++)
            printf("%08x\t%zu\t%llu\t%.0f\t%s\n", rows.data[i].first, rows.data[i].funcs,
                   (unsigned long long)rows.data[i].bytes,
                   100.0 * (double)rows.data[i].framed / (double)rows.data[i].funcs, rows.data[i].obj);
        return 0;
    }
    if (!strcmp(cmd, "obj") && argc > 2) {
        printf("va\textent\tflags\tname\n");
        for (size_t i = 0; i < map.nsym; i++) {
            const MapSym *s = &map.sym[i];
            if (_stricmp(s->owner, argv[2]) || !s->is_func) continue;
            printf("%08x\t%u\t%s%s\t%s\n", s->va, first_at_va(&map, i) ? map_func_extent(&map, &pe, i) : 0,
                   s->is_func ? "f" : "", s->is_inline ? "i" : "", s->name);
        }
        return 0;
    }
    if (!strcmp(cmd, "addr") && argc > 2) {
        uint32_t va;
        if (!parse_hex_u32(argv[2], &va)) die("bad address %s", argv[2]);
        int64_t i = map_floor(&map, va);
        if (i < 0) { printf("no symbol at or below 0x%08x\n", va); return 1; }
        uint32_t at = map.sym[i].va;
        for (size_t k = (size_t)i; k < map.nsym && map.sym[k].va == at; k++)
            printf("%08x+0x%x\t%s%s\t%s\t%s\n", at, va - at, map.sym[k].is_func ? "f" : "", map.sym[k].is_inline ? "i" : "",
                   map.sym[k].name, map.sym[k].owner);
        return 0;
    }
    if (!strcmp(cmd, "find") && argc > 2) {
        for (size_t i = 0; i < map.nsym; i++)
            if (strstr(map.sym[i].name, argv[2]))
                printf("%08x\t%s%s\t%s\t%s\n", map.sym[i].va, map.sym[i].is_func ? "f" : "", map.sym[i].is_inline ? "i" : "",
                       map.sym[i].name, map.sym[i].owner);
        return 0;
    }
    if (!strcmp(cmd, "gaps")) {
        const char *want = argc > 2 ? argv[2] : NULL;
        size_t total = 0, lost = 0;
        StrMap idx = {0};
        VEC(ObjRow) rows = {0};     // funcs: the functions the map does not list
        if (want) printf("va\tlength\tafter\n");
        for (size_t i = 0; i < map.nsym; i++) {
            const MapSym *s = &map.sym[i];
            if (!s->is_func || !pe_is_code(&pe, s->va) || !first_at_va(&map, i) || s->va < pe.ilt_end) continue;
            if (want ? _stricmp(s->owner, want) != 0 : !map_owner_is_game(s->owner)) continue;
            GapFuncs fns = {0};
            bool whole = codegap_walk(&pe, &map, i, &fns);
            // The gap after an object's last function may hold the next object's first static.
            const MapSym *nx = map_func_at(&map, map_next_va(&map, s->va));
            bool edge = nx && _stricmp(nx->owner, s->owner) != 0;
            for (size_t k = 1; k < fns.len; k++) {
                total++;
                if (want)
                    printf("%08x\t%u\t%s%s%s%s\n", fns.data[k].va, fns.data[k].end - fns.data[k].va, s->name,
                           edge ? "  (or before the first function of " : "", edge ? nx->owner : "", edge ? ")" : "");
            }
            if (!want && fns.len > 1) {
                int64_t k;
                if (!strmap_get(&idx, s->owner, &k)) {
                    ObjRow r = {s->owner, 0, 0, s->va, 0};
                    VEC_PUSH(rows, r);
                    k = (int64_t)rows.len - 1;
                    strmap_put(&idx, s->owner, k);
                }
                rows.data[k].funcs += fns.len - 1;
            }
            if (!whole) {
                lost++;
                printf("%08x\t?\t%s  (the walk lost the code here: not followed to the next map symbol)\n",
                       fns.len ? fns.data[fns.len - 1].end : s->va, s->name);
            }
            VEC_FREE(fns);
        }
        if (want) printf("%zu function(s) the map does not list; %zu walk(s) lost\n", total, lost);
        else {
            printf("unlisted\tobject\n");
            for (size_t i = 0; i < rows.len; i++) printf("%zu\t%s\n", rows.data[i].funcs, rows.data[i].obj);
            printf("%zu function(s) the map does not list, after functions of %zu object(s); %zu walk(s) lost\n", total,
                   rows.len, lost);
        }
        return 0;
    }
    fprintf(stderr, "index: unknown command %s\n", cmd);
    return 2;
}
