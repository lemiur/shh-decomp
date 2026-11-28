// disasm -- retail disassembly with map names.
//   disasm <0xVA|decorated-name> [--size 0xN]     the function (its map extent) or N bytes
//   disasm --xref <0xVA|decorated-name>           game functions whose code refers to the address
#include "disasm.h"
#include "project.h"

#include <stdlib.h>
#include <string.h>

static uint32_t resolve(const MapFile *map, const char *s)
{
    uint32_t va;
    if (s[0] == '0' && parse_hex_u32(s, &va)) return va;
    const MapSym *m = map_find_name(map, s);
    if (!m) die("no map symbol %s", s);
    return m->va;
}

int main(int argc, char **argv)
{
    set_tool_name("disasm");
    if (argc < 2) { fprintf(stderr, "usage: disasm <0xVA|name> [--size 0xN] | --xref <0xVA|name>\n"); return 2; }
    Project p;
    project_load(&p);
    PeImage pe;
    MapFile map;
    project_load_retail(&p, &pe, &map);
    disasm_set_image(&pe);
    if (!strcmp(argv[1], "--xref")) {
        if (argc < 3) return 2;
        uint32_t target = resolve(&map, argv[2]);
        uint32_t thunk = pe_thunk_for(&pe, target); // callers reach a function through its thunk
        if (!thunk) thunk = target;
        for (size_t i = 0; i < map.nsym; i++) {
            const MapSym *s = &map.sym[i];
            if (!s->is_func || !map_owner_is_game(s->owner) || (i && map.sym[i - 1].va == s->va)) continue;
            uint32_t n = map_func_extent(&map, &pe, i);
            int64_t off = pe_va_to_off(&pe, s->va);
            if (off < 0 || !n) continue;
            InsnVec v = {0};
            disasm_x86(pe.data + off, n, s->va, NULL, &v);
            for (size_t k = 0; k < v.len; k++)
                if (v.data[k].target == target || v.data[k].target == thunk) printf("%08x\t%s+0x%x\t%s\n", v.data[k].va, s->name, v.data[k].va - s->va, s->owner);
            VEC_FREE(v);
        }
        return 0;
    }
    uint32_t va = resolve(&map, argv[1]), size = 0;
    for (int i = 2; i < argc; i++)
        if (!strcmp(argv[i], "--size") && i + 1 < argc && !parse_hex_u32(argv[++i], &size)) die("bad size");
    if (!size) {
        int64_t i = map_find_va(&map, va);
        size = i >= 0 ? map_func_extent(&map, &pe, (size_t)i) : 0x40;
    }
    int64_t off = pe_va_to_off(&pe, va);
    if (off < 0) die("0x%08x has no file bytes", va);
    int64_t i = map_find_va(&map, va);
    if (i >= 0) printf("; %s  (%s)\n", map.sym[i].name, map.sym[i].owner);
    InsnVec v = {0};
    disasm_x86(pe.data + off, size, va, &map, &v);
    disasm_print(stdout, &v);
    return 0;
}
