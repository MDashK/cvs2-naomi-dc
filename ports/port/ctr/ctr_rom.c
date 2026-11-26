/*
 * ctr_rom.c  The game's image on the 3DS: SNKGD_SL.BIN on the SD card (decrypted from the GD-ROM's CHD the first
 * time), its blocks read ahead on the system core after each miss. A read costs about 10 ms before its first byte,
 * so blocks side by side are read together, up to a piece.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <3ds.h>

#include "naomi_host.h"
#include "ctr_front.h"
#include "ctr_render.h"
#include "prof.h"

#define CACHE_LEAST (2u << 20)
#define BLOCK_SIZE 0x10000u
#define BUFS (CTR_ROM_BUFFERS / BLOCK_SIZE)
#define AHEAD 8                 /* blocks read past a request's end */
#define PIECE_MOST (BUFS / 2)
#define HELD_STALE 600          /* frames: with CVS2_ROM_DIRECT, a held block let go into the cache when its stream
                                   has stopped reading for so long */

enum { B_FREE, B_QUEUED, B_READING, B_DONE };

typedef struct {
    uint32_t block;
    uint32_t age;               /* the order queued */
    volatile uint32_t state;
    int held;                   /* with CVS2_ROM_ROLL: past its request, kept here until read, so its read rolls on */
    uint32_t piece_no;          /* the blocks queued together; with CVS2_ROM_DIRECT read together only */
    unsigned touched;           /* the frame its stream last read a block before it */
    uint8_t* data;
} BUF;

static BUF bufs[BUFS];
static uint32_t piece_clock;
static uint8_t* buf_mem;
static LightLock lock;
static LightEvent wake;
static Thread thread;
static volatile int quit;
static Handle fh_thread, fh_main;
static uint64_t file_size;
static uint32_t file_blocks, queue_clock;
static uint32_t piece = PIECE_MOST;     /* the most blocks a read takes (CVS2_ROM_PIECE, in KB) */
static int is_open;
static int roll;                /* CVS2_ROM_ROLL=1: a stream's read-ahead goes on as it reads, not only after a miss */
static uint32_t n_sync, n_sync_reads, n_served, n_waited, n_ahead;  /* for the log, each 600 frames */
static int trace;               /* CVS2_ROM_TRACE=1: each read logged, with its time */
static uint32_t ahead = AHEAD;  /* CVS2_ROM_AHEAD; with CVS2_ROM_ROLL also the most of a stream's blocks kept in the
                                   buffers until it reads them */
static int direct;              /* CVS2_ROM_DIRECT=1: ctr_rom_dma */
static uint32_t n_direct, n_direct_kb;
static int in_dma;              /* ctr_rom_dma reading through the cache: its stream read ahead there, not here */
static uint32_t sync_last;      /* and the last block a miss reads with it, past its request at a stream's start */
static unsigned log_frame;

/* a stream of the game's DMA: the last block read or queued ahead, the image's last block, the next piece's size */
static uint32_t s_end, s_file_last, s_step;

static float ms_since(u64 t0) {
    return (float)(svcGetSystemTick() - t0) * 1000.0f / SYSCLOCK_ARM11;
}

/* n blocks from b; the image's last block is short, its rest read as an empty ROM reads */
static int raw_read(Handle h, uint32_t b, uint32_t n, void* dst) {
    uint64_t at = (u64)b * BLOCK_SIZE, want = (u64)n * BLOCK_SIZE;
    u32 got = 0;
    if (at >= file_size) {
        return 0;
    }
    if (want > file_size - at) {
        want = file_size - at;
        memset((uint8_t*)dst + want, 0xFF, (size_t)n * BLOCK_SIZE - (size_t)want);
    }
    return R_SUCCEEDED(FSFILE_Read(h, &got, at, dst, (u32)want)) && got == want;
}

static int open_raw(const char* path, Handle* h) {
    return strncmp(path, "sdmc:", 5) == 0 &&
           R_SUCCEEDED(FSUSER_OpenFileDirectly(h, ARCHIVE_SDMC, fsMakePath(PATH_EMPTY, ""),
                                               fsMakePath(PATH_ASCII, path + 5), FS_OPEN_READ, 0));
}

