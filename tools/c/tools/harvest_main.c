// harvest -- template instances that already match elsewhere, gathered into their own objects' units.
//   harvest [--all] [--top N]     objects ranked by such instances (unclaimed, unmarked, body claimed elsewhere)
//   harvest <X.obj> [--write]     the instance block for one object: includes, declarations, markers, instantiations
// A template body is one member of one template with its arguments emptied ("TArray<>::At(int)", as report --kinds
// counts them). When one instance of a body is claimed, the others differ only in their template arguments, so they
// match once their object's unit instantiates them with the same arguments. The block does that with explicit
// instantiations, one per instance the map gives the object, so the unit emits what retail's object emitted:
//   template TArray<TWeaponProjectile*>::TArray();
// Deleting destructors have no line of their own: they come with the class's vtable, which the constructor or
// destructor emits.
// The arguments' types are declared from src: a type the instance uses only through a pointer or reference gets a
// forward declaration (in its namespace; a nested type needs its outer class's header), and every other type the
// header that defines it. An instance whose types cannot be declared that way is left out and listed.
// Output: build\harvest\<X>.cpp, every marker a STUB. --write also creates the unit at the path skeleton gives the
// object, never over an existing file; for an object that has a unit, paste the block into it. Then match the unit
// and promote what matches.
#include "project.h"
#include "pdb.h"

#include <windows.h>
#include <dbghelp.h>

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ---- names ------------------------------------------------------------------------------------------------------

static bool word_start(const char *base, const char *s)
{
    return s == base || !(isalnum((unsigned char)s[-1]) || s[-1] == '_');
}

static const char *const g_tags[] = {"struct ", "class ", "union ", "enum "};

// The tag keyword starting at s, or -1.
static int tag_at(const char *base, const char *s)
{
    if (!word_start(base, s)) return -1;
    for (int t = 0; t < 4; t++)
        if (!strncmp(s, g_tags[t], strlen(g_tags[t]))) return t;
    return -1;
}

// The part of an undecorated signature after its calling convention, or the whole of it.
static const char *after_callconv(const char *u)
{
    static const char *const cc[] = {"__thiscall ", "__cdecl ", "__stdcall ", "__fastcall "};
    const char *best = NULL;
    size_t best_len = 0;
    for (size_t i = 0; i < 4; i++) {
        const char *q = strstr(u, cc[i]);
        if (q && (!best || q < best)) { best = q; best_len = strlen(cc[i]); }
    }
    return best ? best + best_len : u;
}

// A template body's key (report --kinds): the signature after the calling convention, every outermost template
// argument list emptied, spaces dropped.
static char *template_body(const char *u)
{
    const char *s = after_callconv(u);
    char *o = xmalloc(strlen(s) + 1), *d = o;
    int depth = 0;
    for (; *s; s++) {
        if (*s == '<') { if (!depth++) { *d++ = '<'; *d++ = '>'; } }
        else if (*s == '>') { if (depth) depth--; }
        else if (!depth && *s != ' ') *d++ = *s;
    }
    *d = 0;
    return o;
}

// The end of a name starting at s: identifiers, "::" and balanced template arguments.
static const char *name_end(const char *s)
{
    for (;;) {
        while (isalnum((unsigned char)*s) || *s == '_' || *s == ':') s++;
        if (*s != '<') return s;
        int depth = 0;
        do {
            if (*s == '<') depth++;
            else if (*s == '>') depth--;
            s++;
        } while (*s && depth);
    }
}

// Drops the struct/class/union/enum keywords.
static char *untagged(const char *s)
{
    char *o = xmalloc(strlen(s) + 1), *d = o;
    for (const char *p = s; *p;) {
        int t = tag_at(s, p);
        if (t >= 0) { p += strlen(g_tags[t]); continue; }
        *d++ = *p++;
    }
    *d = 0;
    return o;
}

// The template whose instance this is: the class of a member ("TArray"), or the function ("ClearAndDelete"), with
// its scope; and the first template argument list's text (tags kept).
static bool instance_template(const char *u, char **tmpl, char **args)
{
    const char *s = after_callconv(u);
    // The qualified name ends at the first "(" outside template arguments.
    const char *lt = NULL;
    int depth = 0;
    for (const char *p = s; *p; p++) {
        if (!strncmp(p, "operator", 8) && word_start(s, p)) break;
        if (*p == '<') { if (!depth++ && !lt) lt = p; }
        else if (*p == '>') depth--;
        else if (*p == '(' && !depth) break;
    }
    if (!lt) return false;
    const char *start = lt;
    while (start > s && (isalnum((unsigned char)start[-1]) || start[-1] == '_' || start[-1] == ':')) start--;
    // A return type may come first ("void TArray<...>::Add"): the name starts after the last space before "<".
    *tmpl = xstrndup(start, (size_t)(lt - start));
    const char *e = lt;
    depth = 0;
    do {
        if (*e == '<') depth++;
        else if (*e == '>') depth--;
        e++;
    } while (*e && depth);
    *args = xstrndup(lt + 1, (size_t)(e - lt - 2));
    return true;
}

