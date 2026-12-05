// util.h -- memory, strings, files, hashing, processes and a string hash table shared by every tool.
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#if defined(__GNUC__)
#define SHH_PRINTF(a, b) __attribute__((format(printf, a, b)))
#else
#define SHH_PRINTF(a, b)
#endif

// Prints "<tool>: <message>" to stderr and exits with status 2 (usage, input or internal error).
void die(const char *fmt, ...) SHH_PRINTF(1, 2);
void set_tool_name(const char *name);

void *xmalloc(size_t n);
void *xcalloc(size_t count, size_t n);
void *xrealloc(void *p, size_t n);
char *xstrdup(const char *s);
char *xstrndup(const char *s, size_t n);
char *xsprintf(const char *fmt, ...) SHH_PRINTF(1, 2);

// Growable array of fixed-size elements: VEC(T) v = {0}; VEC_PUSH(v, x);
#define VEC(T) struct { T *data; size_t len, cap; }
#define VEC_PUSH(v, x) do { if ((v).len == (v).cap) { (v).cap = (v).cap ? (v).cap * 2 : 16; \
    (v).data = xrealloc((v).data, (v).cap * sizeof(*(v).data)); } (v).data[(v).len++] = (x); } while (0)
#define VEC_FREE(v) do { free((v).data); (v).data = NULL; (v).len = (v).cap = 0; } while (0)

typedef VEC(char *) StrVec;

bool starts_with(const char *s, const char *prefix);
bool ends_with_ci(const char *s, const char *suffix);
char *trim(char *s);                    // in place, returns the trimmed start
bool parse_hex_u32(const char *s, uint32_t *out); // accepts an optional 0x prefix

// Compiler flags given on a tool's command line (--flags=, --variant). Git Bash (MSYS) rewrites an argument that
// starts with "/" into a Windows path, so "/Oi" arrives as "C:/Program Files/Git/Oi". A value that starts with a
// drive path is therefore not flags: flags_mangled tells, and check_flags stops the tool (exit 2) with a message
// that names the option and MSYS_NO_PATHCONV=1.
bool flags_mangled(const char *value);
void check_flags(const char *option, const char *value);

// Files. read_file returns NULL when the file cannot be read; the buffer is NUL-terminated.
uint8_t *read_file(const char *path, size_t *size);
bool write_file(const char *path, const void *data, size_t size);
bool file_exists(const char *path);
bool dir_exists(const char *path);
void make_dirs(const char *path);       // mkdir -p
void remove_tree(const char *path);     // rm -rf (refuses an empty or root path)
// A folder of this process alone: "<parent>\run-<pid>", created empty, and removed when the process exits (exit and
// die; atexit). Two runs of a tool therefore never write the same file. A killed process leaves its folder; the next
// call for the same parent removes the folders of processes that no longer run.
char *run_dir(const char *parent);
// Moves a file a run made onto its shared name. It is a rename on one volume, so a reader sees the old file or the
// new one, never part of one. Returns false and leaves both files when dst cannot be replaced (another process
// holds it open for longer than a second).
bool publish_file(const char *src, const char *dst);
char *path_join(const char *a, const char *b);
const char *path_basename(const char *p);
char *path_dirname(const char *p);
char *path_norm(const char *p);         // forward slashes to backslashes
// Lists files under dir (recursive) whose names end with one of the suffixes (case-insensitive), sorted.
void list_files(const char *dir, const char *const *suffixes, size_t nsuffixes, StrVec *out);

// SHA-256 as 64 lowercase hex digits (caller frees).
char *sha256_hex(const void *data, size_t size);

// Runs a command line (CreateProcess). stdout and stderr go to out_path when it is not NULL, else they are
// inherited; err_path, when not NULL (it needs an out_path), takes stderr instead. env_path, when not NULL, replaces PATH; env_include and env_lib likewise replace INCLUDE and LIB.
// Returns the exit code, or -1 when the process could not start.
int run_process(const char *cmdline, const char *cwd, const char *out_path, const char *err_path,
                const char *env_path, const char *env_include, const char *env_lib);
// Runs a command and captures its stdout (stderr discarded) into a malloc'd string.
char *run_capture(const char *cmdline, const char *cwd, int *exit_code);

// String -> int64 hash table (keys copied).
typedef struct {
    char **keys;
    int64_t *vals;
    size_t cap, len;
} StrMap;
void strmap_put(StrMap *m, const char *key, int64_t val);   // overwrites
bool strmap_get(const StrMap *m, const char *key, int64_t *val);
void strmap_free(StrMap *m);

// Sorting helper for u32 arrays.
void sort_u32(uint32_t *a, size_t n);
bool bsearch_u32(const uint32_t *a, size_t n, uint32_t key);
