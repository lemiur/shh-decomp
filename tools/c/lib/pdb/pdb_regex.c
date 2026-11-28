/* A small backtracking regex for name searches: . [] [^] * + ? {m,n} | () ^ $ and \d \w \s. */
#include "pdb.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

enum { RX_CHAR, RX_ANY, RX_SET, RX_BOL, RX_EOL, RX_GROUP };

typedef struct rxn {
    int type, min, max;
    unsigned char ch;
    uint8_t set[32];
    struct rxn *next; /* next in its sequence */
    struct rxn **alts;
    int nalts;
    struct rxn *all; /* every node, for freeing */
} rxn;

struct pdb_rx {
    rxn *top;
    rxn *all;
    int icase;
};

typedef struct rxps {
    const char *s;
    pdb_rx *rx;
    int err;
} rxps;

static rxn *new_node(rxps *ps, int type)
{
    rxn *n = (rxn *)calloc(1, sizeof *n);
    if (!n) {
        ps->err = 1;
        return NULL;
    }
    n->type = type;
    n->min = n->max = 1;
    n->all = ps->rx->all;
    ps->rx->all = n;
    return n;
}

static void set_add(uint8_t *set, int c, int icase)
{
    set[(unsigned char)c >> 3] |= (uint8_t)(1u << (c & 7));
    if (icase) {
        int l = tolower(c), u = toupper(c);
        set[(unsigned char)l >> 3] |= (uint8_t)(1u << (l & 7));
        set[(unsigned char)u >> 3] |= (uint8_t)(1u << (u & 7));
    }
}

static int class_escape(uint8_t *set, char e)
{
    int neg = isupper((unsigned char)e);
    uint8_t tmp[32] = {0};
    switch (tolower((unsigned char)e)) {
    case 'd':
        for (int c = '0'; c <= '9'; c++) set_add(tmp, c, 0);
        break;
    case 'w':
        for (int c = 0; c < 256; c++)
            if (isalnum(c) || c == '_') set_add(tmp, c, 0);
        break;
    case 's':
        for (int c = 0; c < 256; c++)
            if (isspace(c)) set_add(tmp, c, 0);
        break;
    default: return 0;
    }
    for (int i = 0; i < 32; i++) set[i] |= neg ? (uint8_t)~tmp[i] : tmp[i];
    return 1;
}

static rxn *parse_alt(rxps *ps);

static rxn *parse_atom(rxps *ps)
{
    char c = *ps->s;
    rxn *n;
    if (c == '(') {
        ps->s++;
        n = parse_alt(ps);
        if (!n || *ps->s != ')') {
            ps->err = 1;
            return NULL;
        }
        ps->s++;
        return n;
    }
    if (c == '.') {
        ps->s++;
        return new_node(ps, RX_ANY);
    }
    if (c == '^') {
        ps->s++;
        return new_node(ps, RX_BOL);
    }
    if (c == '$') {
        ps->s++;
        return new_node(ps, RX_EOL);
    }
    if (c == '[') {
        ps->s++;
        n = new_node(ps, RX_SET);
        if (!n) return NULL;
        int neg = 0;
        if (*ps->s == '^') {
            neg = 1;
            ps->s++;
        }
        int first = 1;
        while (*ps->s && (*ps->s != ']' || first)) {
            int lo = (unsigned char)*ps->s++;
            first = 0;
            if (lo == '\\' && *ps->s) {
                char e = *ps->s++;
                if (class_escape(n->set, e)) continue;
                lo = (unsigned char)e;
            }
            if (ps->s[0] == '-' && ps->s[1] && ps->s[1] != ']') {
                int hi = (unsigned char)ps->s[1];
                ps->s += 2;
                for (int x = lo; x <= hi; x++) set_add(n->set, x, ps->rx->icase);
            } else {
                set_add(n->set, lo, ps->rx->icase);
            }
        }
        if (*ps->s != ']') {
            ps->err = 1;
            return NULL;
        }
        ps->s++;
        if (neg)
            for (int i = 0; i < 32; i++) n->set[i] = (uint8_t)~n->set[i];
        return n;
    }
    if (c == '*' || c == '+' || c == '?' || c == '{' || c == ')' || c == '|' || c == 0) {
        ps->err = 1;
        return NULL;
    }
    ps->s++;
    if (c == '\\') {
        char e = *ps->s;
        if (!e) {
            ps->err = 1;
            return NULL;
        }
        ps->s++;
        n = new_node(ps, RX_SET);
        if (!n) return NULL;
        if (class_escape(n->set, e)) return n;
        n->type = RX_CHAR;
        c = e == 't' ? '\t' : e == 'n' ? '\n' : e;
    } else {
        n = new_node(ps, RX_CHAR);
        if (!n) return NULL;
    }
    n->ch = (unsigned char)(ps->rx->icase ? tolower((unsigned char)c) : c);
    return n;
}

static int parse_int(rxps *ps, int *v)
{
    if (!isdigit((unsigned char)*ps->s)) return 0;
    int x = 0;
    while (isdigit((unsigned char)*ps->s)) x = x * 10 + (*ps->s++ - '0');
    *v = x;
    return 1;
}