// The explicit instantiation for one undecorated member or function template instance, or NULL (a deleting
// destructor, which the vtable brings).
static char *instantiation(const char *u)
{
    if (strchr(u, '`')) return NULL;
    const char *s = u;
    static const char *const access[] = {"public: ", "protected: ", "private: "};
    for (int i = 0; i < 3; i++)
        if (starts_with(s, access[i])) s += strlen(access[i]);
    for (;;) {
        if (starts_with(s, "virtual ")) s += 8;
        else if (starts_with(s, "static ")) s += 7;
        else break;
    }
    // Without the calling convention.
    const char *cc = after_callconv(s);
    char *t;
    if (cc != s) {
        const char *ccs = cc;
        while (ccs > s && ccs[-1] == ' ') ccs--;
        while (ccs > s && ccs[-1] != ' ') ccs--;
        t = xsprintf("%.*s%s", (int)(ccs - s), s, cc);
    } else {
        t = xstrdup(s);
    }
    // A constructor or destructor is named without its template arguments: "TArray<X>::TArray<X>(" -> "::TArray(".
    char *paren = NULL;
    {
        int depth = 0;
        for (char *p = t; *p; p++) {
            if (!strncmp(p, "operator", 8)) break;
            if (*p == '<') depth++;
            else if (*p == '>') depth--;
            else if (*p == '(' && !depth) { paren = p; break; }
        }
    }
    if (paren) {
        char *member = paren;
        int depth = 0;
        while (member > t) {
            char c = member[-1];
            if (c == '>') depth++;
            else if (c == '<') depth--;
            else if (c == ':' && !depth) break;
            member--;
        }
        char *cls_end = member >= t + 2 ? member - 2 : NULL;
        if (cls_end) {
            char *cls = cls_end;
            depth = 0;
            while (cls > t) {
                char c = cls[-1];
                if (c == '>') depth++;
                else if (c == '<') depth--;
                else if ((c == ':' || c == ' ') && !depth) break;
                cls--;
            }
            size_t cls_len = (size_t)(cls_end - cls);
            char *m = member + (*member == '~');
            if ((size_t)(paren - m) == cls_len && !strncmp(m, cls, cls_len)) {
                char *lt = strchr(m, '<');
                if (lt && lt < paren) {
                    char *n = xsprintf("%.*s%s", (int)(lt - t), t, paren);
                    free(t);
                    t = n;
                }
            }
        }
    }
    char *o = untagged(t);
    free(t);
    // Spacing: "X *" -> "X*", "X &" -> "X&", "(void)" -> "()", ", " between arguments.
    char *r = xmalloc(strlen(o) * 2 + 32), *d = r;
    d += sprintf(d, "template ");
    for (const char *p = o; *p; p++) {
        if (*p == ' ' && (p[1] == '*' || p[1] == '&')) continue;
        if (!strncmp(p, "(void)", 6)) { d += sprintf(d, "()"); p += 5; continue; }
        *d++ = *p;
        if (*p == ',' && p[1] != ' ') *d++ = ' ';
    }
    *d++ = ';';
    *d = 0;
    free(o);
    return r;
}

// ---- declarations from src --------------------------------------------------------------------------------------

typedef struct {
    StrMap index;      // unqualified type name -> index into files (first definition)
    StrVec files;      // repo-relative headers
} HeaderIndex;

