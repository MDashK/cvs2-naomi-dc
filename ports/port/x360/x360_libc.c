/*
 * x360_libc.c  The C library's calls as the little-endian world needs them (tools/x360/le_names.txt renames them in
 * its objects): this file is native code (X360_NATIVE: tools/x360/cc_le.py compiles it as it is, and archive.py
 * leaves its own calls alone).
 *
 * picolibc writes a call's results in the 360's byte order; these give them back little-endian, as the world reads
 * them: stat's sizes and modes, strtol's end, sscanf's values, the time's. And the port's paths say / (and start in
 * game:\), which the 360 wants as \.
 */

#include <dirent.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#include "x360_plat.h"

#define put_le(dst, v) put_le_n((dst), (uint64_t)(v), sizeof *(dst))

static void put_le_n(void* dst, uint64_t v, size_t n) {
    unsigned char* b = dst;
    size_t i;
    for (i = 0; i < n; i++) {
        b[i] = (unsigned char)(v >> (8 * i));
    }
}

static uint64_t get_le_n(const void* src, size_t n) {
    const unsigned char* b = src;
    uint64_t v = 0;
    size_t i;
    for (i = 0; i < n; i++) {
        v |= (uint64_t)b[i] << (8 * i);
    }
    return v;
}

static void swap_bytes(void* p, size_t n) {
    unsigned char* b = p;
    size_t i;
    for (i = 0; i < n / 2; i++) {
        unsigned char t = b[i];
        b[i] = b[n - 1 - i];
        b[n - 1 - i] = t;
    }
}

/* ---- paths ---- */

static const char* x360_path(const char* path, char* buf, size_t size) {
    size_t i;
    if (path == NULL) {
        return NULL;
    }
    for (i = 0; path[i] != 0 && i + 1 < size; i++) {
        buf[i] = path[i] == '/' ? '\\' : path[i];
    }
    buf[i] = 0;
    return buf;
}

/* ---- binary files ("rb", "wb") on file descriptors: RXDK-360's stdio reads and writes in small blocks, each a
   request to the hard drive or USB stick (a load of a few MB took the game's frame for a second), so these are read and
   written with one read() or write() a call. Their FILE* is an entry of this table, which le_fread and the rest know;
   text files ("r", "w": cvs2.cfg, env.txt) stay stdio's ---- */

#define FAST_MAX 64
typedef struct {
    int used, fd, write;
    long pos, size;
} FAST;
static FAST fast[FAST_MAX];
static volatile int fast_busy;

static void fast_lock(void) {
    while (__atomic_exchange_n(&fast_busy, 1, __ATOMIC_ACQUIRE)) {
        plat_sleep_ms(0);
    }
}

static void fast_unlock(void) {
    __atomic_store_n(&fast_busy, 0, __ATOMIC_RELEASE);
}

static FAST* fast_of(FILE* f) {
    FAST* s = (FAST*)f;
    return s >= fast && s < fast + FAST_MAX ? s : NULL;
}

FILE* le_fopen(const char* path, const char* mode) {
    char p[1024];
    x360_path(path, p, sizeof p);
    if (strcmp(mode, "rb") == 0 || strcmp(mode, "wb") == 0) {
        int write_to = mode[0] == 'w', i;
        int fd = open(p, write_to ? O_WRONLY | O_CREAT | O_TRUNC : O_RDONLY, 0666);
        if (fd < 0) {
            return NULL;
        }
        fast_lock();
        for (i = 0; i < FAST_MAX && fast[i].used; i++) {
        }
        if (i < FAST_MAX) {
            fast[i].used = 1, fast[i].fd = fd, fast[i].write = write_to, fast[i].pos = 0;
            fast[i].size = write_to ? 0 : (long)lseek(fd, 0, SEEK_END);
            fast_unlock();
            return (FILE*)&fast[i];
        }
        fast_unlock();
        close(fd);      /* the table full: stdio's */
    }
    return fopen(p, mode);
}

size_t le_fread(void* buf, size_t size, size_t n, FILE* f) {
    FAST* s = fast_of(f);
    size_t want, got = 0;
    if (s == NULL) {
        return fread(buf, size, n, f);
    }
    want = size * n;
    if (want == 0 || lseek(s->fd, s->pos, SEEK_SET) < 0) {
        return 0;
    }
    while (got < want) {
        int r = read(s->fd, (char*)buf + got, want - got);
        if (r <= 0) {
            break;
        }
        got += (size_t)r;
    }
    s->pos += (long)got;
    return got / size;
}