static rxn *parse_seq(rxps *ps)
{
    rxn *head = NULL, *tail = NULL;
    while (*ps->s && *ps->s != '|' && *ps->s != ')' && !ps->err) {
        rxn *a = parse_atom(ps);
        if (!a) return NULL;
        char q = *ps->s;
        if (q == '*' || q == '+' || q == '?' || q == '{') {
            if (a->type == RX_BOL || a->type == RX_EOL) {
                ps->err = 1;
                return NULL;
            }
            ps->s++;
            if (q == '*') a->min = 0, a->max = 1 << 30;
            else if (q == '+') a->min = 1, a->max = 1 << 30;
            else if (q == '?') a->min = 0, a->max = 1;
            else {
                int lo, hi;
                if (!parse_int(ps, &lo)) {
                    ps->err = 1;
                    return NULL;
                }
                hi = lo;
                if (*ps->s == ',') {
                    ps->s++;
                    if (!parse_int(ps, &hi)) hi = 1 << 30;
                }
                if (*ps->s != '}' || hi < lo) {
                    ps->err = 1;
                    return NULL;
                }
                ps->s++;
                a->min = lo;
                a->max = hi;
            }
        }
        if (tail) tail->next = a;
        else head = a;
        tail = a;
    }
    return ps->err ? NULL : head;
}

static rxn *parse_alt(rxps *ps)
{
    rxn *g = new_node(ps, RX_GROUP);
    if (!g) return NULL;
    for (;;) {
        rxn *s = parse_seq(ps);
        if (ps->err) return NULL;
        rxn **na = (rxn **)realloc(g->alts, (size_t)(g->nalts + 1) * sizeof *na);
        if (!na) {
            ps->err = 1;
            return NULL;
        }
        g->alts = na;
        g->alts[g->nalts++] = s;
        if (*ps->s != '|') break;
        ps->s++;
    }
    return g;
}

typedef struct rxk {
    const rxn *n;
    int count;
    const char *start;
    const struct rxk *up;
} rxk;

typedef struct rxm {
    const pdb_rx *rx;
    const char *begin;
    int steps;
} rxm;

static int m_rep(rxm *m, const rxn *n, const char *s, int count, const rxk *k);

static int m_seq(rxm *m, const rxn *n, const char *s, const rxk *k)
{
    if (++m->steps > 2000000) return 0;
    if (!n) {
        if (!k) return 1;
        if (s == k->start) return m_seq(m, k->n->next, s, k->up); /* empty iteration: stop looping */
        return m_rep(m, k->n, s, k->count + 1, k->up);
    }
    return m_rep(m, n, s, 0, k);
}

static int one(const rxm *m, const rxn *n, const char *s)
{
    unsigned char c = (unsigned char)*s;
    if (!c) return 0;
    switch (n->type) {
    case RX_ANY: return 1;
    case RX_CHAR: return (m->rx->icase ? (unsigned char)tolower(c) : c) == n->ch;
    case RX_SET: return (n->set[c >> 3] >> (c & 7)) & 1;
    default: return 0;
    }
}

static int m_rep(rxm *m, const rxn *n, const char *s, int count, const rxk *k)
{
    switch (n->type) {
    case RX_BOL: return s == m->begin && m_seq(m, n->next, s, k);
    case RX_EOL: return *s == 0 && m_seq(m, n->next, s, k);
    case RX_GROUP:
        if (count < n->max) {
            rxk nk = {n, count, s, k};
            for (int i = 0; i < n->nalts; i++)
                if (m_seq(m, n->alts[i], s, &nk)) return 1;
        }
        return count >= n->min && m_seq(m, n->next, s, k);
    default: {
        /* greedy: count how far the run goes, then back off */
        int run = 0;
        while (count + run < n->max && one(m, n, s + run)) run++;
        for (;;) {
            if (count + run >= n->min && m_seq(m, n->next, s + run, k)) return 1;
            if (run == 0) return 0;
            run--;
        }
    }
    }
}

pdb_rx *pdb_rx_compile(const char *pat, int icase)
{
    pdb_rx *rx = (pdb_rx *)calloc(1, sizeof *rx);
    if (!rx) return NULL;
    rx->icase = icase;
    rxps ps = {pat, rx, 0};
    rx->top = parse_alt(&ps);
    if (ps.err || !rx->top || *ps.s) {
        pdb_rx_free(rx);
        return NULL;
    }
    return rx;
}

int pdb_rx_search(const pdb_rx *rx, const char *s)
{
    rxm m = {rx, s, 0};
    for (const char *p = s;; p++) {
        if (m_seq(&m, rx->top, p, NULL)) return 1;
        if (!*p) return 0;
    }
}

void pdb_rx_free(pdb_rx *rx)
{
    if (!rx) return;
    rxn *n = rx->all;
    while (n) {
        rxn *nx = n->all;
        free(n->alts);
        free(n);
        n = nx;
    }
    free(rx);
}