static void reader_main(void* arg) {
    (void)arg;
    while (!quit) {
        BUF* next = NULL;
        uint32_t n = 1, k;
        int i;
        LightLock_Lock(&lock);
        for (i = 0; i < BUFS; i++) {
            if (bufs[i].state == B_QUEUED && (next == NULL || bufs[i].age < next->age)) {
                next = &bufs[i];
            }
        }
        if (next != NULL) {
            /* with the queued blocks after it in the buffers after it; with CVS2_ROM_DIRECT those queued with it, so
               that a miss waits for no more than one piece */
            i = (int)(next - bufs);
            while (n < piece && i + (int)n < BUFS && bufs[i + n].state == B_QUEUED && bufs[i + n].block == next->block + n &&
                   (!direct || bufs[i + n].piece_no == next->piece_no)) {
                n++;
            }
            for (k = 0; k < n; k++) {
                next[k].state = B_READING;
            }
        }
        LightLock_Unlock(&lock);
        if (next == NULL) {
            LightEvent_Wait(&wake);
            continue;
        }
        {
            u64 t0 = svcGetSystemTick();
            PROF_START(t);
            if (!raw_read(fh_thread, next->block, n, next->data)) {
                memset(next->data, 0xFF, n * BLOCK_SIZE);
            }
            PROF_STOP(PZ_ROM_THREAD, t);
            PROF_COUNT(PZ_ROM_THREAD, n);
            if (trace) {
                host_log("rom %u: %lX-%lX read ahead, %.1f ms", host_frame(), (unsigned long)next->block,
                         (unsigned long)(next->block + n - 1), ms_since(t0));
            }
        }
        LightLock_Lock(&lock);
        for (k = 0; k < n; k++) {
            next[k].state = B_DONE;
        }
        n_ahead += n;
        LightLock_Unlock(&lock);
    }
}

static BUF* find(uint32_t b) {
    int i;
    for (i = 0; i < BUFS; i++) {
        if (bufs[i].state != B_FREE && bufs[i].block == b) {
            return &bufs[i];
        }
    }
    return NULL;
}

/* the blocks read into the cache, their buffers free again; with CVS2_ROM_ROLL, a stream's kept until read, but
   for the oldest past ahead */
static void put_done(void) {
    int i, held = 0;
    for (i = 0; i < BUFS; i++) {
        if (direct && bufs[i].state == B_DONE && bufs[i].held && host_frame() - bufs[i].touched > HELD_STALE) {
            bufs[i].held = 0;
        }
        held += bufs[i].state != B_FREE && bufs[i].held;
    }
    while (held > (int)ahead) {
        BUF* old = NULL;
        for (i = 0; i < BUFS; i++) {
            if (bufs[i].state == B_DONE && bufs[i].held && (old == NULL || bufs[i].age < old->age)) {
                old = &bufs[i];
            }
        }
        if (old == NULL) {
            break;
        }
        old->held = 0;
        held--;
    }
    for (i = 0; i < BUFS; i++) {
        if (bufs[i].state == B_DONE && !bufs[i].held) {
            naomi_rom_put(bufs[i].block, bufs[i].data);
            LightLock_Lock(&lock);
            bufs[i].state = B_FREE;
            LightLock_Unlock(&lock);
        }
    }
}

/* the first run of free buffers *n long, else the longest, its length then in *n; -1 for none */
static int free_run(uint32_t* n) {
    uint32_t len = 0, most = 0;
    int i, at = -1, best = -1;
    for (i = 0; i <= BUFS; i++) {
        if (i < BUFS && bufs[i].state == B_FREE) {
            if (len++ == 0) {
                at = i;
            }
            if (len == *n) {
                return at;
            }
        } else {
            if (len > most) {
                most = len;
                best = at;
            }
            len = 0;
        }
    }
    *n = most;
    return best;
}

/* from a buffer that has it or is reading it, else read now: with the request's blocks after it that no buffer
   has, up to a piece, into free buffers side by side */
