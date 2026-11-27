/*
 * vita_audio.c  The Vita's sound: each frame's sound made on core 2 while the game makes the next frame (as on the 3DS
 * and the MiSTer), and played from a ring through sceAudioOut's BGM port at 44.1 kHz by a thread of its own.
 *
 * While the game stalls (a load), the maker makes frames between the game's (snd_frame_extra, the ADX music in them
 * too, from what the disc's reader has read ahead), whenever the ring runs low, the game is in no sound call and has
 * been away longer than its frames take: the music goes on through a load, as on the board, whose sound chip ran by
 * itself. A sound call from the game first waits for the frame being made, and the calls it makes at a frame's start are
 * kept and run after that frame, in their order (snd_set_sync, snd_set_defer, snd_set_calls).
 *
 * Each frame's samples are stretched by up to 0.5% to keep about three frames in the ring; where it runs dry anyway,
 * the output fades the last sample down to silence and the next frame back up from it, so neither end clicks.
 */

#include <stdlib.h>
#include <string.h>

#include <psp2/audioout.h>
#include <psp2/kernel/cpu.h>
#include <psp2/kernel/error.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>

#include "naomi_host.h"
#include "snd.h"
#include "vita_sync.h"

#define CHANNELS 2
#define GRAIN 256                   /* samples a sceAudioOutOutput: 5.8 ms */
#define RING 16384                  /* samples the ring holds: 370 ms */
#define TARGET 3.0                  /* frames kept in the ring */
#define FRAME_SAMPLES (SND_RATE / 59.94)
#define FADE 128                    /* samples to silence where the ring runs dry, and back after */
#define FILL_WAIT_US 4000           /* how often the idle maker looks at the ring */

static int on;

/* ---- the ring and its output thread ---- */

static int16_t ring[RING * CHANNELS];
static volatile uint32_t head, tail;   /* samples put (the maker's), samples played (the output's) */
static volatile int faded;          /* the output ran dry and faded out: the next frame fades in */
static int port = -1;
static SceUID out_thread = -1;
static volatile int out_quit;
static unsigned dry, dropped, played, extras;

static uint32_t queued(void) {
    return __atomic_load_n(&head, __ATOMIC_ACQUIRE) - __atomic_load_n(&tail, __ATOMIC_ACQUIRE);
}

static double queued_frames(void) {
    return queued() / FRAME_SAMPLES;
}

static int out_main(SceSize args, void* argp) {
    static int16_t block[2][GRAIN * CHANNELS];
    int16_t last[CHANNELS] = { 0, 0 };
    int k = 0;
    (void)args, (void)argp;
    while (!out_quit) {
        int16_t* b = block[k];
        uint32_t have = queued(), n = have < GRAIN ? have : GRAIN, i, t = tail;
        int c;
        for (i = 0; i < n; i++) {
            uint32_t at = (t + i) % RING;
            b[i * CHANNELS] = ring[at * CHANNELS];
            b[i * CHANNELS + 1] = ring[at * CHANNELS + 1];
        }
        if (n > 0) {
            last[0] = b[(n - 1) * CHANNELS], last[1] = b[(n - 1) * CHANNELS + 1];
        }
        __atomic_store_n(&tail, t + n, __ATOMIC_RELEASE);
        if (n < GRAIN) {
            /* dry: the last sample brought down to silence, then silence */
            for (i = n; i < GRAIN; i++) {
                uint32_t f = i - n;
                for (c = 0; c < CHANNELS; c++) {
                    b[i * CHANNELS + c] = f < FADE ? (int16_t)(last[c] * (int)(FADE - 1 - f) / FADE) : 0;
                }
            }
            if (last[0] != 0 || last[1] != 0 || n > 0) {
                if (played > 120) {
                    dry++;
                }
                faded = 1;
            }
            last[0] = last[1] = 0;
        }
        sceAudioOutOutput(port, b);     /* waits for the one before to have played */
        k ^= 1;
    }
    return 0;
}

/* ---- a frame's samples into the ring, stretched to keep it at TARGET ---- */

