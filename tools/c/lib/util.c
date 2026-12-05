// util.c -- see util.h.
#include "util.h"

#include <windows.h>
#include <bcrypt.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static const char *g_tool = "shh";

void set_tool_name(const char *name) { g_tool = name; }

void die(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    fprintf(stderr, "%s: ", g_tool);
    vfprintf(stderr, fmt, ap);
    fputc('\n', stderr);
    va_end(ap);
    exit(2);
}

void *xmalloc(size_t n)
{
    void *p = malloc(n ? n : 1);
    if (!p) die("out of memory (%zu bytes)", n);
    return p;
}

void *xcalloc(size_t count, size_t n)
{
    void *p = calloc(count ? count : 1, n ? n : 1);
    if (!p) die("out of memory");
    return p;
}

void *xrealloc(void *p, size_t n)
{
    void *q = realloc(p, n ? n : 1);
    if (!q) die("out of memory (%zu bytes)", n);
    return q;
}

char *xstrdup(const char *s) { return xstrndup(s, strlen(s)); }

char *xstrndup(const char *s, size_t n)
{
    char *p = xmalloc(n + 1);
    memcpy(p, s, n);
    p[n] = 0;
    return p;
}

char *xsprintf(const char *fmt, ...)
{
    va_list ap, ap2;
    va_start(ap, fmt);
    va_copy(ap2, ap);
    int n = vsnprintf(NULL, 0, fmt, ap);
    va_end(ap);
    char *p = xmalloc((size_t)n + 1);
    vsnprintf(p, (size_t)n + 1, fmt, ap2);
    va_end(ap2);
    return p;
}

bool starts_with(const char *s, const char *prefix) { return strncmp(s, prefix, strlen(prefix)) == 0; }

bool ends_with_ci(const char *s, const char *suffix)
{
    size_t a = strlen(s), b = strlen(suffix);
    return a >= b && _stricmp(s + a - b, suffix) == 0;
}

char *trim(char *s)
{
    while (*s && isspace((unsigned char)*s)) s++;
    size_t n = strlen(s);
    while (n && isspace((unsigned char)s[n - 1])) s[--n] = 0;
    return s;
}

bool parse_hex_u32(const char *s, uint32_t *out)
{
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) s += 2;
    if (!*s) return false;
    char *end;
    unsigned long long v = strtoull(s, &end, 16);
    if (*end || v > 0xffffffffull) return false;
    *out = (uint32_t)v;
    return true;
}

bool flags_mangled(const char *value)
{
    while (*value == ' ' || *value == '\t') value++;
    return isalpha((unsigned char)value[0]) && value[1] == ':' && (value[2] == '/' || value[2] == '\\');
}

void check_flags(const char *option, const char *value)
{
    if (!value || !flags_mangled(value)) return;
    die("%s got \"%s\": a path, not compiler flags.\n"
        "  Git Bash rewrites an argument that starts with \"/\" into a path under its own folder (/Oi becomes\n"
        "  C:/Program Files/Git/Oi). Set MSYS_NO_PATHCONV=1 for the command:\n"
        "      MSYS_NO_PATHCONV=1 %s ... %s%s\"/Oi\"\n"
        "  or run it from cmd or PowerShell.",
        option, value, g_tool, option, strcmp(option, "--variant") ? "=" : " ");
}

uint8_t *read_file(const char *path, size_t *size)
{
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    _fseeki64(f, 0, SEEK_END);
    long long n = _ftelli64(f);
    _fseeki64(f, 0, SEEK_SET);
    uint8_t *buf = xmalloc((size_t)n + 1);
    size_t got = fread(buf, 1, (size_t)n, f);
    fclose(f);
    if (got != (size_t)n) { free(buf); return NULL; }
    buf[n] = 0;
    if (size) *size = (size_t)n;
    return buf;
}

bool write_file(const char *path, const void *data, size_t size)
{
    FILE *f = fopen(path, "wb");
    if (!f) return false;
    bool ok = fwrite(data, 1, size, f) == size;
    ok = (fclose(f) == 0) && ok;
    return ok;
}