static void header_index_build(const Project *p, HeaderIndex *h)
{
    StrVec headers = {0};
    project_headers(p, &headers);
    for (size_t i = 0; i < headers.len; i++) {
        char *abs = project_path(p, headers.data[i]);
        size_t n;
        char *text = (char *)read_file(abs, &n);
        free(abs);
        if (!text) continue;
        size_t fi = h->files.len;
        VEC_PUSH(h->files, xstrdup(headers.data[i]));
        for (char *line = text; line && *line;) {
            char *nl = strchr(line, '\n');
            if (nl) *nl = 0;
            // Top-level definitions only, at column 0 (a namespace's members are not indented in src): an indented
            // one is a member of a class and has another name.
            char *s = line;
            if (starts_with(s, "template")) {
                char *gt = strchr(s, '>');
                s = gt ? gt + 1 : s + strlen(s);
                while (*s == ' ' || *s == '\t') s++;
            }
            int tg = tag_at(s, s);
            if (tg >= 0 && tg < 3) {
                char *nm = s + strlen(g_tags[tg]);
                while (*nm == ' ') nm++;
                if (starts_with(nm, "__declspec(")) {
                    char *cp = strchr(nm, ')');
                    nm = cp ? cp + 1 : nm;
                    while (*nm == ' ') nm++;
                }
                char *e = nm;
                while (isalnum((unsigned char)*e) || *e == '_') e++;
                bool definition = e > nm && (strchr(e, '{') || !strchr(e, ';'));
                if (definition) {
                    char *key = xstrndup(nm, (size_t)(e - nm));
                    if (!strmap_get(&h->index, key, NULL)) strmap_put(&h->index, key, (int64_t)fi);
                    free(key);
                }
            }
            line = nl ? nl + 1 : NULL;
        }
        free(text);
        free(headers.data[i]);
    }
    VEC_FREE(headers);
}

static const char *header_of(const HeaderIndex *h, const char *unq)
{
    int64_t fi;
    return strmap_get(&h->index, unq, &fi) ? h->files.data[fi] : NULL;
}

// The unqualified name of a qualified one without template arguments ("_UI::TUIFont" -> "TUIFont").
static char *unqualified(const char *q)
{
    char *b = xstrdup(q);
    char *lt = strchr(b, '<');
    if (lt) *lt = 0;
    char *c = strrchr(b, ':');
    char *r = xstrdup(c ? c + 1 : b);
    free(b);
    return r;
}

// The header of a nested type's outermost enclosing class that src defines at column 0 ("IWoundManager::TWoundXML::
// TDamage" -> IWoundManager's), skipping namespaces, which the index does not hold; NULL when there is none.
static const char *enclosing_header(const HeaderIndex *h, const char *name)
{
    char *b = xstrdup(name);
    char *lt = strchr(b, '<');
    if (lt) *lt = 0;
    const char *r = NULL;
    for (char *seg = b, *c; !r && (c = strstr(seg, "::")); seg = c + 2) {
        *c = 0;
        r = header_of(h, seg);
        *c = ':';
    }
    free(b);
    return r;
}

// Templates whose members' bodies live in another header than the class's definition.
static const char *template_header(const HeaderIndex *h, const char *tmpl)
{
    static const char *const fixed[][2] = {
        {"TArray", "src\\Slayer\\Standard\\StdDynArray.hpp"},
        {"ClearAndDelete", "src\\Slayer\\Standard\\StdDynArray.hpp"},
        {"opt::", "src\\Slayer\\Standard\\StdSequenceOptimizers.hpp"},
        {"rtti_cast", "src\\Slayer\\Standard\\StdRTTI.h"},
        {"IInstancePtr", "src\\SrcCore\\GCore\\IInstancePtr.hpp"},
        // The XML formatter's member templates; its .hpp includes the stream classes' bodies.
        {"TXMLPropertyFormatter::", "src\\Slayer\\Standard\\TXMLPropertyFormatter.hpp"},
        {"TXMLPropertyTextStreamReader::", "src\\Slayer\\Standard\\TXMLPropertyFormatter.hpp"},
        {"TXMLPropertyTextStreamWriter::", "src\\Slayer\\Standard\\TXMLPropertyFormatter.hpp"},
        {"TXMLPropertyBinaryStreamReader::", "src\\Slayer\\Standard\\TXMLPropertyFormatter.hpp"},
        {"TXMLPropertyBinaryStreamWriter::", "src\\Slayer\\Standard\\TXMLPropertyFormatter.hpp"},
    };
    for (size_t i = 0; i < sizeof(fixed) / sizeof(fixed[0]); i++)
        if (!strcmp(tmpl, fixed[i][0]) || (ends_with_ci(fixed[i][0], "::") && starts_with(tmpl, fixed[i][0])))
            return fixed[i][1];
    char *u = unqualified(tmpl);
    const char *r = header_of(h, u);
    free(u);
    return r;
}

