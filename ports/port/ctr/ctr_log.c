/* ctr_log.c  The log on the 3DS: host_log's lines kept in memory and written to the SD card by a thread below the
   game's priority, so that a window's lines don't hold up its frame (CVS2_LOG_THREAD=0: each written as it comes).
   Until the game's first frames are shown it is above it, so that a start that stops in a loop still has its lines
   written. The file has the writer alone: what is printed to stderr itself (hunt's lines, say) is queued with the
   lines, as two writers at once each take the file's end and one's bytes are lost. A line that finds the ring full is
   lost and counted, not waited for */

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <3ds.h>

#include "ctr_front.h"

#define RING (64 << 10)
#define GATHER 20000000     /* ns the writer waits after it is woken, for the rest of a window's lines */

static char ring[RING];
static volatile uint32_t head, tail;    /* bytes put and written, running */
static char line[4096];
static LightLock lock, io;              /* the ring's end and the file */
static LightEvent wake;
static Thread writer;
static s32 writer_prio;                 /* below the game's, once settled */
static FILE* out;
static _ssize_t (*direct)(struct _reent*, void*, const char*, size_t);    /* out's own write */
static _ssize_t to_ring(struct _reent* r, void* cookie, const char* p, size_t n);
static volatile int quit;

static void write_out(void) {
    uint32_t h, t;
    LightLock_Lock(&io);
    h = head, t = tail;
    while (t != h) {
        uint32_t at = t % RING, n = h - t < RING - at ? h - t : RING - at;
        _ssize_t w = direct(_REENT, out->_cookie, ring + at, n);
        t += w > 0 ? (uint32_t)w : n;   /* a failed write's bytes passed over */
    }
    __sync_synchronize();
    tail = t;
    LightLock_Unlock(&io);
}

static void writer_main(void* arg) {
    (void)arg;
    while (!quit) {
        LightEvent_Wait(&wake);
        if (!quit) {
            svcSleepThread(GATHER);
        }
        write_out();
    }
}

/* the writer started on core 0 above the caller's priority, writing to f */
void ctr_log_start(FILE* f) {
    const char* e = getenv("CVS2_LOG_THREAD");
    s32 prio = 0x30;
    if (e != NULL && strcmp(e, "0") == 0) {
        fprintf(f, "log: each line written as it comes (CVS2_LOG_THREAD=0)\n");
        fflush(f);
        return;
    }
    out = f;
    LightLock_Init(&lock);
    LightLock_Init(&io);
    LightEvent_Init(&wake, RESET_ONESHOT);
    svcGetThreadPriority(&prio, CUR_THREAD_HANDLE);
    writer_prio = prio + 2 <= 0x3F ? prio + 2 : 0x3F;
    writer = threadCreate(writer_main, NULL, 16 << 10, prio - 1 >= 0x18 ? prio - 1 : 0x18, 0, false);
    fprintf(f, writer != NULL ? "log: written by a thread of its own\n" : "log: no thread for it, each line written as it comes\n");
    fflush(f);
    if (writer != NULL) {
        direct = f->_write;
        f->_write = to_ring;
    }
}

/* the writer below the game's priority, the start over */
void ctr_log_settle(void) {
    if (writer != NULL) {
        svcSetThreadPriority(threadGetHandle(writer), writer_prio);
    }
}

/* n bytes (at most the ring's) queued, the lock held */
static uint32_t lost, lost_lines;       /* bytes and lines not queued, the ring full */

static void put_bytes(const char* p, uint32_t n) {
    uint32_t at, part;
    at = head % RING;
    part = n < RING - at ? n : RING - at;
    memcpy(ring + at, p, part);
    memcpy(ring, p + part, n - part);
    __sync_synchronize();
    head += n;
}

/* full, the line is lost and counted, and said once there is room again: no thread, the game's least, waits on
   the SD card for room (a write there can take hundreds of ms); while the log stops, the writer's work is done here */
static void put(const char* p, uint32_t n) {
    while (quit && head + n - tail > RING) {
        write_out();
    }
    if (lost != 0) {
        char note[96];
        uint32_t k = (uint32_t)snprintf(note, sizeof note, "log: %lu lines (%lu bytes) lost here, the log's ring full\n",
                                        (unsigned long)lost_lines, (unsigned long)lost);
        if (head + k + n - tail <= RING) {
            put_bytes(note, k);
            lost = lost_lines = 0;
        }
    }
    if (head + n - tail > RING) {
        lost += n;
        lost_lines++;
        return;
    }
    put_bytes(p, n);
}

/* stderr's own writes, queued */
static _ssize_t to_ring(struct _reent* r, void* cookie, const char* p, size_t n) {
    size_t left = n;
    LightLock_Lock(&lock);
    if (writer == NULL) {               /* the writer stopped since: written as it comes */
        LightLock_Unlock(&lock);
        return direct(r, cookie, p, n);
    }
    while (left > 0) {
        uint32_t k = left < RING / 2 ? (uint32_t)left : RING / 2;
        put(p, k);
        p += k, left -= k;
    }
    LightLock_Unlock(&lock);
    LightEvent_Signal(&wake);
    return (_ssize_t)n;
}

/* host_log's line queued; 0 when there is no writer, and ap untouched */
int ctr_log_line(const char* fmt, va_list ap) {
    uint32_t n;
    int len;
    if (writer == NULL) {
        return 0;
    }
    LightLock_Lock(&lock);
    len = vsnprintf(line, sizeof line - 1, fmt, ap);
    n = len < 0 ? 0 : len < (int)sizeof line - 1 ? (uint32_t)len : sizeof line - 2;
    line[n++] = '\n';
    put(line, n);
    LightLock_Unlock(&lock);
    LightEvent_Signal(&wake);
    return 1;
}

/* every line written and the writer stopped; later lines are written as they come */
void ctr_log_flush(void) {
    if (writer != NULL) {
        quit = 1;
        LightEvent_Signal(&wake);
        threadJoin(writer, U64_MAX);
        LightLock_Lock(&lock);
        threadFree(writer);
        writer = NULL;
        out->_write = direct;
        write_out();
        LightLock_Unlock(&lock);
    }
}
