/*
 * x360_sys.c  What the Xbox 360 needs around the front end: the log, env.txt's switches, and a way out
 *
 * The game's main RAM (16 MB at 0x50000000, CVS2_RAM_BASE) is reserved by the native layer before anything here runs
 * (x360_plat.cpp's main): every address the programs keep in it is fixed at the link, as on the PC.
 */

#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "naomi_host.h"
#include "x360_front.h"
#include "x360_plat.h"
#include "pthread.h"

/* NAME=value lines from env.txt: the switches the other ports take from the environment (CVS2_STATS=600, say) */
static void read_env(void) {
    char line[512];
    FILE* f = fopen(X360_DATA_DIR "env.txt", "r");
    while (f != NULL && fgets(line, sizeof line, f) != NULL) {
        char* eq = strchr(line, '=');
        char* end = line + strlen(line);
        while (end > line && (end[-1] == '\n' || end[-1] == '\r' || end[-1] == ' ')) {
            *--end = 0;
        }
        if (line[0] == '#' || eq == NULL || eq == line) {
            continue;
        }
        *eq = 0;
        setenv(line, eq + 1, 1);
        host_log("env.txt: %s=%s", line, eq + 1);
    }
    if (f != NULL) {
        fclose(f);
    }
}

/* the switches set by default unless env.txt says otherwise, as on the Vita: the sound CPU's driver as C and the
   mixer's 32x16 multiplies (the same samples), and the Dreamcast's files read ahead on the disc's reader (dc_gd.c,
   port/mister/mister_reader.c), so a load does not hold the game's frames. Not yet a models file's textures
   (CVS2_GD_AHEAD, env.txt can turn it on): Xenia's translator fails on it, which a console may not */
static void set_defaults(void) {
    static const char* const on[][2] = { { "CVS2_SNDNATIVE", "3" }, { "CVS2_MIXSIMD", "2" },   { "CVS2_GD_NEXT", "1" },
                                         { "CVS2_GD_KEEP", "1" },     { "CVS2_GD_PROGS", "1" }, { "CVS2_GD_TEAM", "1" } };
    size_t i;
    for (i = 0; i < sizeof on / sizeof *on; i++) {
        if (getenv(on[i][0]) == NULL) {
            setenv(on[i][0], on[i][1], 0);
        }
    }
}

/* cvs2.log, written a line at a time with write() from whichever thread logs, so a crash loses nothing said before
   it (RXDK's stdio writes in small blocks: one write a line is cheaper) */
static int log_fd = -1;
static void* log_lock;

int x360_log_line(const char* fmt, va_list ap) {
    char line[1024];
    int n;
    if (log_fd < 0) {
        return 0;
    }
    n = vsnprintf(line, sizeof line - 1, fmt, ap);
    if (n < 0) {
        return 1;
    }
    n = n < (int)sizeof line - 2 ? n : (int)sizeof line - 2;
    line[n++] = '\n';
    if (log_lock != NULL) {
        plat_lock(log_lock);
    }
    write(log_fd, line, (size_t)n);
    if (log_lock != NULL) {
        plat_unlock(log_lock);
    }
    return 1;
}

/* ---- port/x360/pthread.h's ---- */

static void* once;

void* x360_once_lock(void) {
    if (once == NULL) {
        once = plat_lock_new();     /* first made by x360_start, before any thread */
    }
    return once;
}

struct thread_start {
    void* (*fn)(void*);
    void* arg;
    volatile uint32_t id;
    void* ready;
};

static int thread_entry(void* p) {
    struct thread_start* s = p;
    void* (*fn)(void*) = s->fn;
    void* arg = s->arg;
    s->id = plat_thread_id();
    plat_sema_post(s->ready);
    fn(arg);
    return 0;
}

int x360_pthread_create(pthread_t* t, const pthread_attr_t* a, void* (*fn)(void*), void* arg) {
    struct thread_start s;
    s.fn = fn, s.arg = arg, s.id = 0;
    s.ready = plat_sema_new(0);
    if (s.ready == NULL || plat_thread_start(thread_entry, &s, a != NULL && a->stack ? a->stack : 256 * 1024, 3, 1) ==
                               NULL) {
        return 11;  /* EAGAIN */
    }
    plat_sema_wait(s.ready, ~0u);
    *t = s.id;
    return 0;
}

void x360_start(void) {
    x360_once_lock();
    log_lock = plat_lock_new();
    log_fd = open(X360_DATA_DIR "cvs2.log", O_WRONLY | O_CREAT | O_TRUNC, 0666);
    host_log("Capcom vs. SNK 2 for the Xbox 360 (port by MDashK / AI assisted by Claude)");
    host_log("main RAM at %p, %u MB; %u KB of memory free", (void*)CVS2_RAM_BASE, (unsigned)(CVS2_RAM_SIZE >> 20),
             (unsigned)plat_free_kb());
    read_env();
    set_defaults();
}

int x360_quit_held(void) {
    static int held;
    uint32_t b = plat_pad_buttons(0);
    if ((b & (PLAT_PAD_BACK | PLAT_PAD_START)) == (PLAT_PAD_BACK | PLAT_PAD_START)) {
        if (++held >= 120) {
            host_log("quit: BACK + START held");
            return 1;
        }
    } else {
        held = 0;
    }
    return 0;
}