typedef struct {
    StrVec includes;   // repo-relative headers
    StrVec forwards;   // "namespace _UI { struct TUIFont; }" or "struct TFont;"
    StrMap seen;
} Decls;

static void add_unique(StrVec *v, StrMap *seen, const char *prefix, const char *s)
{
    char *key = xsprintf("%s%s", prefix, s);
    if (!strmap_get(seen, key, NULL)) {
        strmap_put(seen, key, 1);
        VEC_PUSH(*v, xstrdup(s));
    }
    free(key);
}

// Declares one tagged type; false (with *why) when src has nothing to declare it with.
static bool declare_type(pdb_file *pdb, const HeaderIndex *h, Decls *d, int tag, const char *name, bool complete,
                         char **why)
{
    char *unq = unqualified(name);
    const char *hdr = NULL;
    if (strchr(name, '<')) {
        char *base = xstrndup(name, (size_t)(strchr(name, '<') - name));
        hdr = template_header(h, base);
        free(base);
    }
    if (!complete && !strchr(name, '<') && tag < 3) {
        // Through a pointer: a forward declaration in its namespace, or the outer class's header when it is nested.
        const char *colon = NULL;
        for (const char *p = name; (p = strstr(p, "::")); p += 2) colon = p;
        if (!colon) {
            char *fw = xsprintf("%s%s;", g_tags[tag], name);
            add_unique(&d->forwards, &d->seen, "fw:", fw);
            free(fw);
            free(unq);
            return true;
        }
        char *outer = xstrndup(name, (size_t)(colon - name));
        bool nested = pdb_udt_by_name(pdb, outer) != 0;
        if (!nested) {
            sb b = {0};
            const char *seg = outer;
            int opened = 0;
            for (;;) {
                const char *c = strstr(seg, "::");
                sb_printf(&b, "namespace %.*s { ", (int)(c ? c - seg : (ptrdiff_t)strlen(seg)), seg);
                opened++;
                if (!c) break;
                seg = c + 2;
            }
            sb_printf(&b, "%s%s;", g_tags[tag], colon + 2);
            for (int i = 0; i < opened; i++) sb_puts(&b, " }");
            add_unique(&d->forwards, &d->seen, "fw:", sb_str(&b));
            sb_free(&b);
            free(outer);
            free(unq);
            return true;
        }
        hdr = enclosing_header(h, name);
        free(outer);
        if (!hdr) { *why = xsprintf("%s: no header defines its outer class", name); free(unq); return false; }
        add_unique(&d->includes, &d->seen, "inc:", hdr);
        free(unq);
        return true;
    }
    if (!hdr) hdr = header_of(h, unq);
    // A nested type is defined inside its outer class, whose header is the outermost enclosing class's.
    if (!hdr && strstr(name, "::")) hdr = enclosing_header(h, name);
    free(unq);
    if (!hdr) { *why = xsprintf("%s: no header in src defines it", name); return false; }
    add_unique(&d->includes, &d->seen, "inc:", hdr);
    return true;
}

// True when the name at p is a direct argument of a handle template (IInstancePtr), which stores only an ID.
static bool handle_argument(const char *base, const char *p)
{
    int depth = 0;
    for (const char *q = p; q > base; q--) {
        char c = q[-1];
        if (c == '>') depth++;
        else if (c == ',' && !depth) continue;
        else if (c == '<') {
            if (depth) { depth--; continue; }
            const char *e = q - 1, *b = e;
            while (b > base && (isalnum((unsigned char)b[-1]) || b[-1] == '_')) b--;
            return (size_t)(e - b) == 12 && !strncmp(b, "IInstancePtr", 12);
        }
    }
    return false;
}

