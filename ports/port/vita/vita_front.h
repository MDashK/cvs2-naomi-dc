/*
 * vita_front.h  The PS Vita's part of the SDL2 front end (port/sdl): the game's folder, the screen, the clocks and
 * the log (vita_sys.c)
 */

#ifndef VITA_FRONT_H
#define VITA_FRONT_H

/* everything the game reads and writes: cvs2.cfg, env.txt, roms/cvs2, disc, the saves and cvs2.log (app0: is
   read-only) */
#define VITA_DATA_DIR "ux0:data/cvs2/"

#define VITA_SCREEN_W 960
#define VITA_SCREEN_H 544

/* first thing in main(): the data folder made, the log opened (stderr), env.txt's switches set, the clocks raised */
void vita_start(void);
/* each frame: 1 once SELECT and START have been held together for two seconds; keeps the Vita from sleeping */
int vita_quit_held(void);

#endif
