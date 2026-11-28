// linediff.c -- see linediff.h.
#include "linediff.h"

#include <stdlib.h>
#include <string.h>

typedef struct {
    const char *s;
    size_t len;         // without trailing whitespace
    uint64_t hash;
} Line;

typedef VEC(Line) LineVec;

static void split_lines(const char *text, LineVec *out)
{
    for (const char *s = text; *s;) {
        const char *nl = strchr(s, '\n');
        const char *e = nl ? nl : s + strlen(s);
        Line l = {s, (size_t)(e - s), 1469598103934665603ull};
        while (l.len && (s[l.len - 1] == '\r' || s[l.len - 1] == ' ' || s[l.len - 1] == '\t')) l.len--;
        for (size_t i = 0; i < l.len; i++) l.hash = (l.hash ^ (uint8_t)s[i]) * 1099511628211ull;
        VEC_PUSH(*out, l);
        if (!nl) break;
        s = nl + 1;
    }
}

static bool same(const Line *a, const Line *b)
{
    return a->hash == b->hash && a->len == b->len && !memcmp(a->s, b->s, a->len);
}

bool linediff_unchanged(const char *ours, const char *theirs, bool **unchanged, size_t *nlines)
{
    LineVec a = {0}, b = {0};
    split_lines(ours, &a);
    split_lines(theirs, &b);
    // The common start and the common end are unchanged; the table covers what lies between them.
    size_t pre = 0, suf = 0;
    while (pre < a.len && pre < b.len && same(&a.data[pre], &b.data[pre])) pre++;
    while (suf < a.len - pre && suf < b.len - pre && same(&a.data[a.len - 1 - suf], &b.data[b.len - 1 - suf])) suf++;
    size_t na = a.len - pre - suf, nb = b.len - pre - suf;
    if (na && nb && (uint64_t)na * nb > 64000000ull) {
        VEC_FREE(a);
        VEC_FREE(b);
        return false;
    }
    bool *u = xcalloc(a.len + 1, sizeof(bool));
    for (size_t i = 0; i < pre; i++) u[i] = true;
    for (size_t i = 0; i < suf; i++) u[a.len - 1 - i] = true;
    if (na && nb) {
        // lcs[i][j]: the LCS length of the first i middle lines of ours and the first j of theirs. Two rows are
        // kept; `from` records each cell's step for the walk back (1 both lines, 2 a line of ours, 3 of theirs).
        uint32_t *prev = xcalloc(nb + 1, sizeof(uint32_t)), *cur = xcalloc(nb + 1, sizeof(uint32_t));
        uint8_t *from = xmalloc(na * nb);
        const Line *ma = a.data + pre, *mb = b.data + pre;
        for (size_t i = 1; i <= na; i++) {
            cur[0] = 0;
            for (size_t j = 1; j <= nb; j++) {
                uint8_t step;
                if (same(&ma[i - 1], &mb[j - 1])) {
                    cur[j] = prev[j - 1] + 1;
                    step = 1;
                } else if (prev[j] >= cur[j - 1]) {
                    cur[j] = prev[j];
                    step = 2;
                } else {
                    cur[j] = cur[j - 1];
                    step = 3;
                }
                from[(i - 1) * nb + (j - 1)] = step;
            }
            uint32_t *t = prev;
            prev = cur;
            cur = t;
        }
        for (size_t i = na, j = nb; i && j;) {
            uint8_t step = from[(i - 1) * nb + (j - 1)];
            if (step == 1) {
                u[pre + i - 1] = true;
                i--, j--;
            } else if (step == 2)
                i--;
            else
                j--;
        }
        free(prev);
        free(cur);
        free(from);
    }
    *unchanged = u;
    *nlines = a.len;
    VEC_FREE(a);
    VEC_FREE(b);
    return true;
}