// Declares every type an instance names. A TArray member needs its element type complete only when it is not a
// pointer; any other template's arguments are needed complete.
static bool declare_instance(pdb_file *pdb, const HeaderIndex *h, Decls *d, const char *u, const char *tmpl,
                             const char *args, char **why)
{
    const char *th = template_header(h, tmpl);
    if (!th) { *why = xsprintf("%s: no header in src defines the template", tmpl); return false; }
    bool tarray = !strcmp(tmpl, "TArray");
    const char *s = after_callconv(u);
    // The types: every tagged name in the signature, the element type complete as above.
    for (const char *p = s; *p; p++) {
        int tag = tag_at(s, p);
        if (tag < 0) continue;
        const char *n = p + strlen(g_tags[tag]);
        const char *e = name_end(n);
        char *name = xstrndup(n, (size_t)(e - n));
        const char *after = e;
        while (*after == ' ') after++;
        bool through_ptr = *after == '*' || *after == '&' || starts_with(after, "const *") ||
                           starts_with(after, "const &");
        bool complete = !through_ptr;
        // Inside the template's own arguments: TArray's element through a pointer stays a pointer use; anything
        // else a non-TArray template takes is needed complete.
        bool in_args = p >= strstr(u, args) && p < strstr(u, args) + strlen(args);
        if (!tarray && in_args) complete = true;
        if (tarray && in_args && !through_ptr) complete = true;
        // A handle template holds its argument by ID or pointer: IInstancePtr<T> needs T declared, not defined.
        if (handle_argument(s, p)) complete = false;
        // Template arguments of a type are declared with it (scanned separately below as the loop goes on).
        char *nm = untagged(name);
        bool ok = declare_type(pdb, h, d, tag, nm, complete, why);
        free(nm);
        free(name);
        if (!ok) return false;
    }
    add_unique(&d->includes, &d->seen, "inc:", th);
    return true;
}

// A body's key across instances: the instance's own template arguments written as "T" wherever they occur, so that
// "SetLength(int,X * const &)" in TArray<X *> and "SetLength(int,Y * const &)" in TArray<Y *> agree; then
// template_body.
static char *body_key(const char *u)
{
    char *tmpl, *args;
    if (!instance_template(u, &tmpl, &args) || !*args) return template_body(u);
    sb b = {0};
    size_t n = strlen(args);
    for (const char *p = u; *p;) {
        if (!strncmp(p, args, n)) { sb_puts(&b, "T"); p += n; }
        else sb_putc(&b, *p++);
    }
    char *r = template_body(sb_str(&b));
    sb_free(&b);
    free(tmpl);
    free(args);
    return r;
}

// ---- the objects --------------------------------------------------------------------------------------------------

typedef struct {
    uint32_t va;
    const char *name;
    char *und;
    char *body;
    char *owner;
} Inst;

typedef struct {
    Project p;
    PeImage pe;
    MapFile map;
    VEC(uint32_t) marked;   // every FUNCTION or STUB marker's VA
    VEC(uint32_t) claimed;  // every FUNCTION marker's VA
    StrMap body_claimed;    // template body -> claimed instances
    StrMap unit_objs;       // lowercase object name of every unit -> index into unit_paths
    StrVec unit_paths;
    VEC(Inst) insts;        // every game template instance in the map
} World;

static char *lower(const char *s)
{
    char *o = xstrdup(s);
    for (char *p = o; *p; p++) *p = (char)tolower((unsigned char)*p);
    return o;
}

static void world_load(World *w)
{
    project_load(&w->p);
    project_load_retail(&w->p, &w->pe, &w->map);
    StrVec files = {0};
    project_headers(&w->p, &files);
    project_units(&w->p, &files);
    AnnVec anns = {0};
    for (size_t i = 0; i < files.len; i++) {
        char *abs = project_path(&w->p, files.data[i]);
        annotations_scan(&w->p, abs, &anns);
        free(abs);
        if (ends_with_ci(files.data[i], ".cpp")) {
            char *obj = xsprintf("%.*s.obj", (int)(strlen(path_basename(files.data[i])) - 4),
                                 path_basename(files.data[i]));
            char *lo = lower(obj);
            strmap_put(&w->unit_objs, lo, (int64_t)w->unit_paths.len);
            VEC_PUSH(w->unit_paths, xstrdup(files.data[i]));
            free(lo);
            free(obj);
        }
        free(files.data[i]);
    }
    VEC_FREE(files);
    for (size_t i = 0; i < anns.len; i++) {
        if (anns.data[i].kind == ANN_GLOBAL || anns.data[i].static_name) continue;
        VEC_PUSH(w->marked, anns.data[i].va);
        if (anns.data[i].kind == ANN_FUNCTION) VEC_PUSH(w->claimed, anns.data[i].va);
    }
    sort_u32(w->marked.data, w->marked.len);
    sort_u32(w->claimed.data, w->claimed.len);

    char und[8192];
    for (size_t i = 0; i < w->map.nsym; i++) {
        const MapSym *s = &w->map.sym[i];
        if (!s->is_func || !map_owner_is_game(s->owner) || !pe_is_code(&w->pe, s->va) ||
            (i && w->map.sym[i - 1].va == s->va))
            continue;
        if (!strstr(s->name, "?$")) continue;
        if (!UnDecorateSymbolName(s->name, und, sizeof(und), UNDNAME_COMPLETE)) continue;
        if (strstr(und, "_namespace::")) continue;
        Inst in = {s->va, s->name, xstrdup(und), body_key(und), s->owner};
        if (bsearch_u32(w->claimed.data, w->claimed.len, s->va)) {
            int64_t n = 0;
            strmap_get(&w->body_claimed, in.body, &n);
            strmap_put(&w->body_claimed, in.body, n + 1);
        }
        VEC_PUSH(w->insts, in);
    }
}