static double pos;                  /* in input samples */
static int16_t in_last[CHANNELS];
static double level = -1;

static void put(const int16_t* in, int n) {
    static int16_t out[CHANNELS * 4096];
    double frames = queued_frames(), stretch, step;
    int o = 0, i, c, fade_in = faded;
    if (n <= 0) {
        return;
    }
    if (frames > 4 * TARGET) {
        level = TARGET;
        dropped++;
        return;             /* far too far ahead: this one is dropped */
    }
    level = level < 0 || fade_in ? frames : level + (frames - level) * 0.05;
    stretch = (TARGET - level) * 0.0025;
    stretch = stretch > 0.005 ? 0.005 : stretch < -0.005 ? -0.005 : stretch;
    step = 1.0 / (1.0 + stretch);
    while (o < 4096) {
        double f;
        int16_t a[CHANNELS], b[CHANNELS];
        i = (int)pos;
        f = pos - i;
        if (i >= n) {
            break;
        }
        for (c = 0; c < CHANNELS; c++) {
            a[c] = i == 0 ? in_last[c] : in[(i - 1) * CHANNELS + c];
            b[c] = in[i * CHANNELS + c];
            out[o * CHANNELS + c] = (int16_t)(a[c] + (b[c] - a[c]) * f);
        }
        o++;
        pos += step;
    }
    pos -= n;
    in_last[0] = in[(n - 1) * CHANNELS], in_last[1] = in[(n - 1) * CHANNELS + 1];
    if (fade_in) {
        faded = 0;
        for (i = 0; i < FADE && i < o; i++) {
            for (c = 0; c < CHANNELS; c++) {
                out[i * CHANNELS + c] = (int16_t)(out[i * CHANNELS + c] * i / FADE);
            }
        }
    }
    if ((uint32_t)o > RING - queued()) {
        o = (int)(RING - queued());
    }
    {
        uint32_t h = head;
        for (i = 0; i < o; i++) {
            uint32_t at = (h + (uint32_t)i) % RING;
            ring[at * CHANNELS] = out[i * CHANNELS];
            ring[at * CHANNELS + 1] = out[i * CHANNELS + 1];
        }
        __atomic_store_n(&head, h + (uint32_t)o, __ATOMIC_RELEASE);
    }
    played++;
}

/* ---- the maker ---- */

static int threaded;
static SceUID maker_tid = -1;
static SceUID go_sema = -1;
static VITA_SYNC sync_;             /* busy, between_busy, held, calls, pending; signalled when a frame is made */
static int busy;                    /* a frame being made (the game's, or one between) */
static int between_busy;            /* one between being made: it reads the ADX player, which the game's calls change */
static int held = 1;                /* no frame between the game's: from its frame's end to the next go */
static int calls;                   /* the game's sound calls under way */
static volatile int quit;
static struct {
    SND_WORK work;
    int a, b;
} pending[32];                      /* the game's calls while a frame is being made, run after it */
static int pending_n;
static uint64_t go_at;              /* when the game's last frame was handed over */
static float game_us = SND_FRAME_US;    /* the game's own time a frame, smoothed */
static volatile uint32_t make_us;   /* the last frame's making */
static uint32_t wait_us;            /* the game's waits for the maker, since the last report */

static uint64_t now_us(void) {
    return sceKernelGetProcessTimeWide();
}

static int on_maker(void) {
    return threaded && sceKernelGetThreadId() == maker_tid;
}

static void make(void) {
    const int16_t* s;
    uint64_t t0 = now_us();
    int n = snd_frame(&s);
    make_us = (uint32_t)(now_us() - t0);
    put(s, n);
}

static void make_extra(void) {
    const int16_t* s;
    int n = snd_frame_extra(&s);
    if (n > 0) {
        put(s, n);
        extras++;
    }
}

/* waits for the game's frame; meanwhile, while the game is in no sound call and late, a frame between whenever the
   ring runs low. 1: one is to be made */
