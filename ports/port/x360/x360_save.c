/*
 * x360_save.c  The game's saves written by a thread of their own: port/sdl/sdl_save.c, its SDL calls the native
 * layer's (x360_plat.h)
 */

#include "x360_plat.h"

#define SDL_FRONT_H     /* sdl_save.c's SDL header, not wanted here */
typedef void SDL_Mutex;
typedef void SDL_Condition;
typedef void SDL_Thread;
#define SDL_CreateMutex() plat_lock_new()
#define SDL_CreateCondition() plat_cond_new()
#define SDL_LockMutex(m) plat_lock(m)
#define SDL_UnlockMutex(m) plat_unlock(m)
#define SDL_WaitCondition(c, m) plat_cond_wait(c, m)
#define SDL_SignalCondition(c) plat_cond_wake_all(c)
/* the writer on hardware thread 5, beside the sound's output */
#define SDL_CreateThread(fn, name, arg) plat_thread_start(fn, arg, 64 * 1024, 5, 0)
#define SDL_WaitThread(t, status) plat_thread_join(t)

#include "../sdl/sdl_save.c"