// An instance to harvest: unmarked, and its body claimed at another instance.
static bool harvestable(const World *w, const Inst *in)
{
    if (bsearch_u32(w->marked.data, w->marked.len, in->va)) return false;
    int64_t n = 0;
    return strmap_get(&w->body_claimed, in->body, &n) && n > 0;
}

typedef struct {
    const char *obj;
    size_t harvestable, declarable;
    bool has_unit;
} ObjRow;

static int cmp_rows(const void *a, const void *b)
{
    const ObjRow *x = a, *y = b;
    if (x->declarable != y->declarable) return x->declarable < y->declarable ? 1 : -1;
    return strcmp(x->obj, y->obj);
}

// Notes the class whose vtable an instance brings: a constructor's or a destructor's class, named up to its own "::"
// outside its template arguments ("TArray<scripting::TLinkedSequence>").
static void note_vtable_class(StrMap *classes, const Inst *in)
{
    if (!strstr(in->und, "::~") && strstr(in->name, "??0") != in->name) return;
    const char *q = after_callconv(in->und);
    const char *e = q;
    for (int depth = 0; *e; e++) {
        if (*e == '<') depth++;
        else if (*e == '>') depth--;
        else if (!depth && e[0] == ':' && e[1] == ':') break;
    }
    char *cls = *e ? xstrndup(q, (size_t)(e - q)) : xstrdup(q);
    strmap_put(classes, cls, 1);
    free(cls);
}

// One object's block. Returns the number of instances it instantiates (markers written).
static size_t object_block(World *w, pdb_file *pdb, const HeaderIndex *h, const char *obj, sb *out, StrVec *left_out,
                           size_t *harvest_count)
{
    Decls d = {0};
    VEC(const Inst *) take = {0};
    StrVec lines = {0};
    StrMap ctor_classes = {0};
    *harvest_count = 0;
    for (size_t i = 0; i < w->insts.len; i++) {
        const Inst *in = &w->insts.data[i];
        if (_stricmp(in->owner, obj)) continue;
        if (!harvestable(w, in)) {
            // A constructor or destructor the unit already emits brings its class's vtable too.
            if (bsearch_u32(w->marked.data, w->marked.len, in->va)) note_vtable_class(&ctor_classes, in);
            continue;
        }
        (*harvest_count)++;
        char *tmpl, *args, *why = NULL;
        if (!instance_template(in->und, &tmpl, &args)) continue;
        Decls fresh = {0};
        bool ok = declare_instance(pdb, h, &fresh, in->und, tmpl, args, &why);
        if (!ok) {
            VEC_PUSH(*left_out, xsprintf("%08x %s  (%s)", in->va, in->name, why));
            free(why);
        } else {
            for (size_t k = 0; k < fresh.includes.len; k++) add_unique(&d.includes, &d.seen, "inc:", fresh.includes.data[k]);
            for (size_t k = 0; k < fresh.forwards.len; k++) add_unique(&d.forwards, &d.seen, "fw:", fresh.forwards.data[k]);
            char *line = instantiation(in->und);
            VEC_PUSH(lines, line);
            if (line) note_vtable_class(&ctor_classes, in);
            VEC_PUSH(take, in);
        }
        free(tmpl);
        free(args);
    }
    // A deleting destructor stays only when its class's constructor or destructor is instantiated.
    size_t kept = 0;
    for (size_t i = 0; i < take.len; i++) {
        const Inst *in = take.data[i];
        if (strchr(in->und, '`')) {
            const char *q = after_callconv(in->und);
            const char *e = strstr(q, "::`");
            char *cls = e ? xstrndup(q, (size_t)(e - q)) : xstrdup(q);
            bool emitted = strmap_get(&ctor_classes, cls, NULL);
            free(cls);
            if (!emitted) {
                VEC_PUSH(*left_out, xsprintf("%08x %s  (its class's vtable is not emitted here)", in->va, in->name));
                take.data[i] = NULL;
                continue;
            }
        }
        kept++;
    }
    for (size_t i = 0; i < d.includes.len; i++) sb_printf(out, "#include \"%s\"\n", d.includes.data[i]);
    if (d.forwards.len) sb_puts(out, "\n");
    for (size_t i = 0; i < d.forwards.len; i++) sb_printf(out, "%s\n", d.forwards.data[i]);
    sb_puts(out, "\n");
    // Each instance's marker above its instantiation; the deleting destructors, which have none, after them.
    for (size_t i = 0; i < take.len; i++)
        if (take.data[i] && lines.data[i])
            sb_printf(out, "// STUB: SHH 0x%08x %s\n%s\n", take.data[i]->va, take.data[i]->name, lines.data[i]);
    for (size_t i = 0; i < take.len; i++)
        if (take.data[i] && !lines.data[i]) sb_printf(out, "// STUB: SHH 0x%08x %s\n", take.data[i]->va, take.data[i]->name);
    return kept;
}

