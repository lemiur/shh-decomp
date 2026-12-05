// symbolpair.c -- pair decorated names across compiles of one translation unit.
#include "symbolpair.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

static const char *tag_end(const char *s)
{
    if (!starts_with(s, "?A0x")) return NULL;
    const char *p = s + 4;
    while (isxdigit((unsigned char)*p)) p++;
    return p != s + 4 && *p == '@' ? p : NULL;
}

static bool has_anonymous_tag(const char *name)
{
    if (starts_with(name, "??_C@")) return false; // a pooled string encodes text, not a scope
    for (const char *p = name; (p = strstr(p, "@?A0x")) != NULL; p++)
        if (tag_end(p + 1)) return true;
    return false;
}

static bool same_anonymous_name(const char *a, const char *b)
{
    for (; *a == *b && *a; a++, b++) {
        if (*a != '@') continue;
        const char *ae = tag_end(a + 1), *be = tag_end(b + 1);
        if (ae && be) { a = ae - 1; b = be - 1; }
    }
    return *a == *b;
}

static int64_t unique_coff_symbol(const CoffObj *obj, const char *name, bool *ambiguous)
{
    int64_t found = -1;
    for (uint32_t i = 0; i < obj->nsym; i++) {
        const CoffSym *s = &obj->sym[i];
        if (!s->name || (s->section <= 0 && s->weak_default < 0) || !same_anonymous_name(s->name, name)) continue;
        if (found >= 0) { *ambiguous = true; return -1; }
        found = i;
    }
    return found;
}

const MapSym *map_find_coff_symbol(const MapFile *map, const CoffObj *obj, const char *owner, uint32_t sym,
                                   bool *ambiguous)
{
    bool collision = false;
    if (!ambiguous) ambiguous = &collision;
    *ambiguous = false;
    const char *name = obj->sym[sym].name;
    const MapSym *found = map_find_name(map, name);
    if (found || !has_anonymous_tag(name)) return found;

    for (size_t i = 0; i < map->nsym; i++) {
        const MapSym *s = &map->sym[i];
        if (_stricmp(s->owner, owner) || !same_anonymous_name(s->name, name)) continue;
        if (found) { *ambiguous = true; return NULL; }
        found = s;
    }
    if (found && unique_coff_symbol(obj, name, ambiguous) == sym) return found;
    return NULL;
}

int64_t coff_find_anonymous_symbol(const CoffObj *obj, const MapFile *map, const char *owner, const MapSym *ms)
{
    if (_stricmp(ms->owner, owner) || !has_anonymous_tag(ms->name)) return -1;
    bool ambiguous = false;
    int64_t sym = unique_coff_symbol(obj, ms->name, &ambiguous);
    if (sym < 0 || obj->sym[sym].section <= 0) return -1;
    return map_find_coff_symbol(map, obj, owner, (uint32_t)sym, NULL) == ms ? sym : -1;
}

// PC decorated name -> X360 decorated name candidates: identical; thiscall E -> cdecl A after each "@@" access/cv
// pair (first such site, then all); stdcall/fastcall free functions -> cdecl.
const MapSym *map_pair_x360(const MapFile *x, const char *pc)
{
    const MapSym *m = map_find_name(x, pc);
    if (m) return m;
    // C names: x86 decorates "_name", PowerPC does not.
    if (pc[0] == '_' && !strchr(pc, '@') && (m = map_find_name(x, pc + 1))) return m;
    char *c = xstrdup(pc);
    size_t n = strlen(c);
    for (size_t i = 0; i + 4 < n && !m; i++)
        if (c[i] == '@' && c[i + 1] == '@' && c[i + 2] >= 'A' && c[i + 2] <= 'Y' && (c[i + 3] == 'A' || c[i + 3] == 'B') &&
            c[i + 4] == 'E') {
            c[i + 4] = 'A';
            m = map_find_name(x, c);
            if (!m) c[i + 4] = 'E';
        }
    if (!m) {
        for (size_t i = 0; i + 4 < n; i++)
            if (c[i] == '@' && c[i + 1] == '@' && c[i + 2] >= 'A' && c[i + 2] <= 'Y' && (c[i + 3] == 'A' || c[i + 3] == 'B') &&
                c[i + 4] == 'E')
                c[i + 4] = 'A';
        m = map_find_name(x, c);
    }
    if (!m) {
        free(c);
        c = xstrdup(pc);
        for (size_t i = 0; i + 3 < n; i++)
            if (c[i] == '@' && c[i + 1] == '@' && c[i + 2] == 'Y' && (c[i + 3] == 'G' || c[i + 3] == 'I')) c[i + 3] = 'A';
        m = map_find_name(x, c);
    }
    free(c);
    return m;
}