static int wait_go(void) {
    for (;;) {
        SceUInt t = FILL_WAIT_US;
        int r = sceKernelWaitSema(go_sema, 1, &t), take;
        if (r >= 0 || quit) {
            return 0;
        }
        vita_lock(&sync_);
        take = !held && calls == 0 && !busy && queued_frames() < 1.5 && (float)(now_us() - go_at) > game_us * 1.25f;
        if (take) {
            busy = between_busy = 1;
        }
        vita_unlock(&sync_);
        if (take) {
            return 1;
        }
    }
}

static int maker_main(SceSize args, void* argp) {
    int i;
    (void)args, (void)argp;
    for (;;) {
        int between = wait_go();
        if (quit) {
            break;
        }
        if (between) {
            make_extra();
        } else {
            make();
        }
        vita_lock(&sync_);
        for (i = 0; i < pending_n; i++) {
            vita_unlock(&sync_);
            pending[i].work(pending[i].a, pending[i].b);
            vita_lock(&sync_);
        }
        pending_n = 0;
        busy = between_busy = 0;
        vita_wake_all(&sync_);
        vita_unlock(&sync_);
    }
    return 0;
}

/* the frame being made finished (not from the maker's own calls) */
static void wait_done(void) {
    if (!threaded || on_maker()) {
        return;
    }
    vita_lock(&sync_);
    if (busy) {
        uint64_t t0 = now_us();
        while (busy) {
            vita_wait(&sync_);
        }
        wait_us += (uint32_t)(now_us() - t0);
    }
    vita_unlock(&sync_);
}

/* none between the game's frames from now to the next go */
static void hold(void) {
    vita_lock(&sync_);
    held = 1;
    vita_unlock(&sync_);
}

/* a sound call (or the ADX player's) begun: no frame between starts now, and one under way is waited for */
static void call_begin(void) {
    if (threaded && !on_maker()) {
        vita_lock(&sync_);
        calls++;
        while (between_busy) {
            vita_wait(&sync_);
        }
        vita_unlock(&sync_);
    }
}

static void call_end(void) {
    if (threaded && !on_maker()) {
        vita_lock(&sync_);
        calls--;
        vita_unlock(&sync_);
    }
}

/* the ADX player's calls from the game (dc_adx.c's FILL_LOCK) */
void host_snd_hold(int hold_on) {
    if (hold_on) {
        call_begin();
    } else {
        call_end();
    }
}

static int defer(SND_WORK work, int a, int b) {
    int taken = 0;
    vita_lock(&sync_);
    if (busy && pending_n < 32 && !on_maker()) {
        pending[pending_n].work = work;
        pending[pending_n].a = a;
        pending[pending_n].b = b;
        pending_n++;
        taken = 1;
    }
    vita_unlock(&sync_);
    return taken;
}

/* a frame's sound as long as the frame took, up to two, while the game runs under 60 fps: the music keeps its time and
   the ring doesn't run dry (as on the MiSTer) */
static void frame_length(void) {
    static uint64_t last;
    static int64_t owed;
    static uint32_t more;
    uint64_t now = now_us();
    int64_t room = SND_FRAME_US;
    if (last != 0) {
        double cost = (double)make_us / (SND_FRAME_US + more);
        if (cost > 0) {
            room = (int64_t)(0.7 * (double)(now - last) / cost) - SND_FRAME_US;
        }
        owed += (int64_t)(now - last) - (SND_FRAME_US + more);
        owed = owed < -(int64_t)SND_FRAME_US ? -(int64_t)SND_FRAME_US : owed > 4 * SND_FRAME_US ? 4 * SND_FRAME_US : owed;
        if (level > TARGET + 1.5 && owed > 0) {
            owed = 0;
        }
        game_us += ((float)(now - last) - game_us) * 0.1f;
    }
    last = now;
    room = room < 0 ? 0 : room < SND_FRAME_US ? room : SND_FRAME_US;
    more = owed <= 0 ? 0 : owed < room ? (uint32_t)owed : (uint32_t)room;
    snd_set_frame_us(SND_FRAME_US + more);
}