bool file_exists(const char *path)
{
    DWORD a = GetFileAttributesA(path);
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

bool dir_exists(const char *path)
{
    DWORD a = GetFileAttributesA(path);
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
}

void make_dirs(const char *path)
{
    char *p = path_norm(path);
    for (char *c = p; *c; c++) {
        if (*c == '\\' && c > p && c[-1] != ':') {
            *c = 0;
            CreateDirectoryA(p, NULL);
            *c = '\\';
        }
    }
    CreateDirectoryA(p, NULL);
    free(p);
}

void remove_tree(const char *path)
{
    if (!path || strlen(path) < 4) die("remove_tree: refusing to remove '%s'", path ? path : "");
    char *pat = path_join(path, "*");
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(pat, &fd);
    free(pat);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (!strcmp(fd.cFileName, ".") || !strcmp(fd.cFileName, "..")) continue;
            char *child = path_join(path, fd.cFileName);
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) remove_tree(child);
            else { SetFileAttributesA(child, FILE_ATTRIBUTE_NORMAL); DeleteFileA(child); }
            free(child);
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    RemoveDirectoryA(path);
}

// ---- per-run folders -----------------------------------------------------------------------------------------------

static StrVec g_run_dirs;
static CRITICAL_SECTION g_run_lock;
static INIT_ONCE g_run_once = INIT_ONCE_STATIC_INIT;

static void run_dirs_remove(void)
{
    for (size_t i = 0; i < g_run_dirs.len; i++) remove_tree(g_run_dirs.data[i]);
}

static BOOL CALLBACK run_dirs_init(PINIT_ONCE once, PVOID param, PVOID *ctx)
{
    (void)once;
    (void)param;
    (void)ctx;
    InitializeCriticalSection(&g_run_lock);
    atexit(run_dirs_remove);
    return TRUE;
}

// True unless the process is known to have ended (no such PID, or its handle is signalled).
static bool process_runs(DWORD pid)
{
    HANDLE h = OpenProcess(SYNCHRONIZE, FALSE, pid);
    if (!h) return GetLastError() != ERROR_INVALID_PARAMETER;
    bool runs = WaitForSingleObject(h, 0) == WAIT_TIMEOUT;
    CloseHandle(h);
    return runs;
}

char *run_dir(const char *parent)
{
    InitOnceExecuteOnce(&g_run_once, run_dirs_init, NULL, NULL);
    DWORD me = GetCurrentProcessId();
    // The folders that killed runs left behind.
    char *pat = path_join(parent, "run-*");
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(pat, &fd);
    free(pat);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || (fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT))
                continue;
            char *end;
            unsigned long pid = strtoul(fd.cFileName + 4, &end, 10);
            if (end == fd.cFileName + 4 || *end || (pid != me && process_runs(pid))) continue;
            char *old = path_join(parent, fd.cFileName);
            remove_tree(old);
            free(old);
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    char name[32];
    snprintf(name, sizeof(name), "run-%lu", (unsigned long)me);
    char *dir = path_join(parent, name);
    make_dirs(dir);
    if (!dir_exists(dir)) die("cannot create %s", dir);
    EnterCriticalSection(&g_run_lock);
    VEC_PUSH(g_run_dirs, xstrdup(dir));
    LeaveCriticalSection(&g_run_lock);
    return dir;
}

bool publish_file(const char *src, const char *dst)
{
    // A reader holds dst open for a moment only: try for about a second.
    for (int attempt = 0; attempt < 40; attempt++) {
        if (MoveFileExA(src, dst, MOVEFILE_REPLACE_EXISTING)) return true;
        DWORD e = GetLastError();
        if (e != ERROR_ACCESS_DENIED && e != ERROR_SHARING_VIOLATION && e != ERROR_USER_MAPPED_FILE) return false;
        Sleep(25);
    }
    return false;
}

char *path_join(const char *a, const char *b)
{
    size_t n = strlen(a);
    if (n && (a[n - 1] == '\\' || a[n - 1] == '/')) return xsprintf("%s%s", a, b);
    return xsprintf("%s\\%s", a, b);
}

const char *path_basename(const char *p)
{
    const char *b = p;
    for (const char *c = p; *c; c++)
        if (*c == '\\' || *c == '/') b = c + 1;
    return b;
}

char *path_dirname(const char *p)
{
    const char *b = path_basename(p);
    if (b == p) return xstrdup(".");
    return xstrndup(p, (size_t)(b - p - 1));
}

char *path_norm(const char *p)
{
    char *q = xstrdup(p);
    for (char *c = q; *c; c++)
        if (*c == '/') *c = '\\';
    return q;
}

static int cmp_str(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }

