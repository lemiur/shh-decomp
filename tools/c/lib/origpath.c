// origpath.c -- see origpath.h.
#include "origpath.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

static bool path_char(uint8_t c) { return isalnum(c) || c == '_' || c == '.' || c == '-' || c == '\\' || c == '/' || c == ' '; }

static bool has_ext(const char *name, const char *const *exts)
{
    for (; *exts; exts++)
        if (ends_with_ci(name, *exts)) return true;
    return false;
}

static const char *const kUnitExts[] = {".cpp", ".c", ".cxx", NULL};
static const char *const kHeaderExts[] = {".h", ".hpp", ".hxx", ".inl", NULL};

static char *lower_dup(const char *s)
{
    char *d = xstrdup(s);
    for (char *q = d; *q; q++) *q = (char)tolower((unsigned char)*q);
    return d;
}

static void vote_dir(OrigPaths *o, const char *key, const char *spelling, int tier)
{
    for (size_t i = 0; i < o->dirs.len; i++)
        if (!strcmp(o->dirs.data[i].key, key) && !strcmp(o->dirs.data[i].spelling, spelling)) {
            o->dirs.data[i].votes[tier]++;
            return;
        }
    OrigDir d = {xstrdup(key), xstrdup(spelling), {0}};
    d.votes[tier] = 1;
    VEC_PUSH(o->dirs, d);
}

// One embedded path: `rel` is the part below the root, `root_exact` whether the root is spelled as the contract's.
static void add_path(OrigPaths *o, const char *root, char *rel, bool root_exact)
{
    // components, with "." dropped and ".." resolved
    StrVec comp = {0};
    for (char *tok = strtok(rel, "\\/"); tok; tok = strtok(NULL, "\\/")) {
        if (!strcmp(tok, ".")) continue;
        if (!strcmp(tok, "..")) { if (comp.len) comp.len--; continue; }
        VEC_PUSH(comp, tok);
    }
    if (comp.len < 2) { VEC_FREE(comp); return; }
    const char *file = comp.data[comp.len - 1];
    bool unit = has_ext(file, kUnitExts);
    if (!unit && !has_ext(file, kHeaderExts)) { VEC_FREE(comp); return; }
    int tier = !root_exact ? ORIG_TIER_INCLUDE : unit ? ORIG_TIER_UNIT : ORIG_TIER_HEADER;

    size_t cap = strlen(root) + 2;
    for (size_t i = 0; i < comp.len; i++) cap += strlen(comp.data[i]) + 1;
    char *path = xmalloc(cap), *joined = xmalloc(cap);
    snprintf(path, cap, "%s", root);
    joined[0] = 0;
    for (size_t i = 0; i < comp.len; i++) {
        strcat(path, "\\");
        strcat(path, comp.data[i]);
        if (i) strcat(joined, "\\");
        strcat(joined, comp.data[i]);
    }
    // One vote per distinct embedded path: "X.cpp(111) : A::f" and "X.cpp(130) : A::g" are one path.
    bool seen = false;
    for (size_t i = 0; i < o->files.len && !seen; i++) seen = !strcmp(o->files.data[i].path, path);
    if (!seen) {
        OrigFile f = {lower_dup(joined), path, tier};
        VEC_PUSH(o->files, f);
        joined[0] = 0;
        for (size_t i = 0; i + 1 < comp.len; i++) {
            if (i) strcat(joined, "\\");
            strcat(joined, comp.data[i]);
            char *key = lower_dup(joined);
            vote_dir(o, key, comp.data[i], tier);
            free(key);
        }
    } else
        free(path);
    free(joined);
    VEC_FREE(comp);
}

void origpaths_scan(OrigPaths *o, const PeImage *pe, const char *root)
{
    size_t rn = strlen(root);
    if (!rn || pe->size < rn + 2) return;
    for (size_t i = 0; i + rn + 1 < pe->size; i++) {
        const char *s = (const char *)pe->data + i;
        if (tolower((unsigned char)s[0]) != tolower((unsigned char)root[0]) || _strnicmp(s, root, rn) ||
            (s[rn] != '\\' && s[rn] != '/'))
            continue;
        size_t e = i + rn + 1;
        while (e < pe->size && path_char(pe->data[e])) e++;
        char *rel = xstrndup((const char *)pe->data + i + rn + 1, e - (i + rn + 1));
        // "...\TOptionsList.cpp : text": the path ends at its extension
        for (char *q = rel + strlen(rel); q > rel && (q[-1] == ' ' || q[-1] == '.'); q--) q[-1] = 0;
        char *root_as_embedded = xstrndup(s, rn);
        add_path(o, root_as_embedded, rel, !strncmp(s, root, rn));
        free(root_as_embedded);
        free(rel);
        i = e - 1;
    }
}

const char *origpaths_dir(const OrigPaths *o, const char *dir_lower, int *tier)
{
    const OrigDir *best = NULL;
    int best_tier = ORIG_TIERS;
    for (size_t i = 0; i < o->dirs.len; i++) {
        const OrigDir *d = &o->dirs.data[i];
        if (strcmp(d->key, dir_lower)) continue;
        int t = 0;
        while (t < ORIG_TIERS && !d->votes[t]) t++;
        if (t < best_tier || (t == best_tier && t < ORIG_TIERS && d->votes[t] > best->votes[t])) {
            best = d;
            best_tier = t;
        }
    }
    if (best && tier) *tier = best_tier;
    return best ? best->spelling : NULL;
}

const OrigFile *origpaths_file(const OrigPaths *o, const char *file_lower)
{
    const OrigFile *best = NULL;
    for (size_t i = 0; i < o->files.len; i++)
        if (!strcmp(o->files.data[i].key, file_lower) && (!best || o->files.data[i].tier < best->tier))
            best = &o->files.data[i];
    return best;
}