// An include line as the unit spells it: by name when the header is in the unit's folder or an include directory,
// else relative to the unit.
static char *include_spelling(const Project *p, const char *unit_rel, const char *hdr_rel)
{
    char *udir = path_dirname(unit_rel), *hdir = path_dirname(hdr_rel);
    char *r = NULL;
    if (!_stricmp(udir, hdir)) r = xstrdup(path_basename(hdr_rel));
    // include_dirs: c:\slayer\pc\<below src>
    const char *orig = p->orig_root;
    for (const char *s = p->include_dirs; !r && s && *s;) {
        const char *e = strchr(s, ';');
        size_t n = e ? (size_t)(e - s) : strlen(s);
        char *dir = xstrndup(s, n);
        if (orig && strlen(dir) > strlen(orig) && !_strnicmp(dir, orig, strlen(orig))) {
            char *below = xsprintf("src%s", dir + strlen(orig));
            if (!_stricmp(below, hdir)) r = xstrdup(path_basename(hdr_rel));
            free(below);
        }
        free(dir);
        s = e ? e + 1 : NULL;
    }
    if (!r) {
        // Relative: up from the unit's folder to the common ancestor, then down.
        StrVec uc = {0}, hc = {0};
        for (char *t = strtok(udir, "\\"); t; t = strtok(NULL, "\\")) VEC_PUSH(uc, t);
        for (char *t = strtok(hdir, "\\"); t; t = strtok(NULL, "\\")) VEC_PUSH(hc, t);
        size_t common = 0;
        while (common < uc.len && common < hc.len && !_stricmp(uc.data[common], hc.data[common])) common++;
        sb b = {0};
        for (size_t i = common; i < uc.len; i++) sb_puts(&b, "../");
        for (size_t i = common; i < hc.len; i++) sb_printf(&b, "%s/", hc.data[i]);
        sb_puts(&b, path_basename(hdr_rel));
        r = xstrdup(sb_str(&b));
        sb_free(&b);
        VEC_FREE(uc);
        VEC_FREE(hc);
    }
    free(udir);
    free(hdir);
    return r;
}

static char *skeleton_unit_path(const Project *p, const char *obj)
{
    char *exe = project_path(p, "build\\tools\\skeleton.exe");
    char *cmd = xsprintf("\"%s\" %s", exe, obj);
    int code = 0;
    char *out = run_capture(cmd, p->root, &code);
    free(cmd);
    free(exe);
    char *arrow = out ? strstr(out, " -> ") : NULL;
    if (!arrow) return NULL;
    char *s = arrow + 4, *e = s;
    while (*e && *e != '\r' && *e != '\n') e++;
    return xstrndup(s, (size_t)(e - s));
}