size_t le_fwrite(const void* buf, size_t size, size_t n, FILE* f) {
    FAST* s = fast_of(f);
    size_t want, put = 0;
    if (s == NULL) {
        return fwrite(buf, size, n, f);
    }
    want = size * n;
    if (want == 0 || lseek(s->fd, s->pos, SEEK_SET) < 0) {
        return 0;
    }
    while (put < want) {
        int r = write(s->fd, (const char*)buf + put, want - put);
        if (r <= 0) {
            break;
        }
        put += (size_t)r;
    }
    s->pos += (long)put;
    s->size = s->pos > s->size ? s->pos : s->size;
    return put / size;
}

int le_fseek(FILE* f, long off, int whence) {
    FAST* s = fast_of(f);
    long at;
    if (s == NULL) {
        return fseek(f, off, whence);
    }
    at = whence == SEEK_SET ? off : whence == SEEK_CUR ? s->pos + off : s->size + off;
    if (at < 0) {
        return -1;
    }
    s->pos = at;
    return 0;
}

long le_ftell(FILE* f) {
    FAST* s = fast_of(f);
    return s == NULL ? ftell(f) : s->pos;
}

int le_fclose(FILE* f) {
    FAST* s = fast_of(f);
    int fd;
    if (s == NULL) {
        return fclose(f);
    }
    fd = s->fd;
    fast_lock();
    s->used = 0;
    fast_unlock();
    return close(fd);
}

int le_fflush(FILE* f) {
    return f != NULL && fast_of(f) != NULL ? 0 : fflush(f);
}

int le_ferror(FILE* f) {
    return fast_of(f) != NULL ? 0 : ferror(f);
}

int le_feof(FILE* f) {
    FAST* s = fast_of(f);
    return s != NULL ? s->pos >= s->size : feof(f);
}

FILE* le_freopen(const char* path, const char* mode, FILE* f) {
    char p[1024];
    return freopen(x360_path(path, p, sizeof p), mode, f);
}

int le_open(const char* path, int flags, ...) {
    char p[1024];
    int mode = 0;
    if (flags & O_CREAT) {
        va_list ap;
        va_start(ap, flags);
        mode = va_arg(ap, int);
        va_end(ap);
    }
    return open(x360_path(path, p, sizeof p), flags, mode);
}

static void stat_out(const struct stat* st, struct stat* out) {
    memset(out, 0, sizeof *out);
    put_le(&out->st_mode, st->st_mode);
    put_le(&out->st_size, st->st_size);
    put_le(&out->st_nlink, st->st_nlink);
    put_le(&out->st_mtime, st->st_mtime);
    put_le(&out->st_ino, st->st_ino);
    put_le(&out->st_dev, st->st_dev);
}

int le_stat(const char* path, struct stat* out) {
    char p[1024];
    struct stat st;
    int r = stat(x360_path(path, p, sizeof p), &st);
    if (r == 0) {
        stat_out(&st, out);
    }
    return r;
}

int le_fstat(int fd, struct stat* out) {
    struct stat st;
    int r = fstat(fd, &st);
    if (r == 0) {
        stat_out(&st, out);
    }
    return r;
}

DIR* le_opendir(const char* path) {
    char p[1024];
    return opendir(x360_path(path, p, sizeof p));
}

int le_mkdir(const char* path, mode_t mode) {
    char p[1024];
    return mkdir(x360_path(path, p, sizeof p), mode);
}

int le_remove(const char* path) {
    char p[1024];
    return remove(x360_path(path, p, sizeof p));
}

/* a rename, or where RXDK-360's fails (the memory card's save, written beside and then renamed, was left as .new),
   a copy and the first file's removal */
int le_rename(const char* from, const char* to) {
    char p[1024], q[1024];
    static char buf[64 * 1024];
    int in, out, n, ok = 1;
    x360_path(from, p, sizeof p);
    x360_path(to, q, sizeof q);
    if (rename(p, q) == 0) {
        return 0;
    }
    if ((in = open(p, O_RDONLY, 0)) < 0) {
        return -1;
    }
    unlink(q);
    if ((out = open(q, O_WRONLY | O_CREAT | O_TRUNC, 0666)) < 0) {
        close(in);
        return -1;
    }
    while ((n = read(in, buf, sizeof buf)) > 0) {
        if (write(out, buf, (size_t)n) != n) {
            ok = 0;
            break;
        }
    }
    close(in);
    if (close(out) != 0 || n < 0) {
        ok = 0;
    }
    if (!ok) {
        return -1;
    }
    unlink(p);
    return 0;
}