static void list_rec(const char *dir, const char *const *suf, size_t ns, StrVec *out)
{
    char *pat = path_join(dir, "*");
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(pat, &fd);
    free(pat);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (fd.cFileName[0] == '.') continue;
        char *child = path_join(dir, fd.cFileName);
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            list_rec(child, suf, ns, out);
            free(child);
            continue;
        }
        bool keep = false;
        for (size_t i = 0; i < ns && !keep; i++) keep = ends_with_ci(fd.cFileName, suf[i]);
        if (keep) VEC_PUSH(*out, child);
        else free(child);
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}

void list_files(const char *dir, const char *const *suffixes, size_t nsuffixes, StrVec *out)
{
    size_t first = out->len;
    list_rec(dir, suffixes, nsuffixes, out);
    qsort(out->data + first, out->len - first, sizeof(char *), cmp_str);
}

char *sha256_hex(const void *data, size_t size)
{
    BCRYPT_ALG_HANDLE alg;
    BCRYPT_HASH_HANDLE h;
    uint8_t digest[32];
    if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, NULL, 0) != 0) die("sha256: no provider");
    if (BCryptCreateHash(alg, &h, NULL, 0, NULL, 0, 0) != 0) die("sha256: create");
    const uint8_t *p = data;
    while (size) {
        ULONG chunk = size > 0x40000000 ? 0x40000000 : (ULONG)size;
        BCryptHashData(h, (PUCHAR)p, chunk, 0);
        p += chunk;
        size -= chunk;
    }
    BCryptFinishHash(h, digest, 32, 0);
    BCryptDestroyHash(h);
    BCryptCloseAlgorithmProvider(alg, 0);
    char *hex = xmalloc(65);
    for (int i = 0; i < 32; i++) sprintf(hex + 2 * i, "%02x", digest[i]);
    return hex;
}

// Builds an environment block: the current environment with PATH/INCLUDE/LIB replaced where given.
static char *make_env(const char *path, const char *include, const char *lib)
{
    char *cur = GetEnvironmentStringsA();
    size_t cap = 4096, len = 0;
    char *out = xmalloc(cap);
#define APPEND(s) do { size_t n_ = strlen(s) + 1; while (len + n_ + 1 > cap) { cap *= 2; out = xrealloc(out, cap); } \
    memcpy(out + len, s, n_); len += n_; } while (0)
    for (char *e = cur; *e; e += strlen(e) + 1) {
        if ((path && _strnicmp(e, "PATH=", 5) == 0) || (include && _strnicmp(e, "INCLUDE=", 8) == 0) ||
            (lib && _strnicmp(e, "LIB=", 4) == 0))
            continue;
        APPEND(e);
    }
    if (path) { char *s = xsprintf("PATH=%s", path); APPEND(s); free(s); }
    if (include) { char *s = xsprintf("INCLUDE=%s", include); APPEND(s); free(s); }
    if (lib) { char *s = xsprintf("LIB=%s", lib); APPEND(s); free(s); }
#undef APPEND
    out[len] = 0;
    FreeEnvironmentStringsA(cur);
    return out;
}

