/*
 * coro_x360.c  Coroutines on the Xbox 360's fibers (the native layer's, x360_plat.h), as coro_win32.c on Win32's
 */

#include <stdlib.h>

#include "coro.h"
#include "x360_plat.h"

struct coro {
    void* fiber;
    void (*fn)(void*);
    void* arg;
    int owns_fiber;
    unsigned stack_size;
};

static coro* current;

static void fiber_entry(void* p) {
    coro* c = p;
    c->fn(c->arg);
    abort();                                            /* a coroutine never returns */
}

coro* coro_self(void) {
    if (current == NULL) {
        current = calloc(1, sizeof(coro));
        current->fiber = plat_fiber_self();
    }
    return current;
}

coro* coro_create(void (*fn)(void*), void* arg, unsigned stack_size) {
    coro* c = calloc(1, sizeof(coro));
    coro_self();
    c->fn = fn;
    c->arg = arg;
    c->stack_size = stack_size;
    c->fiber = plat_fiber_new(stack_size, fiber_entry, c);
    c->owns_fiber = 1;
    return c;
}

/* a fiber can't be rewound: a new one */
void coro_restart(coro* c, void (*fn)(void*), void* arg) {
    if (c != current && c->owns_fiber) {
        plat_fiber_delete(c->fiber);
        c->fn = fn;
        c->arg = arg;
        c->fiber = plat_fiber_new(c->stack_size, fiber_entry, c);
    }
}

void coro_delete(coro* c) {
    if (c != NULL && c != current) {
        if (c->owns_fiber) {
            plat_fiber_delete(c->fiber);
        }
        free(c);
    }
}

void coro_switch(coro* to) {
    coro_self();
    if (to != current) {
        current = to;
        plat_fiber_switch(to->fiber);
    }
}

/* division by zero gives 0 everywhere in the little-endian world already (tools/x360/leswap.py --divzero) */
void host_divzero_install(void) {
}
