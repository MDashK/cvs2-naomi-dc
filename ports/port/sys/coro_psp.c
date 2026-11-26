/*
 * coro_psp.c  Coroutines on the PSP as threads, one running at a time and each waiting on its own semaphore: the
 * PSP stops dead when a thread makes a system call on a stack the kernel did not give it
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <pspintrman.h>
#include <pspkernel.h>
#include <pspthreadman.h>

#include "coro.h"

struct coro {
    SceUID thread, sema;
    int started;
    unsigned stack_size;
    uint32_t fcr31;         /* the creator's FPU modes, its traps off: a new thread starts with them on */
    void (*fn)(void*);
    void* arg;
};

static coro main_coro;
static coro* current;
unsigned coro_psp_switches;
uint32_t coro_psp_creator_fcr31;    /* the last coroutine's creator's FPU modes, before its traps are cleared */

/* the FPU's modes the SH-4's are (flush, round to nearest, no traps): a thread found otherwise is set back, and it
   is kept for the log (coro_psp_fpu_take) */
#define FPU_MODES 0x01000F83u
#define FPU_SH4 0x01000000u
#define FPU_SEEN 16
static struct {
    const char* where;
    uint32_t fcr31;
    SceUID thread;
    unsigned frame;
} fpu_seen[FPU_SEEN];
static unsigned fpu_put, fpu_got;
unsigned coro_psp_fpu_frame;        /* the frame shown last, for the log */

void coro_psp_fpu_keep(const char* where) {
    uint32_t f;
    __asm__ volatile("cfc1 %0, $31" : "=r"(f));
    if ((f & FPU_MODES) != FPU_SH4) {
        int k = sceKernelCpuSuspendIntr();
        unsigned i = fpu_put % FPU_SEEN;
        fpu_seen[i].where = where;
        fpu_seen[i].fcr31 = f;
        fpu_seen[i].thread = sceKernelGetThreadId();
        fpu_seen[i].frame = coro_psp_fpu_frame;
        fpu_put++;
        sceKernelCpuResumeIntr(k);
        f = (f & ~(FPU_MODES | 0x0003F000u)) | FPU_SH4;
        __asm__ volatile("ctc1 %0, $31" : : "r"(f));
    }
}

/* the next thread found with other modes, oldest first: 0 when there is none; lost counts those the ring dropped */
int coro_psp_fpu_take(const char** where, uint32_t* fcr31, int* thread, unsigned* frame, unsigned* lost) {
    int k = sceKernelCpuSuspendIntr(), got = 0;
    *lost = 0;
    if (fpu_put - fpu_got > FPU_SEEN) {
        *lost = fpu_put - fpu_got - FPU_SEEN;
        fpu_got = fpu_put - FPU_SEEN;
    }
    if (fpu_got != fpu_put) {
        unsigned i = fpu_got++ % FPU_SEEN;
        *where = fpu_seen[i].where, *fcr31 = fpu_seen[i].fcr31, *thread = fpu_seen[i].thread;
        *frame = fpu_seen[i].frame;
        got = 1;
    }
    sceKernelCpuResumeIntr(k);
    return got;
}

static void fail(const char* what, int err) {
    fprintf(stderr, "coro: %s failed (%08X)\n", what, (unsigned)err);
    abort();
}

static int entry(SceSize args, void* argp) {
    coro* c = *(coro**)argp;
    (void)args;
    __asm__ volatile("ctc1 %0, $31" : : "r"(c->fcr31));
    c->fn(c->arg);
    abort();                                            /* a coroutine never returns */
    return 0;
}

static void make_thread(coro* c) {
    __asm__ volatile("cfc1 %0, $31" : "=r"(c->fcr31));
    coro_psp_creator_fcr31 = c->fcr31;
    c->fcr31 &= ~0x0003FF80u;   /* no float traps, as on the SH-4: cause and enables cleared */
    c->thread = sceKernelCreateThread("game", entry, sceKernelGetThreadCurrentPriority(), c->stack_size,
                                      THREAD_ATTR_USER | THREAD_ATTR_VFPU, NULL);
    if (c->thread < 0) {
        fail("sceKernelCreateThread", c->thread);
    }
    c->started = 0;
}

coro* coro_self(void) {
    if (current == NULL) {
        main_coro.thread = sceKernelGetThreadId();
        main_coro.sema = sceKernelCreateSema("coro", 0, 0, 1, NULL);
        main_coro.started = 1;
        current = &main_coro;
    }
    return current;
}

/* 1 on the thread whose turn it is, 0 on any other; -1 before there are coroutines */
int coro_psp_turn(void) {
    coro* c = current;
    return c == NULL ? -1 : sceKernelGetThreadId() == c->thread;
}

coro* coro_create(void (*fn)(void*), void* arg, unsigned stack_size) {
    coro* c = calloc(1, sizeof(coro));
    coro_self();
    if (c == NULL) {
        fail("calloc", 0);
    }
    c->sema = sceKernelCreateSema("coro", 0, 0, 1, NULL);
    if (c->sema < 0) {
        fail("sceKernelCreateSema", c->sema);
    }
    c->stack_size = stack_size;
    c->fn = fn;
    c->arg = arg;
    make_thread(c);
    return c;
}

void coro_restart(coro* c, void (*fn)(void*), void* arg) {
    if (c != current && c != &main_coro) {
        sceKernelTerminateDeleteThread(c->thread);
        sceKernelDeleteSema(c->sema);
        c->sema = sceKernelCreateSema("coro", 0, 0, 1, NULL);
        c->fn = fn;
        c->arg = arg;
        make_thread(c);
    }
}

void coro_delete(coro* c) {
    if (c != NULL && c != current && c != &main_coro) {
        sceKernelTerminateDeleteThread(c->thread);
        sceKernelDeleteSema(c->sema);
        free(c);
    }
}

void coro_switch(coro* to) {
    coro* from = coro_self();
    if (to == from) {
        return;
    }
    current = to;
    coro_psp_switches++;
    if (!to->started) {
        to->started = 1;
        sceKernelStartThread(to->thread, sizeof to, &to);
    } else {
        sceKernelSignalSema(to->sema, 1);
    }
    sceKernelWaitSema(from->sema, 1, NULL);
    coro_psp_fpu_keep("a coroutine's turn again");
}

static coro* bench_back;

static void bench_fn(void* arg) {
    (void)arg;
    for (;;) {
        coro_switch(bench_back);
    }
}

/* a switch's time in microseconds, from n round trips to a coroutine that does nothing */
float coro_psp_bench(unsigned n) {
    coro* c;
    uint64_t t0;
    unsigned i, before = coro_psp_switches;
    bench_back = coro_self();
    c = coro_create(bench_fn, NULL, 16u << 10);
    coro_switch(c);
    t0 = sceKernelGetSystemTimeWide();
    for (i = 0; i < n; i++) {
        coro_switch(c);
    }
    t0 = sceKernelGetSystemTimeWide() - t0;
    coro_delete(c);
    coro_psp_switches = before;
    return (float)t0 / (float)(2 * n);
}