static int rom_read(uint32_t b, uint32_t last, void* dst) {
    BUF* found;
    uint32_t n = 1, k;
    int first = -1, ok, waited = 0;
    u64 t0 = svcGetSystemTick();
    PROF_START(t);
    PROF_PLACE(PP_ROM_READ);
    LightLock_Lock(&lock);
    found = find(b);
    if (found != NULL && found->state == B_QUEUED) {
        found->state = B_FREE;
        found = NULL;
    }
    LightLock_Unlock(&lock);
    if (found == NULL) {
        /* the blocks read ahead so far into the cache: a load can take many of them in one frame */
        put_done();
    }
    LightLock_Lock(&lock);
    if (found == NULL) {
        uint32_t to = sync_last > last ? sync_last : last;
        while (n < piece && b + n <= to && b + n < file_blocks && !naomi_rom_cached(b + n)) {
            BUF* q = find(b + n);
            if (q != NULL) {
                if (q->state != B_QUEUED) {
                    break;
                }
                q->state = B_FREE;
            }
            n++;
        }
        if (n > 1 && (first = free_run(&n)) >= 0 && n > 1) {
            for (k = 0; k < n; k++) {
                bufs[first + k].block = b + k;
                bufs[first + k].state = B_READING;
                bufs[first + k].held = 0;
            }
        } else {
            n = 1;
            first = -1;
        }
    }
    LightLock_Unlock(&lock);
    if (found == NULL && first < 0) {
        ok = b < file_blocks && raw_read(fh_main, b, 1, dst);
        PROF_COUNT(PZ_ROM_MISS, 1);
        n_sync++;
        n_sync_reads++;
    } else if (found == NULL) {
        if (!(ok = raw_read(fh_main, b, n, bufs[first].data))) {
            memset(bufs[first].data, 0xFF, n * BLOCK_SIZE);
        }
        memcpy(dst, bufs[first].data, BLOCK_SIZE);
        LightLock_Lock(&lock);
        bufs[first].state = B_FREE;
        for (k = 1; k < n; k++) {
            bufs[first + k].state = B_DONE;
        }
        LightLock_Unlock(&lock);
        PROF_COUNT(PZ_ROM_MISS, n);
        n_sync += n;
        n_sync_reads++;
    } else {
        if (found->state == B_READING) {
            n_waited++;
            waited = 1;
        } else {
            n_served++;
        }
        while (found->state == B_READING) {
            svcSleepThread(100000);
        }
        memcpy(dst, found->data, BLOCK_SIZE);
        LightLock_Lock(&lock);
        found->state = B_FREE;
        found->held = 0;
        LightLock_Unlock(&lock);
        ok = 1;
    }
    PROF_STOP(PZ_ROM_MISS, t);
    if (trace) {
        host_log("rom %u: %lX (to %lX) %s %lu, %.1f ms", host_frame(), (unsigned long)b, (unsigned long)last,
                 found == NULL ? "read" : waited ? "waited for" : "taken", (unsigned long)(found == NULL ? n : 1),
                 ms_since(t0));
    }
    return ok;
}

static uint32_t req_last = 0xFFFFFFFFu, req_end;     /* the last request missed in, and how far it is read ahead */
static uint32_t req_stop = 0xFFFFFFFFu;                 /* the last block of a sound stream going on from it */
static uint32_t snd_first;                              /* that stream's first block, when it loops */
#define LOOP_BLOCKS 4                                   /* of its first blocks read ahead, for the first held one to go on from */
static int snd_loop;

/* block p queued for the thread, in the buffer at *at where it is free, else any free one, else the oldest queued
   one past last; under lock. 0 when a buffer has it or the cache does, -1 for no buffer */