int run_process(const char *cmdline, const char *cwd, const char *out_path, const char *err_path,
                const char *env_path, const char *env_include, const char *env_lib)
{
    STARTUPINFOEXA si = {{sizeof(STARTUPINFOA)}};
    PROCESS_INFORMATION pi;
    HANDLE hout = NULL, herr = NULL, inherit[3];
    LPPROC_THREAD_ATTRIBUTE_LIST attrs = NULL;
    SECURITY_ATTRIBUTES sa = {sizeof(sa), NULL, TRUE};
    if (out_path) {
        hout = CreateFileA(out_path, GENERIC_WRITE, FILE_SHARE_READ, &sa, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hout == INVALID_HANDLE_VALUE) die("cannot create %s", out_path);
        if (err_path) {
            herr = CreateFileA(err_path, GENERIC_WRITE, FILE_SHARE_READ, &sa, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
            if (herr == INVALID_HANDLE_VALUE) die("cannot create %s", err_path);
        }
        HANDLE hin = CreateFileA("NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, OPEN_EXISTING, 0, NULL);
        si.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
        si.StartupInfo.hStdOutput = hout;
        si.StartupInfo.hStdError = herr ? herr : hout;
        si.StartupInfo.hStdInput = hin;
        // Only these: a child started by another thread at the same time must not hold this log open.
        inherit[0] = hout;
        inherit[1] = hin;
        inherit[2] = herr;
        SIZE_T size = 0;
        InitializeProcThreadAttributeList(NULL, 1, 0, &size);
        attrs = xmalloc(size);
        if (!InitializeProcThreadAttributeList(attrs, 1, 0, &size) ||
            !UpdateProcThreadAttribute(attrs, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, inherit,
                                       (herr ? 3 : 2) * sizeof(HANDLE), NULL, NULL))
            die("cannot limit the handles of a child process");
        si.lpAttributeList = attrs;
        si.StartupInfo.cb = sizeof(si);
    }
    char *env = (env_path || env_include || env_lib) ? make_env(env_path, env_include, env_lib) : NULL;
    char *cl = xstrdup(cmdline);
    BOOL ok = CreateProcessA(NULL, cl, NULL, NULL, TRUE, CREATE_NO_WINDOW | (attrs ? EXTENDED_STARTUPINFO_PRESENT : 0), env, cwd,
                             &si.StartupInfo, &pi);
    free(cl);
    free(env);
    if (attrs) {
        DeleteProcThreadAttributeList(attrs);
        free(attrs);
        CloseHandle(inherit[1]);
    }
    if (!ok) {
        if (hout) CloseHandle(hout);
        if (herr) CloseHandle(herr);
        return -1;
    }
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 1;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    if (hout) CloseHandle(hout);
    if (herr) CloseHandle(herr);
    return (int)code;
}

char *run_capture(const char *cmdline, const char *cwd, int *exit_code)
{
    char tmpdir[MAX_PATH], tmp[MAX_PATH];
    GetTempPathA(MAX_PATH, tmpdir);
    GetTempFileNameA(tmpdir, "shh", 0, tmp);
    int code = run_process(cmdline, cwd, tmp, NULL, NULL, NULL, NULL);
    if (exit_code) *exit_code = code;
    size_t n;
    char *s = (char *)read_file(tmp, &n);
    DeleteFileA(tmp);
    return s ? s : xstrdup("");
}

static uint64_t hash_str(const char *s)
{
    uint64_t h = 1469598103934665603ull;
    for (; *s; s++) h = (h ^ (uint8_t)*s) * 1099511628211ull;
    return h;
}

static void strmap_grow(StrMap *m)
{
    size_t oc = m->cap;
    char **ok = m->keys;
    int64_t *ov = m->vals;
    m->cap = oc ? oc * 2 : 1024;
    m->keys = xcalloc(m->cap, sizeof(char *));
    m->vals = xcalloc(m->cap, sizeof(int64_t));
    m->len = 0;
    for (size_t i = 0; i < oc; i++)
        if (ok[i]) {
            size_t j = hash_str(ok[i]) & (m->cap - 1);
            while (m->keys[j]) j = (j + 1) & (m->cap - 1);
            m->keys[j] = ok[i];
            m->vals[j] = ov[i];
            m->len++;
        }
    free(ok);
    free(ov);
}

void strmap_put(StrMap *m, const char *key, int64_t val)
{
    if ((m->len + 1) * 2 > m->cap) strmap_grow(m);
    size_t j = hash_str(key) & (m->cap - 1);
    while (m->keys[j]) {
        if (!strcmp(m->keys[j], key)) { m->vals[j] = val; return; }
        j = (j + 1) & (m->cap - 1);
    }
    m->keys[j] = xstrdup(key);
    m->vals[j] = val;
    m->len++;
}

bool strmap_get(const StrMap *m, const char *key, int64_t *val)
{
    if (!m->cap) return false;
    size_t j = hash_str(key) & (m->cap - 1);
    while (m->keys[j]) {
        if (!strcmp(m->keys[j], key)) { if (val) *val = m->vals[j]; return true; }
        j = (j + 1) & (m->cap - 1);
    }
    return false;
}

void strmap_free(StrMap *m)
{
    for (size_t i = 0; i < m->cap; i++) free(m->keys[i]);
    free(m->keys);
    free(m->vals);
    memset(m, 0, sizeof(*m));
}

static int cmp_u32(const void *a, const void *b)
{
    uint32_t x = *(const uint32_t *)a, y = *(const uint32_t *)b;
    return x < y ? -1 : x > y;
}

void sort_u32(uint32_t *a, size_t n) { qsort(a, n, sizeof(uint32_t), cmp_u32); }

bool bsearch_u32(const uint32_t *a, size_t n, uint32_t key)
{
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (a[mid] < key) lo = mid + 1;
        else if (a[mid] > key) hi = mid;
        else return true;
    }
    return false;
}
