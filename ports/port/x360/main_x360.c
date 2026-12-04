/*
 * main_x360.c  The Xbox 360's front end: the frame's lists drawn by the GPU through rd_gl1 (the MiSTer's and the Vita's
 * OpenGL 1 renderer) over the native layer's D3D9 (port/x360/msbuild/gl_d3d9.cpp), the pads read with XInput, the
 * sound made on its own thread (x360_audio.c), the saves by x360_save.c's thread, and each part's time a frame in
 * the log
 *
 * All of this is the little-endian world (tools/x360/cc_le.py); x360_plat.h is the native layer it calls. The game
 * runs as a fiber of this thread (coro_x360.c) and asks for its frame in nlWaitVSync: host_present only marks it, and
 * this thread hands it to the drawing, which draws it on core 1 a frame behind while the game makes the next one on
 * core 0 (as the Vita's and the MiSTer's CVS2_PIPE): a frame takes the longer of the two, not their sum.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "naomi_host.h"
#include "naomi_input.h"
#include "rd.h"
#include "rd_gl1.h"
#include "../nl/nl_port.h"
#include "front_art.h"
#include "menu_font.h"
#include "x360_front.h"
#include "x360_plat.h"

void x360_audio_open(void);        /* x360_audio.c */
void x360_audio_frame(void);
void x360_audio_idle(void);
void x360_audio_close(void);
void sdl_save_flush(void);         /* x360_save.c (sdl_save.c) */
void snd_close(void);

/* the few GL calls made here, beside rd_gl1's: the native layer's (scalars only) */
void glDisable(unsigned cap);
void glViewport(int x, int y, int w, int h);
void glClearColor(float r, float g, float b, float a);
void glClear(unsigned mask);
#define GL_SCISSOR_TEST 0x0C11
#define GL_COLOR_BUFFER_BIT 0x00004000
#define GL_DEPTH_BUFFER_BIT 0x00000100

static HOST_INPUT input;
static unsigned presented;

/* ---- a watch on the threads: where each was when the main loop stopped going round (a stall's place, in the log) */
volatile int x360_mark_main, x360_mark_draw, x360_mark_audio;
static volatile unsigned loops;
static const char* volatile last_crumb;

static void crumb(const char* what) {
    last_crumb = what;
}

static int watch_main(void* arg) {
    unsigned seen = 0, still = 0;
    (void)arg;
    for (;;) {
        plat_sleep_ms(1000);
        if (loops != seen) {
            seen = loops, still = 0;
            continue;
        }
        if (++still == 3 || still % 15 == 0) {
            host_log("watch: the main loop has not gone round for %u s (loop %u, frame %u): main at %d, drawing at %d, "
                     "sound at %d, last crumb %s", still, seen, presented, x360_mark_main, x360_mark_draw,
                     x360_mark_audio, last_crumb != NULL ? last_crumb : "(none)");
        }
    }
    return 0;
}
static int frame_due;               /* host_present's mark: the game has a frame for this thread to draw */
static int gl_lists;                /* rd_gl1 draws the lists */
static uint32_t frame[RD_WIDTH * RD_HEIGHT];
static int screen_w = 1280, screen_h = 720;

const HOST_INPUT* host_input(void) {
    return &input;
}

static uint64_t now_us(void) {
    return plat_time_us();
}

/* ---- the picture ---- */

static int pic_x, pic_y, pic_w = RD_WIDTH, pic_h = RD_HEIGHT;

/* cvs2.cfg's scale: fit (4:3, the default), integer (640 by 480, sharp) or stretch (the whole screen) */
static void set_scaling(void) {
    const char* s = config_get("scale");
    if (s != NULL && strcmp(s, "stretch") == 0) {
        pic_w = screen_w, pic_h = screen_h;
    } else if (s != NULL && strcmp(s, "integer") == 0) {
        pic_w = RD_WIDTH, pic_h = RD_HEIGHT;
    } else {
        pic_h = screen_h, pic_w = screen_h * 4 / 3;
    }
    pic_x = (screen_w - pic_w) / 2;
    pic_y = (screen_h - pic_h) / 2;
    rd_gl1_size(pic_w, pic_h);
    rd_gl1_origin(pic_x, pic_y);
}