static int queue_one(uint32_t p, uint32_t last, int held, int* at) {
    BUF* use;
    int i;
    if ((use = find(p)) != NULL) {
        use->touched = host_frame();
        return 0;
    }
    if (naomi_rom_cached(p)) {
        return 0;
    }
    if (*at >= 0 && *at < BUFS && bufs[*at].state == B_FREE) {
        use = &bufs[*at];
    }
    for (i = 0; i < BUFS && use == NULL; i++) {
        if (bufs[i].state == B_FREE) {
            use = &bufs[i];
        }
    }
    for (i = 0; i < BUFS && use == NULL; i++) {
        if (bufs[i].state == B_QUEUED && bufs[i].block > last && (use == NULL || bufs[i].age < use->age)) {
            use = &bufs[i];
        }
    }
    if (use == NULL) {
        return -1;
    }
    use->block = p;
    use->age = ++queue_clock;
    use->state = B_QUEUED;
    use->held = held;
    use->piece_no = piece_clock;
    use->touched = host_frame();
    *at = (int)(use - bufs) + 1;
    return 1;
}

/* after a miss: the rest of the request it was in, and for a stream the blocks after; for a sound stream that
   loops (ctr_rom_stream), its first blocks too once its read-ahead reaches its end */
static void rom_missed(uint32_t b, uint32_t last) {
    uint32_t p, want = piece;
    int at, got = 0, queued = 0;
    if (thread == NULL) {
        return;
    }
    if (last != req_last) {
        /* past a request's end only when it goes on from the one before, as a stream does */
        int on = !in_dma && req_last != 0xFFFFFFFFu && b > req_last && b <= req_end + 1;
        int again = !in_dma && snd_loop && b >= snd_first && b < snd_first + LOOP_BLOCKS && b < req_last;
        if (!on && !again) {
            req_stop = 0xFFFFFFFFu;
            snd_loop = 0;
        }
        req_end = on || again ? (last + ahead < req_stop ? last + ahead : req_stop) : last;
        req_last = last;
    }
    put_done();
    LightLock_Lock(&lock);
    /* side by side where it can, for the thread to read together */
    at = free_run(&want);
    piece_clock++;
    for (p = b + 1; p <= req_end && p < file_blocks && (got = queue_one(p, last, roll && p > last, &at)) >= 0; p++) {
        queued |= got;
    }
    if (snd_loop && got >= 0 && req_end == req_stop && last + ahead > req_stop) {
        uint32_t k, n = last + ahead - req_stop;
        for (k = 0; k < n && k < LOOP_BLOCKS && snd_first + k < req_stop &&
                    (got = queue_one(snd_first + k, last, roll, &at)) >= 0;
             k++) {
            queued |= got;
        }
    }
    LightLock_Unlock(&lock);
    if (trace && queued) {
        host_log("rom %u: %lX-%lX queued", host_frame(), (unsigned long)(b + 1), (unsigned long)(p - 1));
    }
    if (queued) {
        LightEvent_Signal(&wake);
    }
}

/* in a buffer, read or being read */
static int buffered(uint32_t b) {
    BUF* f;
    int in;
    LightLock_Lock(&lock);
    f = find(b);
    in = f != NULL && f->state != B_QUEUED;
    LightLock_Unlock(&lock);
    return in;
}

static int have(uint32_t b) {
    return naomi_rom_cached(b) || buffered(b);
}

/* the queued blocks from b to last let go */
static void unqueue(uint32_t b, uint32_t last) {
    int i;
    LightLock_Lock(&lock);
    for (i = 0; i < BUFS; i++) {
        if (bufs[i].state == B_QUEUED && bufs[i].block >= b && bufs[i].block <= last) {
            bufs[i].state = B_FREE;
            bufs[i].held = 0;
        }
    }
    LightLock_Unlock(&lock);
}

static int known(uint32_t b) {
    BUF* f;
    LightLock_Lock(&lock);
    f = find(b);
    LightLock_Unlock(&lock);
    return f != NULL || naomi_rom_cached(b);
}

/* the blocks from b to last that neither the cache nor a buffer has, queued for the thread as one piece, side by side
   where buffers are free; the first block not queued */
