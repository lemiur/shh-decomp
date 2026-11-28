// rules -- the rule checker (decomp-code-rules). The checks are in lib/rulecheck.c; [match] findings make the
// function they fall in MATCH-PENDING, advisory ones (R7 placeholder names) are open work.
//   rules [files...] [--advisory]       default: every unit and header
// Exit 1 when any [match] finding exists.
#include "rulecheck.h"

#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv)
{
    set_tool_name("rules");
    bool advisory = false;
    StrVec files = {0};
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--advisory")) advisory = true;
        else VEC_PUSH(files, path_norm(argv[i]));
    }
    Project p;
    project_load(&p);
    // Duplicate checks need every file; findings are printed only for the requested ones.
    RuleCheck rc = {0};
    rulecheck_project(&rc, &p, advisory);
    int match_findings = 0, adv = 0;
    StrMap pending = {0};
    for (size_t i = 0; i < rc.findings.len; i++) {
        const RuleFinding *f = &rc.findings.data[i];
        bool wanted = !files.len;
        for (size_t k = 0; k < files.len && !wanted; k++) wanted = !_stricmp(files.data[k], f->file);
        if (!wanted) continue;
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
    int claimed = 0, marked = 0;
    for (size_t k = 0; k < rc.anns.len; k++) {
        const Annotation *a = &rc.anns.data[k];
        if (a->kind != ANN_FUNCTION) continue;
        claimed++;
        if (a->pending) {
            char key[32];
            snprintf(key, sizeof(key), "0x%08x", a->va);
            if (!strmap_get(&pending, key, NULL)) marked++;
            strmap_put(&pending, key, 1);
        }
    }
    printf("rules: %d [match] finding(s), %d advisory; claimed functions %d, MATCH-PENDING %zu (%d by marker), "
           "rule-clean %d\n",
           match_findings, adv, claimed, pending.len, marked, claimed - (int)pending.len);
    return match_findings ? 1 : 0;
}
