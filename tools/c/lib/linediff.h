// linediff.h -- which lines of a text are unchanged from another text (a longest common subsequence of lines).
#pragma once
#include "util.h"

// For each line of `ours` (0-based), whether it is part of a longest common subsequence of lines with `theirs`:
// text that was not changed, added or moved. Lines are compared without trailing whitespace, so CRLF and LF texts
// compare equal. *unchanged is malloc'd, *nlines is the number of lines of `ours`.
// Returns false, with nothing allocated, when the two differ over a stretch too long to compare (more than 64
// million line pairs between their common start and common end): the caller must treat every line as changed.
bool linediff_unchanged(const char *ours, const char *theirs, bool **unchanged, size_t *nlines);
