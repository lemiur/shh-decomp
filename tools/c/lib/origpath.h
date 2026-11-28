// origpath.h -- how the original build spelled its source directories, from the __FILE__ strings the retail DLL
// embeds ("c:\slayer\PC\SrcCore\GCore\GObjects\AI.cpp", "c:\slayer\pc\srccore\gcore\gobjects\InstanceManager.h").
// The X360 PDB records source paths in lowercase; these strings give the case back.
#pragma once
#include "image.h"

// Where a spelling comes from, best first.
enum {
    ORIG_TIER_UNIT = 0,     // a unit (.cpp, .c) under the root as the contract spells it: the path cl was given
    ORIG_TIER_HEADER = 1,   // a header under that root: found beside the file that included it
    ORIG_TIER_INCLUDE = 2,  // any file under the root in another spelling: found through an include directory
    ORIG_TIERS = 3
};

typedef struct {
    char *key;              // the directory below the root, lowercase, "\"-separated ("srccore\gcore\gobjects")
    char *spelling;         // its last component, as embedded ("GObjects")
    uint32_t votes[ORIG_TIERS]; // distinct embedded paths that spell it this way, per tier
} OrigDir;

typedef struct {
    char *key;              // the file below the root, lowercase
    char *path;             // the whole path as embedded, "." and ".." resolved
    int tier;
} OrigFile;

typedef struct {
    VEC(OrigDir) dirs;      // in the order the image gives them
    VEC(OrigFile) files;    // one per distinct embedded path
} OrigPaths;                // zero-initialise

// Collects every embedded path under `root` (the contract's orig_root, "c:\slayer\PC"; matched without case).
void origpaths_scan(OrigPaths *o, const PeImage *pe, const char *root);
// The spelling of one directory (`dir_lower`: its path below the root, lowercase), or NULL when no embedded path
// goes through it. The best tier that has a spelling decides; within the tier, the most paths; then the first
// seen. *tier, when not NULL, receives that tier.
const char *origpaths_dir(const OrigPaths *o, const char *dir_lower, int *tier);
// The embedded path of one file (`file_lower`: its path below the root, lowercase), best tier first, or NULL.
const OrigFile *origpaths_file(const OrigPaths *o, const char *file_lower);