int main(int argc, char **argv)
{
    set_tool_name("harvest");
    const char *obj = NULL;
    bool write = false, all = false;
    size_t top = 40;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--write")) write = true;
        else if (!strcmp(argv[i], "--all")) all = true;
        else if (!strcmp(argv[i], "--top") && i + 1 < argc) top = (size_t)atoi(argv[++i]);
        else if (argv[i][0] != '-' && !obj) obj = argv[i];
        else { fprintf(stderr, "usage: harvest [--all] [--top N] | harvest <X.obj> [--write]\n"); return 2; }
    }
    World w = {0};
    world_load(&w);
    HeaderIndex h = {0};
    header_index_build(&w.p, &h);
    char *xpdb_path = path_join(w.p.x360_dir, "Slayer_r.pdb");
    wchar_t wpdb[MAX_PATH];
    MultiByteToWideChar(CP_ACP, 0, xpdb_path, -1, wpdb, MAX_PATH);
    pdb_file pdb;
    char err[512];
    if (pdb_open(&pdb, wpdb, err, sizeof(err))) die("%s: %s", xpdb_path, err);

    if (!obj) {
        StrMap seen = {0};
        VEC(ObjRow) rows = {0};
        for (size_t i = 0; i < w.insts.len; i++) {
            const Inst *in = &w.insts.data[i];
            if (!harvestable(&w, in) || strmap_get(&seen, in->owner, NULL)) continue;
            strmap_put(&seen, in->owner, 1);
            sb block = {0};
            StrVec left = {0};
            size_t hv = 0;
            size_t kept = object_block(&w, &pdb, &h, in->owner, &block, &left, &hv);
            char *lo = lower(in->owner);
            ObjRow r = {in->owner, hv, kept, strmap_get(&w.unit_objs, lo, NULL)};
            free(lo);
            VEC_PUSH(rows, r);
            sb_free(&block);
            for (size_t k = 0; k < left.len; k++) free(left.data[k]);
            VEC_FREE(left);
        }
        qsort(rows.data, rows.len, sizeof(ObjRow), cmp_rows);
        size_t th = 0, td = 0, tu = 0;
        for (size_t i = 0; i < rows.len; i++) {
            th += rows.data[i].harvestable;
            td += rows.data[i].declarable;
            if (!rows.data[i].has_unit) tu += rows.data[i].declarable;
        }
        printf("instances whose body is claimed elsewhere: %zu in %zu objects; declarable from src %zu (%zu in objects "
               "with no unit)\n",
               th, rows.len, td, tu);
        printf("%9s %12s  %-4s  object\n", "declarable", "harvestable", "unit");
        for (size_t i = 0; i < rows.len && (all || i < top); i++)
            printf("%9zu %12zu  %-4s  %s\n", rows.data[i].declarable, rows.data[i].harvestable,
                   rows.data[i].has_unit ? "yes" : "no", rows.data[i].obj);
        return 0;
    }

    sb block = {0};
    StrVec left = {0};
    size_t hv = 0;
    size_t kept = object_block(&w, &pdb, &h, obj, &block, &left, &hv);
    char *lo = lower(obj);
    int64_t ui = -1;
    bool has_unit = strmap_get(&w.unit_objs, lo, &ui);
    free(lo);
    char *unit = has_unit ? path_norm(w.unit_paths.data[ui]) : skeleton_unit_path(&w.p, obj);
    // Includes spelled for the unit's folder.
    sb text = {0};
    const char *b = sb_str(&block);
    for (const char *line = b; *line;) {
        const char *nl = strchr(line, '\n');
        size_t n = nl ? (size_t)(nl - line) : strlen(line);
        if (unit && starts_with(line, "#include \"")) {
            char *hdr = xstrndup(line + 10, n - 11);
            char *sp = include_spelling(&w.p, unit, hdr);
            sb_printf(&text, "#include \"%s\"\r\n", sp);
            free(sp);
            free(hdr);
        } else {
            sb_putn(&text, line, n);
            sb_puts(&text, "\r\n");
        }
        line = nl ? nl + 1 : line + n;
    }
    char *dir = project_path(&w.p, "build\\harvest");
    make_dirs(dir);
    char *stem = xstrndup(obj, strlen(obj) - (ends_with_ci(obj, ".obj") ? 4 : 0));
    char *out_path = xsprintf("%s\\%s.cpp", dir, stem);
    write_file(out_path, sb_str(&text), strlen(sb_str(&text)));
    printf("%s: %zu instances whose body is claimed elsewhere, %zu in the block, %zu left out\n", obj, hv, kept,
           left.len);
    for (size_t i = 0; i < left.len; i++) printf("  left out: %s\n", left.data[i]);
    printf("  wrote %s\n", out_path);
    if (has_unit) printf("  %s has a unit, %s: paste the block into it\n", obj, unit);
    else if (unit) printf("  unit: %s\n", unit);
    if (write && !has_unit && unit && kept) {
        char *abs = project_path(&w.p, unit);
        if (file_exists(abs)) printf("  %s exists: not written\n", unit);
        else {
            char *d2 = path_dirname(abs);
            make_dirs(d2);
            free(d2);
            write_file(abs, sb_str(&text), strlen(sb_str(&text)));
            printf("  wrote %s\n", unit);
        }
        free(abs);
    }
    pdb_close(&pdb);
    return 0;
}
