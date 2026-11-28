// rules -- the rule checker (decomp-code-rules). The checks are in lib/rulecheck.c; [match] findings make the
// function they fall in MATCH-PENDING, advisory ones (R7 placeholder names) are open work.
//   rules [files...] [--advisory] [--upstream]       default: every unit and header
// With files, the findings and the totals cover those files' markers only. Every file is still read: R1 and R2
// compare across files.
// A vendored file (config\vendored.tsv) answers only for the lines that differ from its upstream reference: a
// finding on an unchanged line is counted, not printed. --upstream prints those too, marked [upstream], and reads
// every reference, so that each one that cannot be read is warned about.
// Exit 1 when any [match] finding is printed.
#include "rulecheck.h"

#include <stdlib.h>
#include <string.h>

static bool wanted(const StrVec *files, const char *file)
{
    if (!files->len) return true;
    for (size_t k = 0; k < files->len; k++)
        if (!_stricmp(files->data[k], file)) return true;
    return false;
}

int main(int argc, char **argv)
{
    set_tool_name("rules");
    bool advisory = false, upstream = false;
    StrVec files = {0};
    Project p;
    project_load(&p);
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--advisory")) advisory = true;
        else if (!strcmp(argv[i], "--upstream")) upstream = true;
        else if (argv[i][0] == '-') { fprintf(stderr, "usage: rules [files...] [--advisory] [--upstream]\n"); return 2; }
        else {
            // A file is named relative to the checkout; an absolute path under it is accepted.
            char *f = path_norm(argv[i]);
            size_t rn = strlen(p.root);
            if (!_strnicmp(f, p.root, rn) && f[rn] == '\\') f += rn + 1;
            char *abs = project_path(&p, f);
            if (!file_exists(abs)) die("no file %s in this checkout", f);
            free(abs);
            VEC_PUSH(files, f);
        }
    }
    // Duplicate checks need every file; the findings and the totals are for the requested ones.
    RuleCheck rc = {0};
    rc.check_references = upstream;
    rulecheck_project(&rc, &p, advisory);
    int match_findings = 0, adv = 0, in_upstream = 0;
    StrMap pending = {0};
    for (size_t i = 0; i < rc.findings.len; i++) {
        const RuleFinding *f = &rc.findings.data[i];
        if (!wanted(&files, f->file)) continue;
        const Annotation *in = rulecheck_function(&rc, f);
        char where[32] = "file scope";
        if (in) {
            snprintf(where, sizeof(where), "0x%08x", in->va);
            if (f->match_tier && in->kind == ANN_FUNCTION) strmap_put(&pending, where, 1);
        }
        printf("%s:%d: %s %s %s (%s)\n", f->file, f->line, f->rule, f->match_tier ? "[match]" : "[advisory]", f->msg, where);
        match_findings += f->match_tier;
        adv += !f->match_tier;
    }
    // Findings on the unchanged upstream lines of vendored files: counted, and listed only on request.
    for (size_t i = 0; i < rc.upstream.len; i++) {
        const RuleFinding *f = &rc.upstream.data[i];
        if (!wanted(&files, f->file)) continue;
        in_upstream++;
        if (upstream) printf("%s:%d: %s [upstream] %s (unmodified upstream text: not counted)\n", f->file, f->line, f->rule, f->msg);
    }
    // A vendored file whose reference could not be used was checked in full.
    for (size_t i = 0; i < rc.warnings.len; i++) {
        const char *w = rc.warnings.data[i], *colon = strchr(w, ':');
        char *file = xstrndup(w, colon ? (size_t)(colon - w) : strlen(w));
        if (wanted(&files, file)) printf("warning: %s\n", w);
        free(file);
    }
    int claimed = 0, marked = 0;
    for (size_t k = 0; k < rc.anns.len; k++) {
        const Annotation *a = &rc.anns.data[k];
        if (a->kind != ANN_FUNCTION || !wanted(&files, a->file)) continue;
        claimed++;
        if (a->pending) {
            char key[32];
            snprintf(key, sizeof(key), "0x%08x", a->va);
            if (!strmap_get(&pending, key, NULL)) marked++;
            strmap_put(&pending, key, 1);
        }
    }
    printf("rules: %d [match] finding(s), %d advisory (%d in unmodified upstream text); claimed functions %d, "
           "MATCH-PENDING %zu (%d by marker), rule-clean %d",
           match_findings, adv, in_upstream, claimed, pending.len, marked, claimed - (int)pending.len);
    if (files.len) printf("; in the %zu file(s) given", files.len);
    printf("\n");
    return match_findings ? 1 : 0;
}
