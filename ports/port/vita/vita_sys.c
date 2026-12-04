/*
 * vita_sys.c  What the PS Vita needs around the SDL2 front end: the game's main RAM, the heap, the data folder, the
 * log, env.txt, the CPU's clock, and a way out
 *
 * The game keeps its buffers at fixed addresses in its 32 MB of main RAM. A Vita program can't map memory at an address
 * of its own choosing, so the RAM is a section of the eboot's data segment (ram.ld.in), and the build writes every
 * address in it as host_vita_ram plus an offset (CVS2_RAM_SYMBOL, port/tools/gen_host.py --ram-symbol): the loader's
 * relocations put them where it put the section.
 */

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <psp2/ctrl.h>
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/power.h>

#include "naomi_host.h"
#include "vita_front.h"

/* the board's main RAM (NAOMI_RAM_BASE), host_vita_ram, is the linker's section .cvs2ram (port/vita/ram.ld.in), with
   the names the programs keep in it: outside the host's span, so a restart leaves it to the board to clear */

/* newlib's heap, from the game's budget beside the eboot's own ~55 MB (its code, the programs' .bss and the 32 MB of
   RAM): the ROM cache (48 MB, naomi_gd.c), the sound's RAM, the textures, the disc's buffers and the renderer's. 224 MB
   was more than the budget: newlib's heap then failed whole, every malloc gave NULL (and setenv crashed); 160 MB left
   too little beside vitaGL for the shader compiler, which vitaGL loads again when a new shader is needed */
int _newlib_heap_size_user = 128 * 1024 * 1024;
/* the game's coroutine has its own stack; the main thread's runs the front end, the board and the drawing */
unsigned int sceUserMainThreadStackSize = 1024 * 1024;

/* NAME=value lines from env.txt: the switches the other ports take from the environment (CVS2_STATS=600, say) */
static void read_env(void) {
    char line[512];
    FILE* f = fopen(VITA_DATA_DIR "env.txt", "r");
    while (f != NULL && fgets(line, sizeof line, f) != NULL) {
        char* eq = strchr(line, '=');
        char* end = line + strlen(line);
        while (end > line && (end[-1] == '\n' || end[-1] == '\r' || end[-1] == ' ')) {
            *--end = 0;
        }
        if (line[0] == '#' || eq == NULL || eq == line) {
            continue;
        }
        *eq = 0;
        setenv(line, eq + 1, 1);
        host_log("env.txt: %s=%s", line, eq + 1);
    }
    if (f != NULL) {
        fclose(f);
    }
}

/* the switches set by default unless env.txt says otherwise, as on the MiSTer: the sound CPU's driver as C and the
   mixer's 32x16 multiplies (the same samples), and the Dreamcast's files read ahead on the disc's reader (dc_gd.c) */
static void set_defaults(void) {
    static const char* const on[][2] = { { "CVS2_SNDNATIVE", "3" }, { "CVS2_MIXSIMD", "2" },   { "CVS2_GD_AHEAD", "1" },
                                         { "CVS2_GD_NEXT", "1" },     { "CVS2_GD_KEEP", "1" }, { "CVS2_GD_PROGS", "1" },
                                         { "CVS2_GD_TEAM", "1" } };
    size_t i;
    for (i = 0; i < sizeof on / sizeof *on; i++) {
        if (getenv(on[i][0]) == NULL) {
            setenv(on[i][0], on[i][1], 0);
        }
    }
}

/* the CPU's clock: 444 MHz unless env.txt's CVS2_CLOCK says 333 (the Vita's own) */
static void set_clocks(void) {
    const char* c = getenv("CVS2_CLOCK");
    int mhz = c != NULL && atoi(c) > 0 ? atoi(c) : 444;
    scePowerSetArmClockFrequency(mhz);
    scePowerSetBusClockFrequency(222);
    scePowerSetGpuClockFrequency(222);
    scePowerSetGpuXbarClockFrequency(166);
    host_log("clock: CPU %d MHz, bus %d, GPU %d", scePowerGetArmClockFrequency(), scePowerGetBusClockFrequency(),
             scePowerGetGpuClockFrequency());
}

/* cvs2.log, written a line at a time with sceIo from whichever thread logs, so a crash loses nothing said before it */
static SceUID log_fd = -1, log_lock = -1;

int vita_log_line(const char* fmt, va_list ap) {
    char line[1024];
    int n;
    if (log_fd < 0) {
        return 0;
    }
    n = vsnprintf(line, sizeof line - 1, fmt, ap);
    if (n < 0) {
        return 1;
    }
    n = n < (int)sizeof line - 2 ? n : (int)sizeof line - 2;
    line[n++] = '\n';
    if (log_lock >= 0) {
        sceKernelLockMutex(log_lock, 1, NULL);
    }
    sceIoWrite(log_fd, line, (SceSize)n);
    if (log_lock >= 0) {
        sceKernelUnlockMutex(log_lock, 1);
    }
    return 1;
}

/* a guard: setenv walks environ unchecked (and leaves it NULL after a realloc that failed) */
extern char** environ;
static char* no_environment[1] = { NULL };

/* boot.txt, written with sceIo alone before anything needs the heap: the memory the system has left for the game and
   whether newlib's heap works, for a start that stops before cvs2.log can be written */
