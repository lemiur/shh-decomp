// ledger.c -- see ledger.h.
#include "ledger.h"

#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static void va_key(uint32_t va, char key[16]) { snprintf(key, 16, "%08x", va); }

LedgerRow *ledger_find(Ledger *l, uint32_t va)
{
    char key[16];
    int64_t i;
    va_key(va, key);
    return strmap_get(&l->by_va, key, &i) ? &l->rows.data[i] : NULL;
}

static LedgerRow *ledger_add(Ledger *l, const LedgerRow *row)
{
    char key[16];
    va_key(row->va, key);
    VEC_PUSH(l->rows, *row);
    strmap_put(&l->by_va, key, (int64_t)l->rows.len - 1);
    return &l->rows.data[l->rows.len - 1];
}

// "97.53" -> 9753. Returns false on anything but digits with at most one '.'.
static bool parse_score(const char *s, int *out)
{
    if (!*s) return false;
    char *end;
    double d = strtod(s, &end);
    if (*end || d < 0.0 || d > 100.0) return false;
    *out = (int)(d * 100.0 + 0.5);
    return true;
}

void ledger_load(Ledger *l, const char *path)
{
    size_t n;
    char *text = (char *)read_file(path, &n);
    if (!text) return;
    int lineno = 0;
    for (char *line = text; line;) {
        char *nl = strchr(line, '\n');
        if (nl) *nl = 0;
        lineno++;
        size_t len = strlen(line);
        if (len && line[len - 1] == '\r') line[--len] = 0;
        char *next = nl ? nl + 1 : NULL;
        if (!len || line[0] == '#' || !strcmp(line, LEDGER_HEADER)) { line = next; continue; }
        if (starts_with(line, "<<<<<<<") || starts_with(line, "=======") || starts_with(line, ">>>>>>>"))
            die("%s:%d: merge-conflict marker; resolve it (keep one row per VA) and run report --write", path, lineno);
        char *field[10];
        int nf = 0;
        for (char *f = line; f && nf < 10;) {
            char *tab = strchr(f, '\t');
            if (tab) *tab = 0;
            field[nf++] = f;
            f = tab ? tab + 1 : NULL;
            if (nf == 10 && f) nf = 11; // too many columns
        }
        if (nf != 10) die("%s:%d: expected 10 tab-separated columns", path, lineno);
        LedgerRow row = {0};
        if (!parse_hex_u32(field[0], &row.va)) die("%s:%d: bad va '%s'", path, lineno, field[0]);
        if (!parse_score(field[5], &row.current) || !parse_score(field[6], &row.best) ||
            !parse_score(field[7], &row.historical))
            die("%s:%d: bad score", path, lineno);
        if (ledger_find(l, row.va)) die("%s:%d: 0x%08x has two rows; keep one", path, lineno, row.va);
        row.unit = xstrdup(field[1]);
        row.name = xstrdup(field[2]);
        row.kind = xstrdup(field[3]);
        row.status = xstrdup(field[4]);
        row.historical_rev = xstrdup(field[8]);
        row.body_hash = xstrdup(field[9]);
        ledger_add(l, &row);
        line = next;
    }
    free(text);
}

static int cmp_row(const void *a, const void *b)
{
    uint32_t x = ((const LedgerRow *)a)->va, y = ((const LedgerRow *)b)->va;
    return x < y ? -1 : x > y;
}

static void ledger_sort(Ledger *l)
{
    qsort(l->rows.data, l->rows.len, sizeof(LedgerRow), cmp_row);
    strmap_free(&l->by_va);
    for (size_t i = 0; i < l->rows.len; i++) {
        char key[16];
        va_key(l->rows.data[i].va, key);
        strmap_put(&l->by_va, key, (int64_t)i);
    }
}

bool ledger_save(Ledger *l, const char *path)
{
    ledger_sort(l);
    FILE *f = fopen(path, "wb");
    if (!f) return false;
    fprintf(f, "%s\n", LEDGER_HEADER);
    for (size_t i = 0; i < l->rows.len; i++) {
        const LedgerRow *r = &l->rows.data[i];
        fprintf(f, "0x%08x\t%s\t%s\t%s\t%s\t%d.%02d\t%d.%02d\t%d.%02d\t%s\t%s\n", r->va, r->unit, r->name, r->kind,
                r->status, r->current / 100, r->current % 100, r->best / 100, r->best % 100, r->historical / 100,
                r->historical % 100, r->historical_rev, r->body_hash);
    }
    bool ok = !ferror(f);
    return (fclose(f) == 0) && ok;
}

static void set_str(char **dst, const char *src)
{
    if (*dst && !strcmp(*dst, src)) return;
    free(*dst);
    *dst = xstrdup(src);
}

static bool rev_is_committed(const char *rev) { return *rev && strcmp(rev, "-") && !strstr(rev, "+dirty"); }