static uint32_t queue_piece(uint32_t b, uint32_t last) {
    uint32_t want = last - b + 1, p, n = 0;
    int i, at;
    put_done();
    LightLock_Lock(&lock);
    at = free_run(&want);
    piece_clock++;
    for (p = b; p <= last && p < file_blocks; p++) {
        BUF* use = NULL;
        if (naomi_rom_cached(p) || find(p) != NULL) {
            continue;
        }
        if (at >= 0 && at < BUFS && bufs[at].state == B_FREE) {
            use = &bufs[at];
        }
        for (i = 0; i < BUFS && use == NULL; i++) {
            if (bufs[i].state == B_FREE) {
                use = &bufs[i];
            }
        }
        if (use == NULL) {
            break;
        }
        use->block = p;
        use->age = ++queue_clock;
        use->state = B_QUEUED;
        use->held = 0;
        use->piece_no = piece_clock;
        at = (int)(use - bufs) + 1;
        n++;
    }
    LightLock_Unlock(&lock);
    if (n != 0) {
        if (trace) {
            host_log("rom %u: %lX-%lX queued", host_frame(), (unsigned long)b, (unsigned long)(p - 1));
        }
        LightEvent_Signal(&wake);
    }
    return p;
}

/* a stream of the game's DMA from a new place: the pieces after it 64, 256 and 512 KB */
static void stream_start(uint32_t last) {
    s_end = last;
    s_file_last = file_blocks - 1;
    s_step = 1;
    sync_last = 0;
}

/* after each of its requests: the next piece queued once fewer than half of CVS2_ROM_AHEAD are ahead of it */
static void stream_ahead(uint32_t last) {
    uint32_t low = ahead / 2 > 0 ? ahead / 2 : 1, to;
    if (s_end < last) {
        s_end = last;
    }
    while (s_end < s_file_last && known(s_end + 1)) {
        s_end++;
    }
    if (s_end - last >= low || s_end >= s_file_last) {
        return;
    }
    to = s_end + s_step < s_file_last ? s_end + s_step : s_file_last;
    s_end = queue_piece(s_end + 1, to) - 1;
    s_step = s_step * 4 < piece ? s_step * 4 : piece;
}

/* CVS2_ROM_DIRECT=1, the game's DMA from the image (naomi_board.c), 1 when done here. From a new place, each run of
   blocks that neither the cache nor the buffers have is read in one read straight into the game's memory, only the
   bytes asked for, and not cached. A stream (a request where the last one ended), the load queue's requests and
   one from where such a read was made before go through the cache. A stream is read ahead in growing pieces, until
   a request shorter than the one before ends it. */
static int dma_direct(uint32_t offset, void* dst, uint32_t size, int stream, int ended) {
    static uint32_t seen[64], s_at = 0xFFFFFFFFu;
    static unsigned next_seen;
    uint32_t end = offset + size, last = (end - 1) / BLOCK_SIZE, at = offset;
    int streaming = stream, i;
    uint8_t* d = dst;
    for (i = 0; i < 64 && seen[i] != offset + 1; i++) {
    }
    if (streaming || i < 64) {
        int ok;
        if (streaming && offset != s_at) {
            stream_start(last);
        }
        ok = naomi_rom_read(offset, dst, size);
        sync_last = 0;
        if (!ok) {
            return 0;
        }
        if (ended) {
            /* and one that goes on from it starts again; the read-ahead past it let go */
            unqueue(last + 1, s_end);
            s_at = 0xFFFFFFFFu;
        } else if (streaming) {
            stream_ahead(last);
            s_at = end;
        }
        return 1;
    }
    seen[next_seen++ % 64] = offset + 1;
    while (at < end) {
        uint32_t b = at / BLOCK_SIZE, n = b + 1, to;
        int in = have(b);
        while (n <= last && have(n) == in) {
            n++;
        }
        to = n * BLOCK_SIZE < end ? n * BLOCK_SIZE : end;
        if (in) {
            if (!naomi_rom_read(at, d, to - at)) {
                return 0;
            }
        } else {
            u64 t0 = svcGetSystemTick();
            u32 got = 0;
            PROF_START(t);
            unqueue(b, n - 1);
            if (R_FAILED(FSFILE_Read(fh_main, &got, at, d, to - at)) || got != to - at) {
                naomi_rom_read(at, d, to - at);
            }
            PROF_STOP(PZ_ROM_MISS, t);
            PROF_COUNT(PZ_ROM_MISS, n - b);
            n_direct++;
            n_direct_kb += (to - at) >> 10;
            if (trace) {
                host_log("rom %u: %lX+%lX straight in, %.1f ms", host_frame(), (unsigned long)at,
                         (unsigned long)(to - at), ms_since(t0));
            }
        }
        d += to - at;
        at = to;
    }
    return 1;
}

