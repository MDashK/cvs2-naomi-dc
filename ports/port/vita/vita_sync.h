/*
 * vita_sync.h  A lock and its condition from the Vita's kernel, for the threads the front end makes itself
 *
 * VitaSDK's pthreads (pthread-embedded) keep data for each thread that pthread_create made, and pthread_cond_wait reads
 * it: from a thread made by sceKernelCreateThread it reads through a null pointer. The kernel's own mutex and condition
 * work from any thread.
 */

#ifndef VITA_SYNC_H
#define VITA_SYNC_H

#include <psp2/kernel/threadmgr.h>

typedef struct {
    SceUID mutex, cond;
} VITA_SYNC;

static inline int vita_sync_init(VITA_SYNC* s, const char* name) {
    s->mutex = sceKernelCreateMutex(name, 0, 0, NULL);
    s->cond = s->mutex >= 0 ? sceKernelCreateCond(name, 0, s->mutex, NULL) : -1;
    return s->mutex >= 0 && s->cond >= 0;
}

static inline void vita_lock(VITA_SYNC* s) {
    sceKernelLockMutex(s->mutex, 1, NULL);
}

static inline void vita_unlock(VITA_SYNC* s) {
    sceKernelUnlockMutex(s->mutex, 1);
}

/* the lock held: let go until the condition is signalled, then held again */
static inline void vita_wait(VITA_SYNC* s) {
    sceKernelWaitCond(s->cond, NULL);
}

static inline void vita_wake_all(VITA_SYNC* s) {
    sceKernelSignalCondAll(s->cond);
}

#endif