int le_unlink(const char* path) {
    char p[1024];
    return unlink(x360_path(path, p, sizeof p));
}

int le_access(const char* path, int how) {
    char p[1024];
    return access(x360_path(path, p, sizeof p), how);
}

/* ---- time ---- */

time_t le_time(time_t* t) {
    time_t now = time(NULL);
    if (t != NULL) {
        put_le(t, now);
    }
    return now;
}

int le_clock_gettime(clockid_t clock, struct timespec* ts) {
    uint64_t us;
    if (clock == CLOCK_REALTIME) {
        us = (uint64_t)time(NULL) * 1000000u;
    } else {
        us = plat_time_us();
    }
    put_le(&ts->tv_sec, us / 1000000u);
    put_le(&ts->tv_nsec, us % 1000000u * 1000u);
    return 0;
}

int le_gettimeofday(struct timeval* tv, void* tz) {
    uint64_t us = plat_time_us();
    (void)tz;
    if (tv != NULL) {
        put_le(&tv->tv_sec, (uint64_t)time(NULL));
        put_le(&tv->tv_usec, us % 1000000u);
    }
    return 0;
}

static struct tm* tm_out(const struct tm* in) {
    static struct tm out;
    if (in == NULL) {
        return NULL;
    }
    memset(&out, 0, sizeof out);
    put_le(&out.tm_sec, in->tm_sec);
    put_le(&out.tm_min, in->tm_min);
    put_le(&out.tm_hour, in->tm_hour);
    put_le(&out.tm_mday, in->tm_mday);
    put_le(&out.tm_mon, in->tm_mon);
    put_le(&out.tm_year, in->tm_year);
    put_le(&out.tm_wday, in->tm_wday);
    put_le(&out.tm_yday, in->tm_yday);
    put_le(&out.tm_isdst, in->tm_isdst);
    return &out;
}

struct tm* le_localtime(const time_t* t) {
    time_t v = (time_t)get_le_n(t, sizeof *t);
    return tm_out(localtime(&v));
}

struct tm* le_gmtime(const time_t* t) {
    time_t v = (time_t)get_le_n(t, sizeof *t);
    return tm_out(gmtime(&v));
}

/* ---- numbers from text: the end pointer stored little-endian ---- */

#define END_OUT(end, e) \
    if ((end) != NULL) put_le_n((end), (uint64_t)(uintptr_t)(e), sizeof(char*))

long le_strtol(const char* s, char** end, int base) {
    char* e;
    long v = strtol(s, &e, base);
    END_OUT(end, e);
    return v;
}

unsigned long le_strtoul(const char* s, char** end, int base) {
    char* e;
    unsigned long v = strtoul(s, &e, base);
    END_OUT(end, e);
    return v;
}

long long le_strtoll(const char* s, char** end, int base) {
    char* e;
    long long v = strtoll(s, &e, base);
    END_OUT(end, e);
    return v;
}

unsigned long long le_strtoull(const char* s, char** end, int base) {
    char* e;
    unsigned long long v = strtoull(s, &e, base);
    END_OUT(end, e);
    return v;
}

double le_strtod(const char* s, char** end) {
    char* e;
    double v = strtod(s, &e);
    END_OUT(end, e);
    return v;
}

float le_strtof(const char* s, char** end) {
    char* e;
    float v = strtof(s, &e);
    END_OUT(end, e);
    return v;
}