int ctr_rom_dma(uint32_t offset, void* dst, uint32_t size) {
    static uint32_t prev_end = 0xFFFFFFFFu, prev_size;
    uint32_t end = offset + size;
    int stream = offset == prev_end, ended = stream && size < prev_size, done = 0;
    prev_end = end;
    prev_size = size;
    if (!is_open || size == 0 || end < offset || (uint64_t)end > file_size) {
        return 0;
    }
    if (direct) {
        in_dma = 1;
        done = dma_direct(offset, dst, size, stream, ended);
        in_dma = 0;
    }
    return done;
}

/* CVS2_ROM_DIRECT: a sound stream (s3l.c) set to start at at, after its head was read: read ahead from there as
   when a stream has gone on from one block into the next, up to its end, and past it to its start when it loops */
void ctr_rom_stream(uint32_t at, uint32_t size, int loop) {
    uint32_t b = at / BLOCK_SIZE;
    if (!is_open || !direct || size == 0 || b == 0 || b >= file_blocks) {
        return;
    }
    req_last = req_end = b - 1;
    req_stop = (at + size - 1) / BLOCK_SIZE;
    snd_first = b;
    snd_loop = loop != 0;
    rom_missed(b, b);
}

/* between frames */
void ctr_rom_poll(void) {
    PROF_START(t);
    if (!is_open) {
        return;
    }
    put_done();
    if (host_frame() / 600 != log_frame / 600) {
        log_frame = host_frame();
        if (n_sync_reads != 0 || n_served != 0 || n_waited != 0 || n_ahead != 0 || n_direct != 0) {
            host_log("rom: %lu blocks read on the game's side in %lu reads, %lu taken from the read-ahead, %lu waited "
                     "for, %lu read ahead", (unsigned long)n_sync, (unsigned long)n_sync_reads, (unsigned long)n_served,
                     (unsigned long)n_waited, (unsigned long)n_ahead);
            if (direct) {
                host_log("rom: %lu KB read straight into the game's memory in %lu reads", (unsigned long)n_direct_kb,
                         (unsigned long)n_direct);
            }
        }
        n_sync = n_sync_reads = n_served = n_waited = n_ahead = n_direct = n_direct_kb = 0;
    }
    PROF_STOP(PZ_ROM_POLL, t);
}

static void unpack_progress(uint32_t done, uint32_t total) {
    const uint32_t width = 30;
    uint32_t i, n = done * width / total;
    printf("\x1b[u[");      /* where the screen's text left the cursor */
    for (i = 0; i < width; i++) {
        putchar(i < n ? '#' : '-');
    }
    printf("] %3lu%%", (unsigned long)(done * 100 / total));
    gfxFlushBuffers();
    gspWaitForVBlank();
    ctr_render_alive();
}

/* a long unpack's screen: its text, and a line below it the bar of unpack_progress, from its first; NULL when it is
   done. The GPU watch's 10 s check is held while it is up */
void ctr_unpack_screen(const char* text) {
    consoleClear();
    ctr_render_hold(text != NULL);
    if (text != NULL) {
        printf("%s\n\x1b[s", text);
    }
}

void ctr_unpack_progress(uint32_t done, uint32_t total) {
    static uint32_t shown = ~0u;
    uint32_t pct = total > 0 ? done * 100 / total : 0;
    ctr_render_alive();
    if (pct != shown || done == 0) {
        shown = pct;
        unpack_progress(done, total > 0 ? total : 1);
    }
}

const char* ctr_rom_error;