static void memory_line(void) {
    host_log("memory: %u KB free", (unsigned)plat_free_kb());
}

static int video_init(void) {
    if (!plat_video_open()) {
        host_log("video: D3D9 could not start");
        return 0;
    }
    screen_w = plat_screen_w();
    screen_h = plat_screen_h();
    host_log("video: %dx%d", screen_w, screen_h);
    /* as on the Vita: merge (each list's triangles grouped by state), zmerge, deep=2, the fog as the fog unit's
       constant or the opaque list's alpha, and one buffer a flush (port/render/rd_gl1.c) */
    rd_gl1_options(getenv("CVS2_GL1") != NULL ? getenv("CVS2_GL1")
                                              : "pool nogap mergeall zmerge vbo afog cfog respec deep=2 vfog2 vfog");
    gl_lists = rd_gl1_init((RD_GL_PROC)plat_gl_proc);
    host_log("renderer: %s", gl_lists ? "rd_gl1 on D3D9" : "none: rd_gl1 could not start (the line above says why)");
    memory_line();
    return gl_lists;
}

static void frame_begin(void) {
    glDisable(GL_SCISSOR_TEST);
    glViewport(0, 0, screen_w, screen_h);
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

/* ---- each part's time a frame, in the log every CVS2_STATS frames (600 unless set; 0 for none) ---- */

/* game: the game's frame; draw and swap: the drawing's; sound: handing the frame's sound over; frame: from frame to
   frame */
enum { T_GAME, T_WAIT, T_DRAW, T_SWAP, T_SOUND, T_FRAME, T_SPANS };
static const char* const span_names[T_SPANS] = { "game", "wait", "draw", "swap", "sound", "frame" };
static uint64_t span_sum[T_SPANS], span_most[T_SPANS];
static unsigned stat_every = 600, stat_frames;
static RD_GL1_STATS gl_sum;

static void span_add(int i, uint64_t us) {
    span_sum[i] += us;
    span_most[i] = us > span_most[i] ? us : span_most[i];
}

static void stats_frame(void) {
    char line[400];
    int i, n;
    if (stat_every == 0 || ++stat_frames < stat_every) {
        return;
    }
    n = snprintf(line, sizeof line, "frames %u-%u:", presented - stat_frames + 1, presented);
    for (i = 0; i < T_SPANS; i++) {
        n += snprintf(line + n, sizeof line - (size_t)n, " %s %.2f (%.2f)", span_names[i],
                      span_sum[i] / 1000.0 / stat_frames, span_most[i] / 1000.0);
    }
    snprintf(line + n, sizeof line - (size_t)n, " ms, %.1f fps",
             span_sum[T_FRAME] > 0 ? stat_frames * 1e6 / span_sum[T_FRAME] : 0.0);
    host_log("%s", line);
    if (gl_lists) {
        host_log("gl: build %.2f draw %.2f ms, %.1f uploads (%.0f KB) %.0f batches %.0f tris a frame",
                 gl_sum.us_build / 1000.0 / stat_frames, gl_sum.us_draw / 1000.0 / stat_frames,
                 (double)gl_sum.uploads / stat_frames, gl_sum.upload_bytes / 1024.0 / stat_frames,
                 (double)gl_sum.batches / stat_frames, (double)gl_sum.tris / stat_frames);
        host_log("gl: scan %.2f, opaque and punch %.2f, translucent %.2f, its groups %.2f ms; draws %.0f opaque, %.0f "
                 "punch, %.0f translucent, %.0f textures bound",
                 gl_sum.us_scan / 1000.0 / stat_frames, gl_sum.us_lists / 1000.0 / stat_frames,
                 gl_sum.us_trans / 1000.0 / stat_frames, gl_sum.us_flush / 1000.0 / stat_frames,
                 (double)gl_sum.list_batches[0] / stat_frames, (double)gl_sum.list_batches[1] / stat_frames,
                 (double)gl_sum.list_batches[2] / stat_frames, (double)gl_sum.binds / stat_frames);
    }
    memory_line();
    memset(&gl_sum, 0, sizeof gl_sum);
    memset(span_sum, 0, sizeof span_sum);
    memset(span_most, 0, sizeof span_most);
    stat_frames = 0;
}

/* ---- the frame ---- */

/* on the game's fiber, in nlWaitVSync: drawn on this one once the game has handed back the turn */
void host_present(void) {
    frame_due = 1;
}

static void gl_stats_add(void) {
    gl_sum.us_build += rd_gl1_stats.us_build, gl_sum.us_draw += rd_gl1_stats.us_draw;
    gl_sum.uploads += rd_gl1_stats.uploads, gl_sum.upload_bytes += rd_gl1_stats.upload_bytes;
    gl_sum.batches += rd_gl1_stats.batches, gl_sum.tris += rd_gl1_stats.tris;
    gl_sum.us_scan += rd_gl1_stats.us_scan, gl_sum.us_lists += rd_gl1_stats.us_lists;
    gl_sum.us_trans += rd_gl1_stats.us_trans, gl_sum.us_flush += rd_gl1_stats.us_flush;
    gl_sum.list_batches[0] += rd_gl1_stats.list_batches[0], gl_sum.list_batches[1] += rd_gl1_stats.list_batches[1];
    gl_sum.list_batches[2] += rd_gl1_stats.list_batches[2], gl_sum.binds += rd_gl1_stats.binds;
}

/* ---- the drawing thread: frame n drawn on core 1 while the game makes frame n + 1 ---- */

static int piped;
static void* draw_thread;
static void* pipe_lock;             /* has_work, reading, pipe_quit, work and the drawing's times */
static void* pipe_cond;
static int has_work, reading, pipe_quit;
static struct {
    RD_FRAME* f;
    int picture;            /* a picture made on the CPU (the test program's text) rather than the lists */
} work;
static RD_FRAME* frames[2];
static uint32_t* picture;
/* what the drawing reads but the game changes, as it was at the hand-off */
static uint32_t pal_copy[1024], pal_serial;
static int have_pal;
static RD_FOG fog_copy;
static RD_TEXTURE texs[NL_MAX_TEX];     /* a state's texture, at one place a texture whatever the frame */
static unsigned texs_frame[NL_MAX_TEX];
static uint32_t draw_us, swap_us;       /* the drawing's last frame, under pipe_lock */

static int draw_main(void* arg) {
    (void)arg;
    plat_video_take();      /* the device is this thread's while it draws */
    for (;;) {
        RD_FRAME* f;
        int pic;
        uint64_t t0, t1;
        x360_mark_draw = 1;
        plat_lock(pipe_lock);
        while (!has_work && !pipe_quit) {
            plat_cond_wait(pipe_cond, pipe_lock);
        }
        x360_mark_draw = 2;
        if (!has_work) {
            plat_unlock(pipe_lock);
            break;
        }
        f = work.f, pic = work.picture;
        has_work = 0;
        reading = 1;
        plat_unlock(pipe_lock);
        t0 = now_us();
        frame_begin();
        if (pic) {
            rd_gl1_show(picture);
        } else {
            rd_gl1_draw_frame(f, pal_copy, &fog_copy);
        }
        t1 = now_us();
        plat_lock(pipe_lock);
        if (!pic) {
            gl_stats_add();
        }
        draw_us = (uint32_t)(t1 - t0);
        reading = 0;
        plat_cond_wake_all(pipe_cond);
        plat_unlock(pipe_lock);
        x360_mark_draw = 3;
        plat_present();         /* at the next vertical blank: the drawing, and so the game, paced by it */
        x360_mark_draw = 4;
        plat_lock(pipe_lock);
        swap_us = (uint32_t)(now_us() - t1);
        plat_unlock(pipe_lock);
    }
    plat_video_give();
    return 0;
}

/* until the drawing has taken the last frame handed over and finished reading it */
static void pipe_idle(void) {
    if (!piped) {
        return;
    }
    plat_lock(pipe_lock);
    while (has_work || reading) {
        plat_cond_wait(pipe_cond, pipe_lock);
    }
    plat_unlock(pipe_lock);
}

static void pipe_start(void) {
    if (!gl_lists || (getenv("CVS2_PIPE") != NULL && atoi(getenv("CVS2_PIPE")) == 0)) {
        return;
    }
    pipe_lock = plat_lock_new();
    pipe_cond = plat_cond_new();
    frames[0] = rd_frame;
    frames[1] = calloc(1, sizeof *frames[1]);
    picture = malloc(RD_WIDTH * RD_HEIGHT * sizeof *picture);
    if (frames[1] == NULL || picture == NULL) {
        host_log("gl: no memory for the drawing thread's frames: drawn on the game's core");
        return;
    }
    plat_video_give();      /* the drawing thread takes the device */
    draw_thread = plat_thread_start(draw_main, NULL, 512 * 1024, 2, 1);
    if (draw_thread == NULL) {
        plat_video_take();
        host_log("gl: no drawing thread: drawn on the game's core");
        free(frames[1]);
        free(picture);
        frames[1] = NULL;
        return;
    }
    piped = 1;
    nl_tex_fresh = 1;       /* a texture's reload gets new memory: the drawing may still read the old */
    host_log("gl: drawn on core 1, a frame behind, while the game makes the next frame on core 0");
}

/* the drawing stopped, and this thread draws again (the stop screens) */
static void pipe_stop(void) {
    if (!piped) {
        return;
    }
    pipe_idle();
    plat_lock(pipe_lock);
    pipe_quit = 1;
    plat_cond_wake_all(pipe_cond);
    plat_unlock(pipe_lock);
    plat_thread_join(draw_thread);
    plat_video_take();
    piped = 0;
}

/* the frame's states' textures, the palette and the fog as they are now, for the drawing to read */
static void take(RD_FRAME* f, unsigned frame) {
    int i;
    for (i = 0; i < f->nstates; i++) {
        RD_STATE* st = &f->states[i];
        size_t k;
        if (st->tex == NULL) {
            continue;
        }
        k = (size_t)((const NL_TEX*)st->tex - nl_tex);
        if (k >= NL_MAX_TEX) {
            continue;
        }
        if (texs_frame[k] != frame) {
            texs[k] = nl_tex[k].tex;
            texs_frame[k] = frame;
        }
        st->tex = &texs[k];
    }
    if (!have_pal || pal_serial != rd_palette_serial) {
        memcpy(pal_copy, rd_palette, sizeof pal_copy);
        pal_serial = rd_palette_serial;
        have_pal = 1;
    }
    fog_copy = rd_fog;
}

/* the frame handed to the drawing once it has taken the last; the game fills the other one meanwhile */
static void hand(int pic) {
    RD_FRAME* f = rd_frame;
    uint64_t t0 = now_us();
    x360_mark_main = 31;
    pipe_idle();
    x360_mark_main = 32;
    span_add(T_WAIT, now_us() - t0);
    if (pic) {
        memcpy(picture, frame, RD_WIDTH * RD_HEIGHT * sizeof *picture);
    } else {
        take(f, presented);
    }
    plat_lock(pipe_lock);
    work.f = f, work.picture = pic;
    has_work = 1;
    span_add(T_DRAW, draw_us);
    span_add(T_SWAP, swap_us);
    plat_cond_wake_all(pipe_cond);
    plat_unlock(pipe_lock);
    rd_frame = f == frames[0] ? frames[1] : frames[0];
    memcpy(rd_frame->background, f->background, sizeof rd_frame->background);   /* it lasts from frame to frame */
    rd_begin_frame();
}

static void present(void) {
    uint64_t start = now_us(), drawn;
    frame_due = 0;
    presented++;
    if (piped) {
        if (nl_print_chars() > 0) {
            /* the arcade's test program's text (nlPrintf), drawn by rd_soft */
            rd_end_frame(frame, RD_WIDTH);
            nl_print_draw(frame, RD_WIDTH);
            hand(1);
        } else {
            hand(0);
        }
        return;
    }
    frame_begin();
    if (nl_print_chars() > 0) {
        /* the arcade's test program's text (nlPrintf): rd_soft's picture */
        rd_end_frame(frame, RD_WIDTH);
        nl_print_draw(frame, RD_WIDTH);
        rd_gl1_show(frame);
    } else {
        rd_gl1_end_frame();
        gl_stats_add();
    }
    rd_begin_frame();
    drawn = now_us();
    span_add(T_DRAW, drawn - start);
    plat_present();                 /* at the next vertical blank */
    span_add(T_SWAP, now_us() - drawn);
}

/* ---- the pads ---- */

/* the arcade's test button, after a jump to or from the test program ignored until it is let go */
static int test_release;

/* BACK alone is the coin, on its release; with Y it is the arcade's test button, with START held, the way out. The
   six buttons as the Dreamcast pad's: X Y LB for the punches, A B RB for the kicks (LT and RT too) */
static uint32_t pad_bits(int pad, int* coin, int* test) {
    static int back_used[4], back_was[4];
    uint32_t b = plat_pad_buttons(pad), stick = plat_pad_stick(pad), bits = 0;
    int lx = (int)(stick >> 16) - 32768, ly = (int)(stick & 0xFFFF) - 32768;
    int back = (b & PLAT_PAD_BACK) != 0;
    if (!(b & PLAT_PAD_THERE)) {
        back_was[pad] = back_used[pad] = 0;
        return 0;
    }
    if (back && (b & (PLAT_PAD_Y | PLAT_PAD_START))) {
        back_used[pad] = 1;
        if (b & PLAT_PAD_Y) {
            *test = 1;
        }
        b &= ~(uint32_t)PLAT_PAD_Y;
    }
    if (!back && back_was[pad]) {
        if (!back_used[pad]) {
            *coin = 1;
        }
        back_used[pad] = 0;
    }
    back_was[pad] = back;
    if (b & PLAT_PAD_UP || ly > 16000) bits |= JVS_UP;
    if (b & PLAT_PAD_DOWN || ly < -16000) bits |= JVS_DOWN;
    if (b & PLAT_PAD_LEFT || lx < -16000) bits |= JVS_LEFT;
    if (b & PLAT_PAD_RIGHT || lx > 16000) bits |= JVS_RIGHT;
    if (b & PLAT_PAD_X) bits |= JVS_B1;
    if (b & PLAT_PAD_Y) bits |= JVS_B2;
    if (b & (PLAT_PAD_LB | PLAT_PAD_LT)) bits |= JVS_B3;
    if (b & PLAT_PAD_A) bits |= JVS_B4;
    if (b & PLAT_PAD_B) bits |= JVS_B5;
    if (b & (PLAT_PAD_RB | PLAT_PAD_RT)) bits |= JVS_B6;
    if (b & PLAT_PAD_START && !back) bits |= JVS_START;
    return bits;
}

/* CVS2_PRESS=n:key,... (env.txt), as on the PC: player 1 holds the key for 5 frames from frame n (p2key: player 2);
   coin happens at n. For runs without a hand on the pad */
static uint32_t pressed(int side, int* coin) {
    static const struct {
        const char* name;
        uint32_t bit;
    } keys[] = {
        { "start", JVS_START }, { "up", JVS_UP }, { "down", JVS_DOWN }, { "left", JVS_LEFT }, { "right", JVS_RIGHT },
        { "b1", JVS_B1 }, { "b2", JVS_B2 }, { "b3", JVS_B3 }, { "b4", JVS_B4 }, { "b5", JVS_B5 }, { "b6", JVS_B6 },
    };
    const char* p = getenv("CVS2_PRESS");
    uint32_t bits = 0;
    while (p != NULL && *p != 0) {
        char name[16];
        unsigned at;
        size_t i;
        if (sscanf(p, "%u:%15[a-z0-9]", &at, name) == 2) {
            if (side == 0 && presented == at && strcmp(name, "coin") == 0) {
                *coin = 1;
            }
            if (presented >= at && presented < at + 5) {
                const char* key = side == 0 ? name : name[0] == 'p' && name[1] == '2' ? name + 2 : "";
                for (i = 0; i < sizeof keys / sizeof keys[0]; i++) {
                    if (strcmp(key, keys[i].name) == 0) {
                        bits |= keys[i].bit;
                    }
                }
            }
        }
        p = strchr(p, ',');
        p = p != NULL ? p + 1 : NULL;
    }
    return bits;
}

/* the Dreamcast's vibration pack (dc_shinobi.c), as the pad's two motors: power 1 to 7, 0 stops them */
void host_vibrate(int pad, int power) {
    unsigned speed = (unsigned)power * 65535u / 7u;
    plat_pad_rumble(pad, speed, speed / 2);
}

static void read_input(void) {
    int coin = 0, test = 0;
    memset(&input, 0, sizeof input);
    input.player[0] = pad_bits(0, &coin, &test) | pressed(0, &coin);
    input.player[1] = pad_bits(1, &coin, &test) | pressed(1, &coin);
    input.coin = coin;
    input.test = test;
    input_opposites(&input);
    if (test_release) {
        test_release = input.test;
        input.test = 0;
    }
}

/* the moves of the screens before the game: left, right, OK (A or START), back (B) */
enum { NAV_NONE, NAV_LEFT, NAV_RIGHT, NAV_OK, NAV_BACK };

static int nav_read(void) {
    static uint32_t was = ~0u;
    uint32_t now = plat_pad_buttons(0), pressed;
    pressed = was == ~0u ? 0 : now & ~was;      /* what was held as the screen opened is not a press */
    was = now;
    if (pressed & (PLAT_PAD_LEFT | PLAT_PAD_UP)) return NAV_LEFT;
    if (pressed & (PLAT_PAD_RIGHT | PLAT_PAD_DOWN)) return NAV_RIGHT;
    if (pressed & (PLAT_PAD_A | PLAT_PAD_START)) return NAV_OK;
    if (pressed & PLAT_PAD_B) return NAV_BACK;
    return NAV_NONE;
}

/* ---- the screens before the game: which version, what data is missing, why the game stops (as main_sdl.c's) ---- */

static int screen_font;

static void screen_plot(void* to, int x, int y, uint32_t rgb, int alpha) {
    uint32_t* p;
    (void)to;
    if (x < 0 || y < 0 || x >= RD_WIDTH || y >= RD_HEIGHT) {
        return;
    }
    p = &frame[y * RD_WIDTH + x];
    if (alpha < 255) {
        uint32_t out = 0;
        int k;
        for (k = 0; k < 24; k += 8) {
            int a = (int)(*p >> k & 255), b = (int)(rgb >> k & 255);
            out |= (uint32_t)(a + (b - a) * alpha / 255) << k;
        }
        rgb = out;
    }
    *p = 0xFF000000u | rgb;
}

static int screen_small;
#define SCREEN_SIZE (screen_small ? 11 : 16)
#define SCREEN_LINE (screen_small ? 14 : 22)

static int screen_text_width(const char* s) {
    return screen_font ? front_text_width(s, SCREEN_SIZE) : (int)strlen(s) * (screen_small ? 6 : 12);
}

static void screen_text(int x, int y, const char* s, uint32_t rgb) {
    char line[256], *c;
    snprintf(line, sizeof line, "%s", s);
    for (c = line; *c != 0; c++) {
        *c = *c == '\\' ? '/' : *c;     /* the game's font has a heart there */
    }
    if (screen_font) {
        front_text(screen_plot, NULL, x, y, line, rgb, SCREEN_SIZE, 0);
    } else {
        menu_text(frame, RD_WIDTH, RD_HEIGHT, x, y + 1, line, 0xFF000000u | rgb, screen_small ? 1 : 2);
    }
}

static void screen_centred(int y, const char* s, uint32_t rgb) {
    screen_text((RD_WIDTH - screen_text_width(s)) / 2, y, s, rgb);
}

static int screen_wrapped(int x, int y, int w, const char* text, uint32_t rgb, int draw) {
    char line[256];
    while (*text != 0) {
        int n = 0, fit = 0, space = 0;
        while (text[n] != 0 && text[n] != '\n' && n < (int)sizeof line - 1) {
            memcpy(line, text, (size_t)n + 1);
            line[n + 1] = 0;
            if (screen_text_width(line) > w) {
                break;
            }
            n++;
            fit = n;
            space = text[n - 1] == ' ' ? n : space;
        }
        if (text[n] != 0 && text[n] != '\n' && space > 0) {
            fit = space;
        }
        fit = fit > 0 ? fit : 1;
        snprintf(line, sizeof line, "%.*s", fit, text);
        if (draw) {
            screen_text(x, y, line, rgb);
        }
        y += SCREEN_LINE;
        text += fit;
        while (*text == ' ') {
            text++;
        }
        if (*text == '\n') {
            y += text[1] == '\n' ? SCREEN_LINE / 2 : 0;
            text += text[1] == '\n' ? 2 : 1;
        }
    }
    return y;
}

static int screen_back(const char* text, int below) {
    int y = 160, bottom = y, logo = 1, limit = RD_HEIGHT - 52 - below;
    front_background(screen_plot, NULL, 0, 0, RD_WIDTH, RD_HEIGHT, 0, 0);
    while (*text == '\n') {
        text++;
    }
    screen_small = 0;
    if (*text != 0 && (bottom = screen_wrapped(56, y, RD_WIDTH - 112, text, 0xFFFFFF, 0)) > limit) {
        logo = 0;
        bottom += 24 - y;
        y = 24;
        if (bottom > limit) {
            screen_small = 1;
            bottom = screen_wrapped(56, y, RD_WIDTH - 112, text, 0xFFFFFF, 0);
        }
    }
    if (logo) {
        front_logo(screen_plot, NULL, (RD_WIDTH - front_logo_width(120)) / 2, 14, 120);
    }
    if (*text == 0) {
        return y;
    }
    front_shade(screen_plot, NULL, 40, y - 10, RD_WIDTH - 80, bottom - y + 12);
    y = screen_wrapped(56, y, RD_WIDTH - 112, text, 0xFFFFFF, 1) + 2;
    screen_small = 0;
    return y;
}

static void screen_hint(const char* s) {
    int w = screen_text_width(s);
    front_shade(screen_plot, NULL, (RD_WIDTH - w) / 2 - 10, RD_HEIGHT - 42, w + 20, SCREEN_LINE + 8);
    screen_centred(RD_HEIGHT - 36, s, 0xC0C8D8);
}

static void screen_show(void) {
    if (gl_lists) {
        frame_begin();
        rd_gl1_show(frame);
        plat_present();
    } else {
        plat_sleep_ms(16);
    }
}

static void screen_start(void) {
    if (!screen_font) {
        screen_font = front_font_load();
    }
    set_scaling();
}

/* both versions found: which to play, 0 the arcade, 1 the Dreamcast, -1 to quit (start.c) */
int sdl_ask(const char* text) {
    static const char* const name[2] = { "ARCADE", "DREAMCAST" };
    static const char* const note[2] = { "NAOMI", "Japanese disc" };
    static const uint32_t diamond[2] = { FRONT_RED, FRONT_BLUE };
    enum { BOX_W = 240, BOX_H = 64, GAP = 32, BOX_X = (RD_WIDTH - 2 * BOX_W - GAP) / 2 };
    int chosen = 0;
    (void)text;
    screen_start();
    for (;;) {
        int i, nav, y = screen_back("Both versions' data is here. Which do you want to play? cvs2.cfg keeps the choice "
                                    "(mode =).", 100), box_y = y + 18;
        for (i = 0; i < 2; i++) {
            int x = BOX_X + i * (BOX_W + GAP), on = i == chosen;
            front_box(screen_plot, NULL, x, box_y, BOX_W, BOX_H, 0, on ? FRONT_YELLOW : 0x484058, 3);
            front_diamond(screen_plot, NULL, x + 26, box_y + BOX_H / 2, 12, diamond[i]);
            screen_text(x + 50, box_y + 10, name[i], on ? FRONT_YELLOW : 0x8088A0);
            screen_text(x + 50, box_y + 36, note[i], on ? 0xFFFFFF : 0x8088A0);
        }
        screen_hint("A: PLAY      B: QUIT");
        screen_show();
        nav = nav_read();
        if (nav == NAV_LEFT || nav == NAV_RIGHT) {
            chosen = nav == NAV_LEFT ? 0 : 1;
        } else if (nav == NAV_OK) {
            return chosen;
        } else if (nav == NAV_BACK) {
            return -1;
        }
    }
}

/* why the game stops, until a button */
void sdl_stop(const char* text) {
    host_log("%s", text);
    pipe_stop();
    screen_start();
    for (;;) {
        screen_back(text, 0);
        screen_hint("PRESS A TO QUIT");
        screen_show();
        if (nav_read() != NAV_NONE) {
            return;
        }
    }
}

/* what data is missing, until A finds it (1) or B quits (0) */
static int missing_screen(int argc, char** argv) {
    if (pick_message()[0] == 0) {
        return 0;
    }
    screen_start();
    for (;;) {
        int nav;
        screen_back(pick_message(), 0);
        screen_hint("A: LOOK AGAIN      B: QUIT");
        screen_show();
        nav = nav_read();
        if (nav == NAV_BACK) {
            return 0;
        }
        if (nav == NAV_OK) {
            if (pick_game(argc, argv)) {
                return 1;
            }
            if (pick_message()[0] == 0) {
                return 0;
            }
        }
    }
}

void* host_try_malloc(size_t bytes) {
    return malloc(bytes);
}

void* host_try_calloc(size_t n, size_t size) {
    return calloc(n, size);
}

void host_out_of_memory(const char* what, size_t bytes) {
    char text[200];
    snprintf(text, sizeof text, "Out of memory: %s of %lu bytes failed.", what, (unsigned long)bytes);
    host_log("stopped: %s", text);
    sdl_save_flush();
    sdl_stop(text);
    plat_exit();
}

static void not_started(void) {
    if (pick_why() != PICK_BAD_DISC) {
        sdl_stop("The game could not start: cvs2.log, beside default.xex, says why.");
    }
}

/* called by the native layer's main (x360_plat.cpp) once the game's RAM is reserved */
int cvs2_main(void) {
    static char arg0[] = "default.xex";
    static char* argv[] = { arg0, NULL };
    int argc = 1;
    long frames_left;
    int quit = 0;
    uint64_t frame_start = 0;
    x360_start();       /* the log, env.txt's switches */
    host_crumb = crumb;
    plat_thread_start(watch_main, NULL, 64 * 1024, 5, 0);
    frames_left = getenv("CVS2_FRAMES") ? atol(getenv("CVS2_FRAMES")) : -1;
    if (getenv("CVS2_STATS") != NULL) {
        stat_every = (unsigned)atoi(getenv("CVS2_STATS"));
    }
    if (!naomi_map_ram()) {
        host_log("the game's main RAM is not where it can be used");
        plat_log_flush();
        return 1;
    }
    host_divzero_install();
    if (!video_init()) {
        plat_log_flush();
        return 1;
    }
    if (!pick_game(argc, argv) && !missing_screen(argc, argv)) {
        return 0;
    }
    rd_quality(config_get("render"));
    nl_tex_later = gl_lists;        /* rd_gl1 uploads a texture at its first draw */
    set_scaling();
    x360_audio_open();
    pipe_start();
    host_keep_start();
    rd_begin_frame();
    if (!start_game()) {
        not_started();
        return 1;
    }
    while (!quit) {
        uint64_t start, ran, sounded;
        loops++;
        x360_mark_main = 1;
        quit |= x360_quit_held();     /* BACK + START held */
        read_input();
        start = now_us();
        x360_mark_main = 2;
        naomi_run_frame();
        x360_mark_main = 3;
        ran = now_us();
        span_add(T_GAME, ran - start);
        if (frame_due) {
            present();
        }
        sounded = now_us();
        x360_mark_main = 4;
        x360_audio_frame();
        x360_mark_main = 5;
        span_add(T_SOUND, now_us() - sounded);
        /* the arcade's test program, or the game again after it: the host's layers and the programs as they started */
        if (naomi_jump() != NULL) {
            const HOST_PROGRAM* next = naomi_jump();
            host_log("frame %u: %s", presented, next->test ? "the test program" : "the game again");
            sdl_save_flush();
            x360_audio_idle();
            pipe_idle();        /* the drawing reads nothing of the layers the restart puts back */
            host_restart();
            set_scaling();
            rd_quality(config_get("render"));
            rd_begin_frame();
            host_keep_program(next);
            if (!naomi_init(next, game_path())) {
                not_started();
                break;
            }
            test_release = 1;
            frame_start = 0;
        }
        if (frame_start != 0) {
            span_add(T_FRAME, start - frame_start);
        }
        frame_start = start;
        stats_frame();
        if (frames_left > 0 && --frames_left == 0) {
            quit = 1;
        }
    }
    host_vibrate(0, 0);
    host_vibrate(1, 0);
    pipe_stop();
    sdl_save_flush();
    x360_audio_close();
    snd_close();
    host_stub_report();
    plat_log_flush();
    return 0;
}
