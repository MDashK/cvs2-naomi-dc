/*
 * vita_io.c  The disc's files read with sceIo, one request a read (port/CMakeLists.txt wraps the stdio calls here)
 *
 * newlib's stdio reads through a small buffer, each refill a request to the memory card: a screen that loads a few MB
 * (the groove select) held the game's frame for a long while, as RXDK-360's stdio did on the Xbox 360. A file of the
 * disc's folder opened "rb" is opened with sceIo instead, its FILE* an entry of this table, and each fread one
 * sceIoPread; any other file (the saves, cvs2.cfg, a PNG) goes to newlib as before.
 */

#include <errno.h>
#include <stdio.h>
#include <string.h>

#include <psp2/io/fcntl.h>

FILE* __real_fopen(const char* path, const char* mode);
size_t __real_fread(void* buf, size_t size, size_t n, FILE* f);
size_t __real_fwrite(const void* buf, size_t size, size_t n, FILE* f);
int __real_fseek(FILE* f, long off, int whence);
long __real_ftell(FILE* f);
int __real_fclose(FILE* f);
int __real_ferror(FILE* f);
int __real_feof(FILE* f);

#define FAST_MAX 64
typedef struct {
    int used;
    SceUID fd;
    long pos, size;
} FAST;
static FAST fast[FAST_MAX];
static volatile int fast_busy;

static void fast_lock(void) {
    while (__atomic_exchange_n(&fast_busy, 1, __ATOMIC_ACQUIRE)) {
    }
}

static void fast_unlock(void) {
    __atomic_store_n(&fast_busy, 0, __ATOMIC_RELEASE);
}

static FAST* fast_of(FILE* f) {
    FAST* s = (FAST*)f;
    return s >= fast && s < fast + FAST_MAX ? s : NULL;
}

FILE* __wrap_fopen(const char* path, const char* mode) {
    if (path != NULL && mode != NULL && strcmp(mode, "rb") == 0 && strstr(path, "/disc/") != NULL) {
        SceUID fd = sceIoOpen(path, SCE_O_RDONLY, 0);
        int i;
        if (fd < 0) {
            errno = ENOENT;
            return NULL;
        }
        fast_lock();
        for (i = 0; i < FAST_MAX && fast[i].used; i++) {
        }
        if (i < FAST_MAX) {
            fast[i].used = 1, fast[i].fd = fd, fast[i].pos = 0;
            fast[i].size = (long)sceIoLseek(fd, 0, SCE_SEEK_END);
            fast_unlock();
            return (FILE*)&fast[i];
        }
        fast_unlock();
        sceIoClose(fd);     /* the table full: newlib's */
    }
    return __real_fopen(path, mode);
}

size_t __wrap_fread(void* buf, size_t size, size_t n, FILE* f) {
    FAST* s = fast_of(f);
    size_t want, got = 0;
    if (s == NULL) {
        return __real_fread(buf, size, n, f);
    }
    want = size * n;
    while (got < want) {
        int r = sceIoPread(s->fd, (char*)buf + got, want - got, s->pos + (long)got);
        if (r <= 0) {
            break;
        }
        got += (size_t)r;
    }
    s->pos += (long)got;
    return size != 0 ? got / size : 0;
}

size_t __wrap_fwrite(const void* buf, size_t size, size_t n, FILE* f) {
    return fast_of(f) != NULL ? 0 : __real_fwrite(buf, size, n, f);     /* the disc's files are read only */
}

int __wrap_fseek(FILE* f, long off, int whence) {
    FAST* s = fast_of(f);
    long at;
    if (s == NULL) {
        return __real_fseek(f, off, whence);
    }
    at = whence == SEEK_SET ? off : whence == SEEK_CUR ? s->pos + off : s->size + off;
    if (at < 0) {
        return -1;
    }
    s->pos = at;
    return 0;
}

long __wrap_ftell(FILE* f) {
    FAST* s = fast_of(f);
    return s != NULL ? s->pos : __real_ftell(f);
}

int __wrap_fclose(FILE* f) {
    FAST* s = fast_of(f);
    SceUID fd;
    if (s == NULL) {
        return __real_fclose(f);
    }
    fd = s->fd;
    fast_lock();
    s->used = 0;
    fast_unlock();
    return sceIoClose(fd) < 0 ? EOF : 0;
}

int __wrap_ferror(FILE* f) {
    return fast_of(f) != NULL ? 0 : __real_ferror(f);
}

int __wrap_feof(FILE* f) {
    FAST* s = fast_of(f);
    return s != NULL ? s->pos >= s->size : __real_feof(f);
}

int __real_setvbuf(FILE* f, char* buf, int mode, size_t size);

int __wrap_setvbuf(FILE* f, char* buf, int mode, size_t size) {
    return fast_of(f) != NULL ? 0 : __real_setvbuf(f, buf, mode, size);    /* a sceIo file has no buffer */
}
