/*
 * dc_vcdiff.c  A VCDIFF delta (RFC 3284) applied to a file in memory: the form of the English patch's xdeltas, with
 * the standard's own code table and no second compression of its sections
 */

#include <stdint.h>
#include <string.h>

#include "naomi_host.h"

enum { NOOP, ADD, RUN, COPY };

typedef struct {
    uint8_t type1, size1, mode1, type2, size2, mode2;
} INST;

/* the default code table (RFC 3284, 5.6) */
static INST table[256];

static void make_table(void) {
    int i = 0, m, s, a, c;
    table[i++] = (INST){ RUN, 0, 0, NOOP, 0, 0 };
    for (s = 0; s <= 17; s++) {
        table[i++] = (INST){ ADD, (uint8_t)s, 0, NOOP, 0, 0 };
    }
    for (m = 0; m < 9; m++) {
        table[i++] = (INST){ COPY, 0, (uint8_t)m, NOOP, 0, 0 };
        for (s = 4; s <= 18; s++) {
            table[i++] = (INST){ COPY, (uint8_t)s, (uint8_t)m, NOOP, 0, 0 };
        }
    }
    for (m = 0; m < 6; m++) {
        for (a = 1; a <= 4; a++) {
            for (c = 4; c <= 6; c++) {
                table[i++] = (INST){ ADD, (uint8_t)a, 0, COPY, (uint8_t)c, (uint8_t)m };
            }
        }
    }
    for (m = 6; m < 9; m++) {
        for (a = 1; a <= 4; a++) {
            table[i++] = (INST){ ADD, (uint8_t)a, 0, COPY, 4, (uint8_t)m };
        }
    }
    for (m = 0; m < 9; m++) {
        table[i++] = (INST){ COPY, 4, (uint8_t)m, ADD, 1, 0 };
    }
}

typedef struct {
    const uint8_t* p;
    const uint8_t* end;
} IN;

/* a number of 7-bit digits, the last without its top bit; 0 when the input ends first or it is too big */
static int num(IN* in, uint32_t* v) {
    uint32_t n = 0;
    int k;
    for (k = 0; k < 5 && in->p < in->end; k++) {
        uint8_t b = *in->p++;
        if (n > 0x01FFFFFF) {
            return 0;
        }
        n = n << 7 | (b & 0x7F);
        if (!(b & 0x80)) {
            *v = n;
            return 1;
        }
    }
    return 0;
}

static int byte(IN* in, uint32_t* v) {
    if (in->p >= in->end) {
        return 0;
    }
    *v = *in->p++;
    return 1;
}

/* the delta applied to src into out, which must come to exactly out_n bytes; NULL when done, else why not */
const char* dc_vcdiff(const uint8_t* src, uint32_t src_n, const uint8_t* delta, uint32_t delta_n, uint8_t* out,
                      uint32_t out_n) {
    IN in = { delta, delta + delta_n };
    uint32_t done = 0;
    if (table[1].type1 == NOOP) {
        make_table();
    }
    if (delta_n < 5 || memcmp(delta, "\xD6\xC3\xC4", 3) != 0 || delta[3] != 0) {
        return "not a VCDIFF delta";
    }
    if (delta[4] != 0) {
        return "a delta with its own code table or a compressed one";
    }
    in.p += 5;
    while (in.p < in.end) {
        uint32_t win, seg_n = 0, seg_at = 0, len, tgt_n, ind, data_n, inst_n, addr_n, here, near[4] = { 0 }, nexti = 0;
        uint32_t same[768];
        const uint8_t* seg = NULL;
        IN data, inst, addr;
        if (!byte(&in, &win) || (win & ~7u) != 0 || (win & 3) == 3) {
            return "a broken window";
        }
        if (win & 3) {
            if (!num(&in, &seg_n) || !num(&in, &seg_at)) {
                return "a broken window";
            }
            if (win & 1) {
                if (seg_at > src_n || seg_n > src_n - seg_at) {
                    return "a window past the source's end";
                }
                seg = src + seg_at;
            } else {
                if (seg_at > done || seg_n > done - seg_at) {
                    return "a window past the result's end";
                }
                seg = out + seg_at;
            }
        }
        if (!num(&in, &len) || !num(&in, &tgt_n) || !byte(&in, &ind) || !num(&in, &data_n) || !num(&in, &inst_n) ||
            !num(&in, &addr_n)) {
            return "a broken window";
        }
        if (ind != 0) {
            return "compressed sections";
        }
        if (win & 4) {
            in.p += 4;      /* xdelta's Adler-32 of the window, not checked: the caller checks the whole result */
        }
        if (in.p > in.end || (uint32_t)(in.end - in.p) < data_n || (uint32_t)(in.end - in.p) - data_n < inst_n ||
            (uint32_t)(in.end - in.p) - data_n - inst_n < addr_n) {
            return "a window past the delta's end";
        }
        if (tgt_n > out_n - done) {
            return "a result longer than it should be";
        }
        data = (IN){ in.p, in.p + data_n };
        inst = (IN){ data.end, data.end + inst_n };
        addr = (IN){ inst.end, inst.end + addr_n };
        in.p = addr.end;
        memset(same, 0, sizeof same);
        here = 0;   /* the window's bytes made so far */
        while (inst.p < inst.end) {
            const INST* t = &table[*inst.p++];
            int half;
            for (half = 0; half < 2; half++) {
                uint32_t type = half ? t->type2 : t->type1, size = half ? t->size2 : t->size1;
                uint32_t mode = half ? t->mode2 : t->mode1, a, i;
                uint8_t* to = out + done + here;
                if (type == NOOP) {
                    continue;
                }
                if (size == 0 && !num(&inst, &size)) {
                    return "a broken instruction";
                }
                if (size > tgt_n - here) {
                    return "an instruction past its window";
                }
                if (type == ADD) {
                    if ((uint32_t)(data.end - data.p) < size) {
                        return "an add past its data";
                    }
                    memcpy(to, data.p, size);
                    data.p += size;
                } else if (type == RUN) {
                    if (data.p >= data.end) {
                        return "a run past its data";
                    }
                    memset(to, *data.p++, size);
                } else {
                    uint32_t at = seg_n + here, v;
                    if (mode == 0) {
                        if (!num(&addr, &a)) {
                            return "a broken address";
                        }
                    } else if (mode == 1) {
                        if (!num(&addr, &v) || v > at) {
                            return "a broken address";
                        }
                        a = at - v;
                    } else if (mode < 6) {
                        if (!num(&addr, &v)) {
                            return "a broken address";
                        }
                        a = near[mode - 2] + v;
                    } else {
                        if (!byte(&addr, &v)) {
                            return "a broken address";
                        }
                        a = same[(mode - 6) * 256 + v];
                    }
                    near[nexti] = a;
                    nexti = (nexti + 1) & 3;
                    same[a % 768] = a;
                    if (a >= at) {
                        return "a copy from past what is made";
                    }
                    /* from the segment, then from the window's own bytes, which a copy may overlap */
                    for (i = 0; i < size; i++, a++) {
                        to[i] = a < seg_n ? seg[a] : out[done + a - seg_n];
                    }
                }
                here += size;
            }
        }
        if (here != tgt_n) {
            return "a window shorter than it says";
        }
        done += tgt_n;
    }
    return done == out_n ? NULL : "a result shorter than it should be";
}