static void boot_report(void) {
    char text[512];
    SceKernelFreeMemorySizeInfo info;
    void *small, *big;
    int n, fd;
    memset(&info, 0, sizeof info);
    info.size = sizeof info;
    sceKernelGetFreeMemorySize(&info);
    small = malloc(1 << 20);
    big = malloc(64 << 20);
    n = snprintf(text, sizeof text,
                 "free memory: user %d KB, cdram %d KB, phycont %d KB\n"
                 "heap %d MB: 1 MB malloc %s, 64 MB malloc %s\n"
                 "main RAM at %p\n",
                 info.size_user >> 10, info.size_cdram >> 10, info.size_phycont >> 10, _newlib_heap_size_user >> 20,
                 small != NULL ? "ok" : "FAILED", big != NULL ? "ok" : "FAILED", (void*)host_vita_ram);
    free(big);
    free(small);
    fd = sceIoOpen(VITA_DATA_DIR "boot.txt", SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0666);
    if (fd >= 0) {
        sceIoWrite(fd, text, n > 0 && n < (int)sizeof text ? (SceSize)n : 0);
        sceIoClose(fd);
    }
}

#ifndef CVS2_VITA_TITLEID
#define CVS2_VITA_TITLEID "CVSK00002"
#endif
#define PATCH_DIR "ux0:patch/" CVS2_VITA_TITLEID

/* the LiveArea's update history: the system reads it from ux0:patch/TITLEID/sce_sys/changeinfo/changeinfo.xml, which
   installing a VPK does not write (it leaves the VPK's copy in ux0:app), so the game puts the VPK's own there when it
   is missing or differs, as Adrenaline's installer does; deleting the bubble deletes it with the rest */
static void put_changeinfo(void) {
    static char want[8192], have[8192];
    const char* where = PATCH_DIR "/sce_sys/changeinfo/changeinfo.xml";
    int n, m = -1, fd = sceIoOpen("app0:sce_sys/changeinfo/changeinfo.xml", SCE_O_RDONLY, 0);
    if (fd < 0) {
        return;
    }
    n = sceIoRead(fd, want, sizeof want);
    sceIoClose(fd);
    if (n <= 0 || n >= (int)sizeof want) {
        return;
    }
    fd = sceIoOpen(where, SCE_O_RDONLY, 0);
    if (fd >= 0) {
        m = sceIoRead(fd, have, sizeof have);
        sceIoClose(fd);
    }
    if (m == n && memcmp(want, have, (size_t)n) == 0) {
        return;
    }
    sceIoMkdir("ux0:patch", 0777);
    sceIoMkdir(PATCH_DIR, 0777);
    sceIoMkdir(PATCH_DIR "/sce_sys", 0777);
    sceIoMkdir(PATCH_DIR "/sce_sys/changeinfo", 0777);
    fd = sceIoOpen(where, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0666);
    if (fd < 0) {
        host_log("update history: %s not written (0x%08X)", where, (unsigned)fd);
        return;
    }
    m = sceIoWrite(fd, want, (SceSize)n);
    sceIoClose(fd);
    host_log("update history: %s %s", where, m == n ? "written" : "not written whole");
}

void vita_start(void) {
    if (environ == NULL) {
        environ = no_environment;
    }
    sceIoMkdir("ux0:data", 0777);
    sceIoMkdir("ux0:data/cvs2", 0777);
    boot_report();
    /* host_log's lines go to cvs2.log through sceIo (vita_log_line); the rest of what is said on stderr, which newlib
       keeps a thread at a time, to stderr.txt */
    log_fd = sceIoOpen(VITA_DATA_DIR "cvs2.log", SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0666);
    log_lock = sceKernelCreateMutex("cvs2 log", 0, 0, NULL);
    if (freopen(VITA_DATA_DIR "stderr.txt", "w", stderr) != NULL) {
        setvbuf(stderr, NULL, _IONBF, 0);
    }
    host_log("Capcom vs. SNK 2 for the PS Vita");
    host_log("main RAM at %p, %u MB", (void*)host_vita_ram, (unsigned)(CVS2_RAM_SIZE >> 20));
    put_changeinfo();
    read_env();
    set_defaults();
    set_clocks();
    /* the arcade's image (159 MB) through a cache of what the heap spares: 64 MB (naomi_gd.c's default here, which a
       restart puts back) */
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG);
    sceCtrlSetSamplingModeExt(SCE_CTRL_MODE_ANALOG);   /* the extended calls' (a PS TV's pads): their sticks too */
}

int vita_quit_held(void) {
    static int held;
    SceCtrlData pad;
    /* the game is played with the pad alone: no touch, so the screen would dim and the Vita sleep */
    sceKernelPowerTick(SCE_KERNEL_POWER_TICK_DISABLE_AUTO_SUSPEND);
    memset(&pad, 0, sizeof pad);
    if (sceCtrlPeekBufferPositive(0, &pad, 1) < 0) {
        return 0;
    }
    if ((pad.buttons & (SCE_CTRL_SELECT | SCE_CTRL_START)) == (SCE_CTRL_SELECT | SCE_CTRL_START)) {
        if (++held >= 120) {
            host_log("quit: SELECT + START held");
            return 1;
        }
    } else {
        held = 0;
    }
    return 0;
}