/* CVS2_ROM_BENCH=1: 2 MB read in pieces of 64 KB, 512 KB and 2 MB, each from its own part of the image */
static void bench(void) {
    static const uint32_t piece[] = { 0x10000, 0x80000, 0x200000, 0x10000 };
    uint8_t* buf = host_try_malloc(0x200000);
    u32 got;
    int i;
    if (buf == NULL || file_blocks < 0x500) {
        host_log("rom bench: no room");
        free(buf);
        return;
    }
    FSFILE_Read(fh_main, &got, 0, buf, BLOCK_SIZE);
    for (i = 0; i < 4; i++) {
        u64 at = (u64)(0x100 + i * 0x100) * BLOCK_SIZE, t0 = svcGetSystemTick();
        uint32_t done;
        for (done = 0; done < 0x200000; done += piece[i]) {
            FSFILE_Read(fh_main, &got, at + done, buf + done, piece[i]);
        }
        {
            double ms = (double)(svcGetSystemTick() - t0) * 1000.0 / SYSCLOCK_ARM11;
            host_log("rom bench: 2048 KB in %lu KB reads: %.1f ms, %.2f MB/s", (unsigned long)(piece[i] >> 10), ms,
                     ms > 0.0 ? 2.0 * 1000.0 / ms : 0.0);
        }
    }
    free(buf);
}

int ctr_card_free_mb(void) {
    FS_ArchiveResource sd;
    return R_SUCCEEDED(FSUSER_GetArchiveResource(&sd, SYSTEM_MEDIATYPE_SD))
               ? (int)((u64)sd.freeClusters * sd.clusterSize >> 20) : -1;
}

void ctr_pause(int ms) {
    for (; ms > 0 && aptMainLoop(); ms -= 50) {
        ctr_render_alive();
        svcSleepThread(50000000LL);
    }
}

