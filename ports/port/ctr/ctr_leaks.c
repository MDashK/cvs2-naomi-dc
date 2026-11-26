/* ctr_leaks.c  CVS2_LEAKS=1: at a switch or restart, before the host's layers' data is put back as it began, the heap's
   blocks that a pointer in that data still holds: the restart forgets those pointers, so the blocks stay taken with
   nothing to free them. Logged by the pointer's address (a symbol in the ELF), the biggest first. newlib's malloc:
   each chunk a size word (its low bits flags) before the block, the next chunk's PREV_INUSE bit saying it is taken */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "naomi_host.h"
#include "ctr_front.h"

extern char host_span_data_begin[], host_span_data_end[], host_span_bss_begin[], host_span_bss_end[];
extern char __tdata_lma[], __bss_start__[], __end__[];
extern char* fake_heap_start;

#define MOST 32768
#define SHOWN 40

static uint32_t *mem, *size;    /* the taken blocks, in address order: taken from the heap when first wanted, so the
                                   program's own memory is the same with the report or without */
static uint8_t* seen;
static struct {
    uint32_t at, block, bytes;
} held[SHOWN];

static int find(uint32_t v, int n) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int m = (lo + hi) / 2;
        if (mem[m] == v) {
            return m;
        }
        if (mem[m] < v) {
            lo = m + 1;
        } else {
            hi = m - 1;
        }
    }
    return -1;
}

/* the taken chunks from the heap's start to its top; 0 if the walk doesn't end at the top */
static uintptr_t walk_end;
static uint32_t walk_free;      /* the free chunks' bytes, top's too */

static int walk(int* n) {
    uintptr_t c = ((uintptr_t)fake_heap_start + 7) & ~(uintptr_t)7, top = (uintptr_t)sbrk(0);
    *n = 0;
    walk_free = 0;
    while (c + 8 <= top) {
        uint32_t s = *(const uint32_t*)(c + 4) & ~7u;
        uintptr_t next = c + s;
        walk_end = c;
        if (s < 16 || next > top) {
            return 0;
        }
        if (next + 8 <= top && (*(const uint32_t*)(next + 4) & 1) != 0) {
            if (*n == MOST) {
                return 0;
            }
            mem[*n] = (uint32_t)(c + 8);
            size[*n] = s - 4;
            (*n)++;
        } else {
            walk_free += s;
        }
        c = next;
    }
    walk_end = c;
    return 1;
}

/* the blocks held from outside the host's layers too (the front end's, restart.c's own): kept on purpose */
static void mark(const char* from, const char* to, int n, uint32_t* total, int* blocks) {
    const uint32_t* w = (const uint32_t*)(((uintptr_t)from + 3) & ~(uintptr_t)3);
    for (; (const char*)(w + 1) <= to; w++) {
        int k;
        if (((const char*)w >= (const char*)mem && (const char*)w < (const char*)(mem + MOST)) ||
            ((const char*)w >= (const char*)held && (const char*)w < (const char*)(held + SHOWN))) {
            continue;   /* this file's own lists */
        }
        k = find(*w, n);
        if (k >= 0 && !seen[k]) {
            seen[k] = 1;
            *total += size[k];
            (*blocks)++;
        }
    }
}

static void scan(const char* from, const char* to, int n, uint32_t* total, int* blocks) {
    const uint32_t* w = (const uint32_t*)(((uintptr_t)from + 3) & ~(uintptr_t)3);
    for (; (const char*)(w + 1) <= to; w++) {
        int k = find(*w, n), i;
        if (k < 0 || seen[k]) {
            continue;
        }
        seen[k] = 1;
        *total += size[k];
        (*blocks)++;
        if (held[SHOWN - 1].bytes >= size[k]) {
            continue;
        }
        for (i = SHOWN - 1; i > 0 && held[i - 1].bytes < size[k]; i--) {
            held[i] = held[i - 1];
        }
        held[i].at = (uint32_t)(uintptr_t)w;
        held[i].block = *w;
        held[i].bytes = size[k];
    }
}

void ctr_leaks_report(const char* when) {
    int n, blocks = 0, kept = 0, i;
    uint32_t total = 0, all = 0, kept_bytes = 0;
    if (getenv("CVS2_LEAKS") == NULL || atoi(getenv("CVS2_LEAKS")) == 0) {
        return;
    }
    if (mem == NULL && (mem = host_try_malloc(MOST * 9)) == NULL) {
        host_log("leaks: no room for the report");
        return;
    }
    size = mem + MOST;
    seen = (uint8_t*)(size + MOST);
    if (!walk(&n)) {
        host_log("leaks: the heap's chunks walked only to %08lx of %08lx-%08lx (%d of them)", (unsigned long)walk_end,
                 (unsigned long)(uintptr_t)fake_heap_start, (unsigned long)(uintptr_t)sbrk(0), n);
    }
    memset(seen, 0, MOST);
    memset(held, 0, sizeof held);
    for (i = 0; i < n; i++) {
        all += size[i];
    }
    mark(host_span_data_end, __tdata_lma, n, &kept_bytes, &kept);
    mark(__bss_start__, host_span_bss_begin, n, &kept_bytes, &kept);
    mark(host_span_bss_end, __end__, n, &kept_bytes, &kept);
    scan(host_span_data_begin, host_span_data_end, n, &total, &blocks);
    scan(host_span_bss_begin, host_span_bss_end, n, &total, &blocks);
    host_log("leaks %s: %u blocks taken, %lu KB (%lu KB free); %d, %lu KB, held from outside the host's layers; %d, %lu KB, held only by "
             "their data, which the restart forgets", when, n, (unsigned long)all >> 10, (unsigned long)walk_free >> 10, kept,
             (unsigned long)kept_bytes >> 10, blocks, (unsigned long)total >> 10);
    for (i = 0; i < SHOWN && held[i].bytes != 0; i++) {
        host_log("  leak: %lu KB at %08lx, held at %08lx", (unsigned long)held[i].bytes >> 10,
                 (unsigned long)held[i].block, (unsigned long)held[i].at);
    }
}