static void report(void) {
    static unsigned frames;
    if (++frames % 600 != 0) {
        return;
    }
    host_log("audio: making %.2f ms a frame, the game waited %.2f ms a frame; ring %.1f frames; %u extra frames, %u ran "
             "dry, %u dropped", make_us / 1000.0, wait_us / 1000.0 / 600, queued_frames(), extras, dry, dropped);
    wait_us = 0;
}

/* ---- the front end's ---- */

void vita_audio_open(void) {
    int vol[2] = { SCE_AUDIO_OUT_MAX_VOL, SCE_AUDIO_OUT_MAX_VOL };
    if (!snd_enabled()) {
        return;
    }
    port = sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_BGM, GRAIN, SND_RATE, SCE_AUDIO_OUT_MODE_STEREO);
    if (port < 0) {
        host_log("audio: sceAudioOutOpenPort failed (%08x)", (unsigned)port);
        return;
    }
    sceAudioOutSetVolume(port, SCE_AUDIO_VOLUME_FLAG_L_CH | SCE_AUDIO_VOLUME_FLAG_R_CH, vol);
    /* the output above everything else the game runs, on core 2 with the maker */
    out_thread = sceKernelCreateThread("cvs2 sound out", out_main, 64, 0x4000, 0, SCE_KERNEL_CPU_MASK_USER_2, NULL);
    if (out_thread < 0 || sceKernelStartThread(out_thread, 0, NULL) < 0) {
        host_log("audio: no output thread (%08x)", (unsigned)out_thread);
        sceAudioOutReleasePort(port);
        port = -1;
        return;
    }
    on = 1;
    go_sema = sceKernelCreateSema("cvs2 sound go", 0, 0, 1, NULL);
    if ((getenv("CVS2_SNDTHREAD") == NULL || atoi(getenv("CVS2_SNDTHREAD")) != 0) &&
        vita_sync_init(&sync_, "cvs2 sound")) {
        maker_tid = sceKernelCreateThread("cvs2 sound", maker_main, 0x10000100 - 8, 0x10000, 0,
                                          SCE_KERNEL_CPU_MASK_USER_2, NULL);
        threaded = go_sema >= 0 && maker_tid >= 0 && sceKernelStartThread(maker_tid, 0, NULL) >= 0;
    }
    host_log("audio: sceAudioOut at %d Hz, the sound made %s", SND_RATE,
             threaded ? "on core 2, with frames between the game's while it stalls" : "on the game's thread");
}

void vita_audio_frame(void) {
    if (!on) {
        return;
    }
    frame_length();
    if (!threaded) {
        snd_prepare();
        make();
        report();
        return;
    }
    hold();
    wait_done();
    snd_prepare();
    report();
    snd_set_sync(wait_done);    /* again after a restart, which puts the sound's state back */
    snd_set_defer(defer);
    snd_set_calls(call_begin, call_end);
    vita_lock(&sync_);
    held = 0;
    busy = 1;
    go_at = now_us();
    vita_unlock(&sync_);
    sceKernelSignalSema(go_sema, 1);
}

/* the maker idle, and none between the game's frames until the next: before a restart or a switch */
void vita_audio_idle(void) {
    if (threaded) {
        hold();
        wait_done();
    }
}

void vita_audio_close(void) {
    if (!on) {
        return;
    }
    if (threaded) {
        vita_audio_idle();
        quit = 1;
        sceKernelSignalSema(go_sema, 1);
        sceKernelWaitThreadEnd(maker_tid, NULL, NULL);
        sceKernelDeleteThread(maker_tid);
        threaded = 0;
        snd_set_sync(NULL);
        snd_set_defer(NULL);
        snd_set_calls(NULL, NULL);
    }
    out_quit = 1;
    sceKernelWaitThreadEnd(out_thread, NULL, NULL);
    sceKernelDeleteThread(out_thread);
    sceAudioOutReleasePort(port);
    host_log("audio: %u frames played, %u extra, %u ran dry, %u dropped", played, extras, dry, dropped);
    on = 0;
}