/* the decrypted image of the data at data, made from the CHD the first time */
static int rom_open(const char* data) {
    char image[1100], path[1200];
    s32 prio = 0x30;
    FS_ArchiveResource sd;
    u64 size = 0;
    u32 limit = 0;
    int i;
    if (naomi_rom_cache_bytes < CACHE_LEAST) {
        host_log("arcade mode: a cache of %lu KB for the image, less than the %u KB it needs",
                 (unsigned long)(naomi_rom_cache_bytes >> 10), CACHE_LEAST >> 10);
        ctr_rom_error = "Arcade mode needs more memory than a 3dsx has on an Old 3DS. Install the CIA (with FBI) and "
                        "start it from the HOME Menu, or play the Dreamcast version.";
        return 0;
    }
    if (!naomi_rom_image_path(data, image, sizeof image)) {
        return 0;
    }
    snprintf(path, sizeof path, "%s%s", strncmp(image, "sdmc:", 5) != 0 ? CTR_HOME "/" : "", image);
    if (!open_raw(path, &fh_main)) {
        consoleClear();
        printf("Capcom vs. SNK 2\n\nONE-TIME DECRYPTION\n\nThe GD-ROM's game image is decrypted\ninto %s\n"
               "(159 MB), so the game can read any\npart of it quickly.\n\nThis happens only once. Please don't\n"
               "turn off the 3DS or take out the\nSD card.\n\n\x1b[s", image);
        unpack_progress(0, 1);
        ctr_render_hold(1);
        host_log("decrypting the GD-ROM's image into %s", path);
        if (R_SUCCEEDED(FSUSER_GetArchiveResource(&sd, SYSTEM_MEDIATYPE_SD))) {
            host_log("SD card: %lu MB free of %lu MB", (unsigned long)((u64)sd.freeClusters * sd.clusterSize >> 20),
                     (unsigned long)((u64)sd.totalClusters * sd.clusterSize >> 20));
        }
        if (!naomi_rom_make_image(data, image, unpack_progress) || !open_raw(path, &fh_main)) {
            ctr_render_hold(0);
            host_log("could not decrypt the GD-ROM's image into %s", path);
            ctr_rom_error = "The GD-ROM's image could not be decrypted onto the SD card: see " CTR_HOME "/" CTR_LOG
                            ". It needs 160 MB free.";
            consoleClear();
            return 0;
        }
        ctr_render_hold(0);
        consoleClear();
    }
    if (R_FAILED(FSFILE_GetSize(fh_main, &size)) || !open_raw(path, &fh_thread)) {
        FSFILE_Close(fh_main);
        return 0;
    }
    file_size = size;
    file_blocks = (uint32_t)((size + BLOCK_SIZE - 1) / BLOCK_SIZE);
    if (getenv("CVS2_ROM_BENCH") != NULL) {
        bench();
    }
    trace = getenv("CVS2_ROM_TRACE") != NULL && atoi(getenv("CVS2_ROM_TRACE")) != 0;
    direct = getenv("CVS2_ROM_DIRECT") != NULL && atoi(getenv("CVS2_ROM_DIRECT")) != 0;
    s_end = s_file_last = 0;
    if (getenv("CVS2_ROM_AHEAD") != NULL) {
        ahead = (uint32_t)atoi(getenv("CVS2_ROM_AHEAD"));
        ahead = ahead > BUFS ? BUFS : ahead;
    }
    roll = getenv("CVS2_ROM_ROLL") != NULL && atoi(getenv("CVS2_ROM_ROLL")) != 0;
    if (getenv("CVS2_ROM_PIECE") != NULL) {
        piece = (uint32_t)atoi(getenv("CVS2_ROM_PIECE")) / (BLOCK_SIZE >> 10);
        piece = piece < 1 ? 1 : piece > PIECE_MOST ? PIECE_MOST : piece;
    }
    buf_mem = malloc(BUFS * BLOCK_SIZE);
    if (buf_mem == NULL) {
        FSFILE_Close(fh_main);
        FSFILE_Close(fh_thread);
        return 0;
    }
    for (i = 0; i < BUFS; i++) {
        bufs[i].data = buf_mem + i * BLOCK_SIZE;
        bufs[i].state = B_FREE;
        bufs[i].held = 0;
    }
    LightLock_Init(&lock);
    LightEvent_Init(&wake, RESET_ONESHOT);
    quit = 0;
    svcGetThreadPriority(&prio, CUR_THREAD_HANDLE);
    thread = NULL;
    /* the system core, at 30% or more; CVS2_ROM_CORE=0: the game's core, above the game */
    if (getenv("CVS2_ROM_CORE") != NULL && atoi(getenv("CVS2_ROM_CORE")) == 0) {
        thread = threadCreate(reader_main, NULL, 16 * 1024, prio - 1, 0, false);
    } else if (R_SUCCEEDED(APT_GetAppCpuTimeLimit(&limit)) &&
               (limit >= 30 || R_SUCCEEDED(APT_SetAppCpuTimeLimit(30)))) {
        thread = threadCreate(reader_main, NULL, 16 * 1024, prio - 1, 1, false);
    }
    if (thread == NULL) {
        thread = threadCreate(reader_main, NULL, 16 * 1024, prio - 1, -2, false);
    }
    is_open = 1;
    host_log("image from %s, read ahead %s, up to %lu KB a read%s%s", path,
             thread != NULL ? "on another thread" : "not at all (no thread)", (unsigned long)(piece * (BLOCK_SIZE >> 10)),
             getenv("CVS2_ROM_PIECE") != NULL ? " (CVS2_ROM_PIECE)" : "",
             roll ? "; a stream's read ahead as it reads (CVS2_ROM_ROLL)" : "");
    if (ahead != AHEAD) {
        host_log("image: %lu blocks read past a stream's request (CVS2_ROM_AHEAD)", (unsigned long)ahead);
    }
    if (direct) {
        host_log("image: the game's reads from a new place straight into its memory, a stream's read ahead in pieces "
                 "growing to %lu KB (CVS2_ROM_DIRECT)", (unsigned long)(piece * (BLOCK_SIZE >> 10)));
    }
    return 1;
}

static void rom_close(void) {
    if (!is_open) {
        return;
    }
    if (thread != NULL) {
        quit = 1;
        LightEvent_Signal(&wake);
        threadJoin(thread, U64_MAX);
        threadFree(thread);
        thread = NULL;
    }
    FSFILE_Close(fh_main);
    FSFILE_Close(fh_thread);
    free(buf_mem);
    buf_mem = NULL;
    is_open = 0;
}

static const NAOMI_ROM_READER reader = { rom_open, rom_read, rom_missed, rom_close };

void ctr_rom_start(void) {
    naomi_rom_set_reader(&reader);
}
