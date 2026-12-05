#include "symbolpair.h"
#include "project.h"

#include <stdlib.h>
#include <string.h>

static void expect(bool ok, const char *message)
{
    if (!ok) die("%s", message);
}

static void check_symbol_pairs(void)
{
    MapSym retail[] = {
        {.name = "?f@C@?A0x1234@@QAEXXZ", .owner = "Example.obj"},
        {.name = "?f@C@?A0x5678@@QAEXXZ", .owner = "Other.obj"},
        {.name = "?f@C@?A0x9abc@@QBEXXZ", .owner = "Example.obj"},
        {.name = "?f@C@?A0xdef0@@QAEXXZ", .owner = "Example.obj"},
    };
    CoffSym ours[] = {
        {.name = "?f@C@?A0xA@@QAEXXZ", .section = 1, .weak_default = -1},
        {.name = "?f@C@?A0xB@@QAEXXZ", .section = 2, .weak_default = -1},
    };
    MapFile map = {.sym = retail, .nsym = 3};
    CoffObj obj = {.sym = ours, .nsym = 1};
    const char *owner = "Example.obj";
    bool ambiguous;

    expect(map_find_coff_symbol(&map, &obj, owner, 0, &ambiguous) == &retail[0] && !ambiguous,
           "a unique pair keeps the signature and uses the unit's owner");
    expect(coff_find_anonymous_symbol(&obj, &map, owner, &retail[0]) == 0, "reverse lookup finds the same pair");
    expect(coff_find_anonymous_symbol(&obj, &map, owner, &retail[1]) < 0, "reverse lookup rejects another object");
    expect(coff_find_anonymous_symbol(&obj, &map, owner, &retail[2]) < 0, "reverse lookup preserves the signature");

    obj.nsym = 2;
    expect(!map_find_coff_symbol(&map, &obj, owner, 0, &ambiguous) && ambiguous, "ambiguous COFF pair was accepted");
    expect(coff_find_anonymous_symbol(&obj, &map, owner, &retail[0]) < 0, "reverse lookup accepted ambiguous COFF pair");
    obj.nsym = 1;
    map.nsym = 4;
    expect(!map_find_coff_symbol(&map, &obj, owner, 0, &ambiguous) && ambiguous, "ambiguous retail pair was accepted");
    expect(coff_find_anonymous_symbol(&obj, &map, owner, &retail[0]) < 0, "reverse lookup accepted ambiguous retail pair");
    ours[0].name = "?f@C@?A0x1234@@QAEXXZ";
    strmap_put(&map.by_name, retail[0].name, 0);
    expect(map_find_coff_symbol(&map, &obj, owner, 0, &ambiguous) == &retail[0] && !ambiguous,
           "exact name did not take precedence");
    strmap_free(&map.by_name);
    map.nsym = 3;
    ours[0].name = "?f@C@?A0x12bad!@@QAEXXZ";
    expect(!map_find_coff_symbol(&map, &obj, owner, 0, &ambiguous) && !ambiguous, "non-hex tag was accepted");
}

static void check_path(const char *path)
{
    const char expected[] = "c:\\slayer\\PC\\Slayer\\StdOS\\Pc\\StdFilePC.cpp";
    CoffObj obj;
    char err[512];
    if (!coff_load(&obj, path, err, sizeof(err))) die("%s", err);
    bool found = false;
    for (uint32_t i = 0; i < obj.nsym && !found; i++) {
        const CoffSym *s = &obj.sym[i];
        if (!s->name || !starts_with(s->name, "??_C@") || s->section <= 0 || s->section > obj.nsec) continue;
        const CoffSection *sec = &obj.sec[s->section - 1];
        found = sec->data && (uint64_t)s->value + sizeof(expected) <= sec->size &&
                !memcmp(sec->data + s->value, expected, sizeof(expected));
    }
    coff_free(&obj);
    if (!found) die("%s: missing retail __FILE__ spelling %s", path, expected);
}

static void check_checkout_id(void)
{
    static const struct { const char *text, *want; } cases[] = {
        {"c:\\slayer\\w\\0a1b\\PC\\a.h c:\\slayer\\w\\0a1b\\pc", "c:\\slayer\\PC\\a.h c:\\slayer\\pc"},
        {"#line 1 \"c:\\\\slayer\\\\w\\\\0a1b\\\\PC\\\\GO.cpp\"\n", "#line 1 \"c:\\\\slayer\\\\PC\\\\GO.cpp\"\n"},
        {"L\"c:\\\\slayer\\\\W\\\\0A1B\\\\pc\\\\x\"", "L\"c:\\\\slayer\\\\pc\\\\x\""},
        {"slayer\\\\\\\\w\\\\\\\\0a1b\\\\\\\\PC", "slayer\\\\\\\\PC"},
        {"\\w\\0a1c\\b \\w0a1b\\ w\\0a1b\\ \\w\\0a1b", "\\w\\0a1c\\b \\w0a1b\\ w\\0a1b\\ \\w\\0a1b"},
    };
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        char *text = xstrdup(cases[i].text);
        size_t size = strlen(text);
        strip_checkout_id(text, &size, "0a1b");
        if (strcmp(text, cases[i].want) || size != strlen(text)) die("checkout id: %s became %s", cases[i].text, text);
        free(text);
    }
}

int main(int argc, char **argv)
{
    set_tool_name("shh_tool_tests");
    if (argc < 2) die("usage: shh_tool_tests <StdFilePC object>...");
    check_symbol_pairs();
    puts("ok    anonymous-namespace pairing requires a unique name in both objects");
    check_checkout_id();
    puts("ok    the checkout's junction id is removed from compiler text");
    const char *unit = "c:/slayer/PC/Slayer/Standard/StdIDString.cpp";
    char *text = path_hashed_like("e:/checkout/build/match/run-1/x-", "BUILDER", unit);
    expect(anonymous_hash("BUILDER", text) == anonymous_hash("BUILDER", unit),
           "the preprocessed text's path does not hash like the unit's");
    free(text);
    puts("ok    the preprocessed text keeps the unit's anonymous-namespace hash");
    for (int i = 1; i < argc; i++) check_path(argv[i]);
    puts("ok    StdFilePC objects contain the retail __FILE__ spelling");
    return 0;
}
