/*
 * x360_plat.h  The Xbox 360's native layer (port/x360/msbuild: x360_plat.cpp, gl_d3d9.cpp, x360_libc.cpp), as the
 * little-endian world calls it
 *
 * Everything the port compiles with CMake is the little-endian world (tools/x360/cc_le.py): its memory keeps the
 * SH-4's byte order. The native layer is ordinary big-endian code (the XDK, D3D9, XAudio2, XInput). Between the two
 * only values pass, and pointers to memory the other side reads as bytes or as it says here: no structure is filled
 * by one for the other. Handles (threads, locks, fibers) are opaque.
 */

#ifndef X360_PLAT_H
#define X360_PLAT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- time ---- */
uint64_t plat_time_us(void);                /* a steady clock */
void plat_sleep_ms(unsigned ms);

/* ---- threads: the 360's six hardware threads (two on each of three cores), 0 to 5 ---- */
void* plat_thread_start(int (*fn)(void*), void* arg, unsigned stack, int hw_thread, int priority);
void plat_thread_join(void* thread);        /* waits for it to end, and frees it */
uint32_t plat_thread_id(void);              /* the caller's */
void plat_thread_hw(int hw_thread);         /* the caller onto that hardware thread */
void* plat_lock_new(void);
void plat_lock(void* lock);
void plat_unlock(void* lock);
void* plat_cond_new(void);
void plat_cond_wait(void* cond, void* lock);    /* the lock held: let go until woken, then held again */
void plat_cond_wake_all(void* cond);
void* plat_sema_new(int count);
int plat_sema_wait(void* sema, uint32_t timeout_us);   /* 1 taken, 0 the time ran out (~0u: no limit) */
void plat_sema_post(void* sema);

/* ---- fibers (port/x360/coro_x360.c) ---- */
void* plat_fiber_self(void);                /* the first call makes the calling thread a fiber */
void* plat_fiber_new(unsigned stack, void (*fn)(void*), void* arg);
void plat_fiber_delete(void* fiber);
void plat_fiber_switch(void* fiber);

/* ---- the picture: the GL subset rd_gl1 draws with, over D3D9 (gl_d3d9.cpp) ---- */
int plat_video_open(void);                  /* 1 when the device is up */
int plat_screen_w(void);
int plat_screen_h(void);
void* plat_gl_proc(const char* name);       /* rd_gl1_init's lookup: "glBindTexture" ... */
void plat_present(void);                    /* the frame shown at the next vertical blank */
void plat_video_give(void);                 /* the device let go of by the thread that has it ... */
void plat_video_take(void);                 /* ... and taken by the one that will draw */

/* ---- the pads (XInput): XINPUT_GAMEPAD's buttons, the triggers as bits, and whether it is there ---- */
#define PLAT_PAD_UP 0x0001
#define PLAT_PAD_DOWN 0x0002
#define PLAT_PAD_LEFT 0x0004
#define PLAT_PAD_RIGHT 0x0008
#define PLAT_PAD_START 0x0010
#define PLAT_PAD_BACK 0x0020
#define PLAT_PAD_LTHUMB 0x0040
#define PLAT_PAD_RTHUMB 0x0080
#define PLAT_PAD_LB 0x0100
#define PLAT_PAD_RB 0x0200
#define PLAT_PAD_GUIDE 0x0400
#define PLAT_PAD_A 0x1000
#define PLAT_PAD_B 0x2000
#define PLAT_PAD_X 0x4000
#define PLAT_PAD_Y 0x8000
#define PLAT_PAD_LT 0x10000                 /* the left trigger past a third */
#define PLAT_PAD_RT 0x20000
#define PLAT_PAD_THERE 0x80000000u
uint32_t plat_pad_buttons(int pad);         /* 0 to 3 */
uint32_t plat_pad_stick(int pad);           /* the left stick: x + 32768 in the high half, y + 32768 (up +) low */
void plat_pad_rumble(int pad, unsigned low, unsigned high);    /* the motors' speeds, 0 to 65535 */

/* ---- the sound (XAudio2): 16-bit stereo, the samples little-endian as the world keeps them ---- */
int plat_audio_open(unsigned rate, unsigned grain);    /* grain: frames a write */
void plat_audio_write(const int16_t* samples);         /* one grain; waits for the one before it to have played */
void plat_audio_close(void);

/* ---- the rest ---- */
uint32_t plat_free_kb(void);                /* the title's memory left */
void plat_exit(void);                       /* back to the dashboard (or the launcher that started it) */
void plat_log_flush(void);

#ifdef __cplusplus
}
#endif

#endif