/* sscanf: picolibc's, then each value it stored turned little-endian, by the format's conversions */
int le_sscanf(const char* str, const char* fmt, ...) {
    va_list ap, walk;
    int r, assigned = 0;
    const char* f;
    va_start(ap, fmt);
    va_copy(walk, ap);
    r = vsscanf(str, fmt, ap);
    va_end(ap);
    for (f = fmt; *f != 0 && r > 0; f++) {
        int size = 4, swap = 1, skip = 0, n_conv;
        if (*f != '%') {
            continue;
        }
        f++;
        if (*f == '%') {
            continue;
        }
        if (*f == '*') {
            skip = 1;
            f++;
        }
        while (*f >= '0' && *f <= '9') {
            f++;
        }
        if (f[0] == 'h' && f[1] == 'h') {
            size = 1, f += 2;
        } else if (f[0] == 'h') {
            size = 2, f++;
        } else if (f[0] == 'l' && f[1] == 'l') {
            size = 8, f += 2;
        } else if (f[0] == 'l' || f[0] == 'L') {
            size = f[0] == 'L' ? 8 : 4;
            if (f[1] == 'f' || f[1] == 'e' || f[1] == 'g' || f[1] == 'a') {
                size = 8;
            }
            f++;
        } else if (f[0] == 'j') {
            size = 8, f++;
        } else if (f[0] == 'z' || f[0] == 't') {
            size = 4, f++;
        }
        if (*f == 0) {
            break;
        }
        n_conv = *f == 'n';
        if (*f == 's' || *f == 'c' || *f == '[') {
            swap = 0;
            if (*f == '[') {
                f++;
                if (*f == '^') {
                    f++;
                }
                if (*f == ']') {
                    f++;
                }
                while (*f != 0 && *f != ']') {
                    f++;
                }
            }
        }
        if (skip) {
            continue;
        }
        {
            void* p = va_arg(walk, void*);
            if (!n_conv && assigned >= r) {
                break;
            }
            if (swap && size > 1) {
                swap_bytes(p, (size_t)size);
            }
            if (!n_conv) {
                assigned++;
            }
        }
    }
    va_end(walk);
    return r;
}

/* ---- atomic read-modify-writes of a little-endian word (tools/x360/leswap.py turns atomicrmw into these) ---- */

#define LE_ATOMIC(name, expr)                                                                            \
    uint32_t le_atomic_##name##_i32(volatile uint32_t* p, uint32_t v) {                                   \
        uint32_t raw = __atomic_load_n(p, __ATOMIC_RELAXED), old, val;                                    \
        do {                                                                                              \
            old = __builtin_bswap32(raw);                                                                 \
            val = (expr);                                                                                 \
        } while (!__atomic_compare_exchange_n(p, &raw, __builtin_bswap32(val), 1, __ATOMIC_SEQ_CST,      \
                                              __ATOMIC_RELAXED));                                         \
        return old;                                                                                       \
    }
/* a compare-and-swap of a little-endian word: the old value back (leswap.py makes the cmpxchg's result of it) */
uint32_t le_atomic_cas_i32(volatile uint32_t* p, uint32_t expected, uint32_t value) {
    uint32_t raw = __builtin_bswap32(expected);
    __atomic_compare_exchange_n(p, &raw, __builtin_bswap32(value), 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
    return __builtin_bswap32(raw);
}

LE_ATOMIC(xchg, v)
LE_ATOMIC(add, old + v)
LE_ATOMIC(sub, old - v)
LE_ATOMIC(and, old & v)
LE_ATOMIC(or, old | v)
LE_ATOMIC(xor, old ^ v)

/* ---- what the 360's C library lacks ---- */

#include <math.h>

float log2f(float x) {
    return logf(x) * 1.44269504088896340736f;
}

/* ---- CHD images: never read on the 360 (the disc's files are read loose), so libchdr is not built in ---- */

int chd_open_file(const char* path, int mode, void* parent, void** chd) {
    (void)path, (void)mode, (void)parent;
    if (chd != NULL) {
        put_le_n(chd, 0, sizeof(void*));
    }
    return 3;       /* CHDERR_FILE_NOT_FOUND */
}

void chd_close(void* chd) {
    (void)chd;
}

const void* chd_get_header(void* chd) {
    (void)chd;
    return NULL;
}

int chd_get_metadata(void* chd, uint32_t tag, uint32_t index, void* out, uint32_t room, uint32_t* len,
                     uint32_t* rtag, uint8_t* flags) {
    (void)chd, (void)tag, (void)index, (void)out, (void)room, (void)len, (void)rtag, (void)flags;
    return 8;       /* CHDERR_METADATA_NOT_FOUND */
}

int chd_read(void* chd, uint32_t hunk, void* buf) {
    (void)chd, (void)hunk, (void)buf;
    return 9;
}

const char* chd_error_string(int err) {
    (void)err;
    return "CHD images are not read on the Xbox 360";
}

/* the heap's figures, for the disc reader's log lines: not kept by RXDK-360's C library (zeros read the same in either
   byte order) */
#include <malloc.h>

struct mallinfo mallinfo(void) {
    struct mallinfo m;
    memset(&m, 0, sizeof m);
    return m;
}
