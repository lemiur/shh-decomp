// project.h -- the checkout, its configuration, its units and their annotations, and the VC8 compile driver.
#pragma once
#include "util.h"
#include "image.h"

typedef struct {
    char *root;             // this checkout
    char *main_root;        // the main checkout (differs in a lane worktree)
    // config/target.tsv (versioned): the contract
    char *module;           // annotation module tag, "SHH"
    char *binary, *binary_sha256, *map_name, *map_sha256;
    char *cflags;
    char *orig_root;        // the original build root (__FILE__), "c:\slayer\PC"; "" to compile from the checkout
    char *include_dirs;     // original include directories, ";"-separated, spelled as the original project did
    bool lock_orig_root;    // compile through orig_root itself, under its machine-wide lock (the gate)
    uint32_t image_base;
    char *x360_pdb_sha256, *x360_map_sha256; // the evidence build's files ("" when the contract names none)
    // config/local.tsv (machine paths). A key it does not set falls back to the environment (VS80COMNTOOLS for
    // vc8_dir, DXSDK_DIR for include_extra), then to a default relative to the main checkout.
    char *retail_dir, *vc8_dir, *include_extra;
    char *x360_dir;         // the Xbox 360 evidence build (Slayer_r.map, Slayer_r.pdb)
    char *game_dir;         // an installed copy of the PC game, for its data (the shader paks); "" when not set
    char *local_path;       // the config/local.tsv that was read, or NULL
    // Where each machine path came from: "local.tsv", the environment variable's name, or "default".
    const char *retail_dir_from, *vc8_dir_from, *include_extra_from, *x360_dir_from, *game_dir_from;
} Project;

void project_load(Project *p);
char *project_path(const Project *p, const char *rel);     // root\rel
char *project_retail_binary(const Project *p);
char *project_retail_map(const Project *p);
// Loads the retail image and map, verifying both against the contract's hashes (dies on mismatch).
void project_load_retail(const Project *p, PeImage *pe, MapFile *map);

// config/shaders.tsv (versioned): the game's shader paks, which the HLSL under shaders\ is matched against
// (shaderpak match), and the compiler that builds it. Pak paths are relative to game_dir.
typedef struct {
    char *compiler;         // the D3DX DLL whose D3DXCompileShaderFromFileA builds the shaders, "d3dx9_38.dll"
    char *compiler_version; // the creator string in every pak shader's constant table
    uint32_t flags;         // D3DXSHADER_* compile flags
    char *pak, *pak_sha256;
    char *pak_low, *pak_low_sha256; // the low-quality set
    char *low_defines;      // NAME=VALUE pairs separated by ';' that build the low-quality set; "" while unknown
} ShaderContract;

// Reads config/shaders.tsv; false when the checkout has none.
bool project_load_shaders(const Project *p, ShaderContract *c);

typedef enum { ANN_FUNCTION, ANN_STUB, ANN_GLOBAL } AnnKind;

typedef struct {
    AnnKind kind;
    uint32_t va;
    char *file;             // repo-relative
    int line;
    char *signature;        // the first non-comment line after the marker
    char *pending;          // text of a "// MATCH-PENDING:" line in the marker block, or NULL
    char *static_name;      // "... 0x<VA> static <name>": the file-static function the marker claims, or NULL
} Annotation;

typedef VEC(Annotation) AnnVec;

// Scans one file for "// FUNCTION: <MODULE> 0x...", "// STUB: ..." and "// GLOBAL: ..." markers. A FUNCTION or STUB
// marker may name a file-static function after its address ("// FUNCTION: SHH 0x10099080 static Permute"): the map
// lists no statics, so the name finds the function in the unit's object (compare.h, "File-static functions").
void annotations_scan(const Project *p, const char *path, AnnVec *out);
// Every unit: src\**\*.cpp, repo-relative, sorted.
void project_units(const Project *p, StrVec *out);
// Every header under include\ and src\.
void project_headers(const Project *p, StrVec *out);
// Compiles one unit with VC8 into obj_path; the compiler's output goes to log_path, naming files by their paths in the
// checkout. Returns cl's exit code. The object is the same with and without lock_orig_root.
// The command line is the contract's cflags, the unit's "// flags:" line (unless use_unit_flags is false: a flag
// sweep that replaces it), then extra_flags. "// path:" gives the original case of a path below src.
int compile_unit(const Project *p, const char *src_path, const char *obj_path, const char *log_path,
                 const char *extra_flags, bool use_unit_flags);
// Removes every "w\<id>\" that follows a separator from compiler text of *size bytes, in place, whatever number of
// backslashes separates the components (they double in a string literal, and again when it is stringised).
void strip_checkout_id(char *text, size_t *size, const char *id);
// The hash VC8 on that computer puts in the anonymous-namespace names ("?A0x<hash>") of a source at a full path, and a
// path "<stem><32 digits>.i" that has the same hash as `path`.
uint32_t anonymous_hash(const char *computer, const char *path);
char *path_hashed_like(const char *stem, const char *computer, const char *path);
// The checkout's HEAD commit (40 hex digits), or "" outside git.
char *project_head_rev(const Project *p);
// True when git reports uncommitted changes under the given paths (space-separated, repo-relative).
bool project_is_dirty(const Project *p, const char *paths);
