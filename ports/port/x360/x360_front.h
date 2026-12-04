/*
 * x360_front.h  The Xbox 360's front end (port/x360): its folder, its screen, and main_x360.c's screens before the
 * game, as start.c calls them
 */

#ifndef X360_FRONT_H
#define X360_FRONT_H

/* everything the game reads and writes, beside default.xex: disc (the Japanese disc's files, loose), cvs2.cfg,
   env.txt, the saves and cvs2.log. The port's paths say /, which the native layer turns into the 360's \ */
#define X360_DATA_DIR "game:\\"

/* first thing in cvs2_main(): the log opened, env.txt's switches set */
void x360_start(void);
/* each frame: 1 once BACK and START have been held together for two seconds */
int x360_quit_held(void);

/* main_x360.c's screens: which version to play (0 the arcade, 1 the Dreamcast, -1 quit), and why the game stops,
   until a button */
int sdl_ask(const char* text);
void sdl_stop(const char* text);

#endif