bool ledger_record(Ledger *l, const LedgerObs *o, const char *rev)
{
    LedgerRow *r = ledger_find(l, o->va);
    if (!r) {
        LedgerRow row = {0};
        row.va = o->va;
        row.historical_rev = xstrdup("-");
        row.body_hash = xstrdup("");
        row.is_new = true;
        r = ledger_add(l, &row);
    } else if (r->seen) {
        if (o->score <= r->current) return false;
        // The better of two markers for one VA wins; fall through and record it.
    }
    bool again = r->seen;
    set_str(&r->unit, o->unit);
    set_str(&r->name, o->name);
    set_str(&r->kind, o->kind);
    set_str(&r->status, o->status);
    r->current = o->score;
    if (strcmp(r->body_hash, o->body_hash)) {
        r->best = o->score;
        set_str(&r->body_hash, o->body_hash);
    } else if (o->score > r->best)
        r->best = o->score;
    if (o->score > r->historical) {
        r->historical = o->score;
        set_str(&r->historical_rev, rev);
    } else if (o->score == r->historical && o->score > 0 && !rev_is_committed(r->historical_rev) && rev_is_committed(rev))
        set_str(&r->historical_rev, rev); // reached before on an uncommitted tree; this commit reaches it too
    r->seen = true;
    return !again;
}

size_t ledger_finish(Ledger *l)
{
    size_t absent = 0;
    for (size_t i = 0; i < l->rows.len; i++) {
        LedgerRow *r = &l->rows.data[i];
        if (r->seen) continue;
        set_str(&r->status, "ABSENT");
        set_str(&r->body_hash, "-");
        r->current = r->best = 0;
        absent++;
    }
    ledger_sort(l);
    return absent;
}

int ledger_score(const FuncResult *r)
{
    if (r->status == CMP_MATCH) return LEDGER_EXACT;
    int s = (int)(func_result_score(r) * 100.0);
    return s > LEDGER_EXACT - 1 ? LEDGER_EXACT - 1 : s < 0 ? 0 : s;
}

char *ledger_rev(const Project *p)
{
    char *head = project_head_rev(p);
    if (!*head) { free(head); return xstrdup("-"); }
    if (!project_is_dirty(p, "src include config/target.tsv")) return head;
    char *rev = xsprintf("%s+dirty", head);
    free(head);
    return rev;
}

// Removes every "// FUNCTION: <MODULE> 0x..." style marker comment from a line, in place, with the "static <name>"
// that may follow the address.
static void strip_markers(char *line, char *const tags[3])
{
    for (;;) {
        char *at = NULL;
        size_t tl = 0;
        for (int k = 0; k < 3; k++) {
            char *h = strstr(line, tags[k]);
            if (h && (!at || h < at)) { at = h; tl = strlen(tags[k]); }
        }
        if (!at) return;
        char *end = at + tl;
        while (*end && !isspace((unsigned char)*end)) end++;
        char *word = end;
        while (*word == ' ' || *word == '\t') word++;
        if (starts_with(word, "static") && (word[6] == ' ' || word[6] == '\t')) {
            end = word + 6;
            while (*end == ' ' || *end == '\t') end++;
            while (*end && !isspace((unsigned char)*end)) end++;
        }
        memmove(at, end, strlen(end) + 1);
    }
}

void ledger_body_hashes(const Project *p, const char *rel, AnnVec *anns, StrVec *hashes)
{
    char *abs = project_path(p, rel);
    size_t first = anns->len;
    annotations_scan(p, abs, anns);
    size_t n;
    char *text = (char *)read_file(abs, &n);
    if (!text) die("cannot read %s", rel);
    free(abs);
    VEC(char *) lines = {0};
    for (char *line = text; line;) {
        char *nl = strchr(line, '\n');
        if (nl) *nl = 0;
        VEC_PUSH(lines, line);
        line = nl ? nl + 1 : NULL;
    }
    char *tags[3];
    tags[0] = xsprintf("// FUNCTION: %s ", p->module);
    tags[1] = xsprintf("// STUB: %s ", p->module);
    tags[2] = xsprintf("// GLOBAL: %s ", p->module);
    char *buf = xmalloc(n + 2);
    // Markers come in line order; the markers of one line share a body and a hash.
    for (size_t i = first; i < anns->len; i++) {
        int start = anns->data[i].line;
        if (i > first && anns->data[i - 1].line == start) {
            VEC_PUSH(*hashes, xstrdup(hashes->data[hashes->len - 1]));
            continue;
        }
        int end = (int)lines.len + 1;
        for (size_t k = i + 1; k < anns->len; k++)
            if (anns->data[k].line > start) { end = anns->data[k].line; break; }
        size_t len = 0;
        for (int ln = start; ln < end; ln++) {
            char *line = lines.data[ln - 1];
            if (ln == start) strip_markers(line, tags); // only this line carries markers
            // Whitespace goes, except inside a string or character literal. A literal ends with its line at the
            // latest, so an apostrophe in a comment cannot reach further.
            size_t ll = strlen(line);
            while (ll && isspace((unsigned char)line[ll - 1])) ll--;
            char quote = 0;
            for (size_t k = 0; k < ll; k++) {
                char ch = line[k];
                if (quote) {
                    buf[len++] = ch;
                    if (ch == '\\' && k + 1 < ll) buf[len++] = line[++k];
                    else if (ch == quote) quote = 0;
                    continue;
                }
                if (isspace((unsigned char)ch)) continue;
                if (ch == '"' || ch == '\'') quote = ch;
                buf[len++] = ch;
            }
        }
        char *hex = sha256_hex(buf, len);
        hex[16] = 0;
        VEC_PUSH(*hashes, hex);
    }
    for (int k = 0; k < 3; k++) free(tags[k]);
    free(buf);
    VEC_FREE(lines);
    free(text);
}
