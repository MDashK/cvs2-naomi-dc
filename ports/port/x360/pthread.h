/*
 * pthread.h  The few POSIX threads calls port/mister/mister_reader.c (the disc's reader, the MiSTer's and the Vita's)
 * makes, over the Xbox 360's native layer (x360_plat.h): picolibc has no threads of its own here
 */

#ifndef X360_PTHREAD_H
#define X360_PTHREAD_H

#include <stddef.h>
#include <stdint.h>

#include "x360_plat.h"

typedef uint32_t pthread_t;         /* the thread's id: pthread_self and pthread_equal compare them */
typedef struct {
    unsigned stack;
} pthread_attr_t;
typedef struct {
    void* lock;                     /* made at the first use */
} pthread_mutex_t;
typedef struct {
    void* cond;
} pthread_cond_t;
typedef int pthread_mutexattr_t;
typedef int pthread_condattr_t;

#define PTHREAD_MUTEX_INITIALIZER { NULL }
#define PTHREAD_COND_INITIALIZER { NULL }

/* the first use's making, under one lock (x360_sys.c makes it before any thread) */
void* x360_once_lock(void);

static inline void* x360_made(void** at, void* (*make)(void)) {
    if (__atomic_load_n(at, __ATOMIC_ACQUIRE) == NULL) {
        plat_lock(x360_once_lock());
        if (*at == NULL) {
            __atomic_store_n(at, make(), __ATOMIC_RELEASE);
        }
        plat_unlock(x360_once_lock());
    }
    return *at;
}

static inline int pthread_mutex_init(pthread_mutex_t* m, const pthread_mutexattr_t* a) {
    (void)a;
    m->lock = plat_lock_new();
    return 0;
}

static inline int pthread_mutex_lock(pthread_mutex_t* m) {
    plat_lock(x360_made(&m->lock, plat_lock_new));
    return 0;
}

static inline int pthread_mutex_unlock(pthread_mutex_t* m) {
    plat_unlock(m->lock);
    return 0;
}

static inline int pthread_cond_init(pthread_cond_t* c, const pthread_condattr_t* a) {
    (void)a;
    c->cond = plat_cond_new();
    return 0;
}

static inline int pthread_cond_wait(pthread_cond_t* c, pthread_mutex_t* m) {
    plat_cond_wait(x360_made(&c->cond, plat_cond_new), m->lock);
    return 0;
}

/* one waiter or all: the readers' waits are loops on their condition, so waking all is the same */
static inline int pthread_cond_broadcast(pthread_cond_t* c) {
    plat_cond_wake_all(x360_made(&c->cond, plat_cond_new));
    return 0;
}

static inline int pthread_cond_signal(pthread_cond_t* c) {
    return pthread_cond_broadcast(c);
}

static inline int pthread_attr_init(pthread_attr_t* a) {
    a->stack = 0;
    return 0;
}

static inline int pthread_attr_destroy(pthread_attr_t* a) {
    (void)a;
    return 0;
}

static inline int pthread_attr_setstacksize(pthread_attr_t* a, size_t n) {
    a->stack = (unsigned)n;
    return 0;
}

/* a new thread, on hardware thread 3 (core 1's second, beside the drawing: the disc reader waits more than it
   works), its id given back once it runs */
int x360_pthread_create(pthread_t* t, const pthread_attr_t* a, void* (*fn)(void*), void* arg);
#define pthread_create x360_pthread_create

static inline pthread_t pthread_self(void) {
    return plat_thread_id();
}

static inline int pthread_equal(pthread_t a, pthread_t b) {
    return a == b;
}

static inline int pthread_detach(pthread_t t) {
    (void)t;
    return 0;
}

#define pthread_setname_np(t, name) ((void)(t), (void)(name), 0)

#endif
