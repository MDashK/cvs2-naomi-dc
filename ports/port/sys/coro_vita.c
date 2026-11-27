/*
 * coro_vita.c  Coroutines for the PS Vita: each one a thread of its own, handed the turn by semaphores, so only one runs
 * at a time
 *
 * coro_arm.c's stack switch won't do here: the Vita's system calls check that the stack pointer lies in the calling
 * thread's own stack, and stop the program with a "stack overflow" when it is in memory of the heap's. A thread's stack
 * is its own, so the game's C can make every call it likes.
 */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#include <psp2/kernel/cpu.h>
#include <psp2/kernel/threadmgr.h>

#include "coro.h"

/* a thread's own part, which it alone frees: coro_restart gives the caller's coro a new one */
typedef struct {
    pthread_t thread;       /* made by pthread_create, so the game's C may use pthreads too (the disc reader's lock) */
    SceUID turn;            /* signalled when the coroutine is to run */
    void (*fn)(void*);
    void* arg;
    unsigned stack_size;
    volatile int dying;     /* when it next has the turn, the thread ends itself */
} RUN;

struct coro {
    RUN* run;
};

static RUN main_run;
static coro main_coro = { &main_run };
static coro* current;

/* until this coroutine has the turn; a deleted one never comes back from here */
static void wait_turn(RUN* r) {
    sceKernelWaitSema(r->turn, 1, NULL);
    if (r->dying) {
        sceKernelDeleteSema(r->turn);
        free(r);
        pthread_exit(NULL);
    }
}

static void* coro_thread(void* arg) {
    RUN* r = arg;
    /* on core 0 with the main thread, as the two take turns */
    sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(), SCE_KERNEL_CPU_MASK_USER_0);
    wait_turn(r);
    r->fn(r->arg);
    fprintf(stderr, "a coroutine returned\n");      /* a coroutine never returns */
    abort();
    return NULL;
}

coro* coro_self(void) {
    if (current == NULL) {
        main_run.turn = sceKernelCreateSema("cvs2 host turn", 0, 0, 1, NULL);
        current = &main_coro;
    }
    return current;
}

static RUN* start(void (*fn)(void*), void* arg, unsigned stack_size) {
    RUN* r = calloc(1, sizeof(RUN));
    if (r == NULL) {
        fprintf(stderr, "coro_create: no memory\n");
        abort();
    }
    r->fn = fn;
    r->arg = arg;
    r->stack_size = (stack_size + 0xFFF) & ~0xFFFu;
    r->turn = sceKernelCreateSema("cvs2 coro turn", 0, 0, 1, NULL);
    {
        pthread_attr_t attr;
        int err;
        pthread_attr_init(&attr);
        pthread_attr_setstacksize(&attr, r->stack_size);
        pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
        err = r->turn < 0 ? -1 : pthread_create(&r->thread, &attr, coro_thread, r);
        pthread_attr_destroy(&attr);
        if (err != 0) {
            fprintf(stderr, "coro_create: no thread (%08x, %d)\n", (unsigned)r->turn, err);
            abort();
        }
    }
    return r;
}

/* the thread ends at its next turn, freeing its part */
static void end(RUN* r) {
    r->dying = 1;
    sceKernelSignalSema(r->turn, 1);
}

coro* coro_create(void (*fn)(void*), void* arg, unsigned stack_size) {
    coro* c = calloc(1, sizeof(coro));
    coro_self();
    if (c == NULL) {
        fprintf(stderr, "coro_create: no memory\n");
        abort();
    }
    c->run = start(fn, arg, stack_size);
    return c;
}

void coro_restart(coro* c, void (*fn)(void*), void* arg) {
    if (c != current && c != &main_coro) {
        unsigned stack_size = c->run->stack_size;
        end(c->run);
        c->run = start(fn, arg, stack_size);
    }
}

void coro_delete(coro* c) {
    if (c != NULL && c != current && c != &main_coro) {
        end(c->run);
        free(c);
    }
}

void coro_switch(coro* to) {
    coro* from = coro_self();
    if (to != from) {
        current = to;
        sceKernelSignalSema(to->run->turn, 1);
        wait_turn(from->run);
    }
}
