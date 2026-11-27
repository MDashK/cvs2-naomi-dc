/*
 * main_sdl.c  The PC front end on SDL3 (with the GPU renderer) or SDL2: the window, the frame loop, input, and the
 * arcade's switch between the game and its test program
 */

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "frame_log.h"
#include "sdl_front.h"
#ifdef CVS2_SDL3
#include <SDL3/SDL_main.h>
#endif

#include "naomi_host.h"
#include "naomi_input.h"
#include "rd.h"
#ifdef CVS2_SDL3
#include "rd_gpu.h"
#endif
#include "input_sdl.h"
#include "menu_sdl.h"
#include "front_art.h"
#include "menu_font.h"
#include "hunt.h"
#ifdef _WIN32
#include "console_win32.h"
void config_read(void);             /* start.c */
#endif
#ifdef __vita__
#include "vita_front.h"
#endif

void sdl_audio_open(void);         /* sdl_audio.c */
void sdl_audio_frame(void);
void sdl_audio_close(void);
void snd_close(void);

static SDL_Window* window;
static SDL_Renderer* renderer;
static SDL_Texture* screen;

#ifdef CVS2_SDL3
static SDL_GPUDevice* gpu;
static SDL_Texture* gpu_screen;
#else
#define gpu 0
#endif
static HOST_INPUT input;

const HOST_INPUT* host_input(void) {
    return &input;
}

static unsigned presented;
static int switch_req;      /* F9 */
static int coin_req;
static int test_run;        /* CVS2_FRAMES: the press list is the only input */
static int test_req;        /* CVS2_PRESS's test: the test button pressed this frame */
static int console_read = 1;    /* stderr outlives the game: a file, a pipe or the terminal it was started from */

/* CVS2_PRESS=n:key,...: player 1 holds the key for 5 frames from frame n (p2key: player 2); coin, test and switch
   happen at n */
static uint32_t pressed(int side) {
    static const struct {
        const char* name;
        uint32_t bit;
    } keys[] = {
        { "start", JVS_START }, { "up", JVS_UP }, { "down", JVS_DOWN }, { "left", JVS_LEFT }, { "right", JVS_RIGHT },
        { "b1", JVS_B1 }, { "b2", JVS_B2 }, { "b3", JVS_B3 }, { "b4", JVS_B4 }, { "b5", JVS_B5 }, { "b6", JVS_B6 },
        { "service", JVS_SERVICE },
    };
    const char* p = getenv("CVS2_PRESS");
    uint32_t bits = 0;
    while (p != NULL && *p != 0) {
        char name[16];
        unsigned at;
        size_t i;
        if (sscanf(p, "%u:%15[a-z0-9]", &at, name) == 2 && presented == at && strcmp(name, "switch") == 0) {
            switch_req = 1;
        }
        if (sscanf(p, "%u:%15[a-z0-9]", &at, name) == 2 && presented == at && strcmp(name, "coin") == 0) {
            coin_req = 1;
        }
        if (side == 0 && sscanf(p, "%u:%15[a-z0-9]", &at, name) == 2 && presented == at && strcmp(name, "test") == 0) {
            test_req = 1;
        }
        if (sscanf(p, "%u:%15[a-z0-9]", &at, name) == 2 && presented >= at && presented < at + 5) {
            const char* key = side == 0 ? name : name[0] == 'p' && name[1] == '2' ? name + 2 : "";
            for (i = 0; i < sizeof keys / sizeof keys[0]; i++) {
                if (strcmp(key, keys[i].name) == 0) {
                    bits |= keys[i].bit;
                }
            }
        }
        p = strchr(p, ',');
        p = p != NULL ? p + 1 : NULL;
    }
    return bits;
}

static int hunting, hunt_done;
/* after a jump to or from the test program, the Test button ignored until it is let go: the board's reboot took
   longer than a press, and the test program takes a press as its own */
static int test_release;

static void read_input(void) {
    if (hunting) {
        hunt_done = hunt_frame(&input, presented);
        input.test = 0;
        return;
    }
    input.player[0] = pressed(0);
    input.player[1] = pressed(1);
    input.coin = 0;
    input.test = test_req;
    test_req = 0;
    if (!test_run) {
        input_read(&input);
        if (key_held(SDL_SCANCODE_9)) {
            input.player[0] |= JVS_SERVICE;
        }
        /* F2, the test button: the arcade's test program, whose EXIT goes back to the game */
        input.test |= key_held(SDL_SCANCODE_F2) && !menu_active();
    }
    if (coin_req) {
        input.coin = 1;
        coin_req = 0;
    }
    if (test_release) {
        test_release = input.test;
        input.test = 0;
    }
}

static uint32_t frame[RD_WIDTH * RD_HEIGHT];

static void put32(unsigned char* p, uint32_t v) {
    p[0] = v & 0xFF, p[1] = v >> 8 & 0xFF, p[2] = v >> 16 & 0xFF, p[3] = v >> 24;
}

/* SDL2's BMP header (BITMAPV4HEADER), so shots match whichever SDL is used */
static void save_bmp(const char* name, const uint32_t* argb, int w, int h) {
    unsigned char hd[122];
    uint32_t* row = malloc((size_t)w * 4);
    FILE* f = row != NULL ? fopen(name, "wb") : NULL;
    int y, x;
    if (f == NULL) {
        free(row);
        return;
    }
    memset(hd, 0, sizeof hd);
    hd[0] = 'B', hd[1] = 'M';
    put32(hd + 2, sizeof hd + (uint32_t)(w * h * 4));
    put32(hd + 10, sizeof hd);
    put32(hd + 14, 108);
    put32(hd + 18, (uint32_t)w);
    put32(hd + 22, (uint32_t)h);
    hd[26] = 1, hd[28] = 32, hd[30] = 3;
    put32(hd + 34, (uint32_t)(w * h * 4));
    put32(hd + 54, 0x00FF0000), put32(hd + 58, 0x0000FF00), put32(hd + 62, 0x000000FF), put32(hd + 66, 0xFF000000);
    put32(hd + 70, 0x57696E20);             /* "Win " */
    fwrite(hd, sizeof hd, 1, f);
    for (y = h - 1; y >= 0; y--) {
        for (x = 0; x < w; x++) {
            put32((unsigned char*)&row[x], argb[(size_t)y * w + x]);
        }
        fwrite(row, (size_t)w * 4, 1, f);
    }
    fclose(f);
    free(row);
}

/* the GPU's frame read back, at most once a frame */
#ifdef CVS2_SDL3
static int frame_read;
static char window_shot[32];    /* a shot show() takes from the window this frame */
static int whole_shot;          /* and takes whole */
#endif

static void read_frame(void) {
#ifdef CVS2_SDL3
    if (gpu && !frame_read) {
        frame_read = rd_gpu_read(frame);
    }
#endif
}

/* CVS2_SHOT=n,m,...: frames saved as shot_n.bmp */
static void screenshot(void) {
    const char* list = getenv("CVS2_SHOT");
    char want[16], name[32];
    if (list == NULL) {
        return;
    }
    snprintf(want, sizeof want, "%u", presented);
    for (;;) {
        size_t n = strcspn(list, ",");
        if (n == strlen(want) && strncmp(list, want, n) == 0) {
            break;
        }
        if (list[n] == 0) {
            return;
        }
        list += n + 1;
    }
    snprintf(name, sizeof name, "shot_%u.bmp", presented);
#ifdef CVS2_SDL3
    /* CVS2_SHOT_SCREEN=1: the whole window at its own size, borders and all */
    whole_shot = getenv("CVS2_SHOT_SCREEN") != NULL && strcmp(getenv("CVS2_SHOT_SCREEN"), "0") != 0;
    if (whole_shot) {
        snprintf(window_shot, sizeof window_shot, "%s", name);
        return;
    }
    /* CVS2_SHOTVIEW=1: the picture as the window shows it */
    if (gpu && getenv("CVS2_SHOTVIEW") != NULL) {
        int w, h;
        uint32_t* big;
        rd_gpu_frame_size(&w, &h);
        big = malloc((size_t)w * h * 4);
        if (big != NULL && rd_gpu_read_view(big)) {
            save_bmp(name, big, w, h);
        }
        free(big);
        return;
    }
    if (gpu) {
        snprintf(window_shot, sizeof window_shot, "%s", name);
        return;
    }
#endif
    read_frame();
    save_bmp(name, frame, RD_WIDTH, RD_HEIGHT);
}

/* both boards: a 27 MHz pixel clock, 858 by 525 */
static double frame_rate = 27000000.0 / (858.0 * 525.0);
static Uint64 next_frame;

static void pace_init(void) {
    const char* fps = getenv("CVS2_FPS");
    if (fps != NULL) {
        frame_rate = atof(fps);
    } else if (getenv("CVS2_FRAMES") != NULL) {
        frame_rate = 0;
    }
}

/* sleep most of the way, then spin the last 2 ms */
static void pace(void) {
    Uint64 now, freq = SDL_GetPerformanceFrequency(), step;
    if (frame_rate <= 0) {
        return;
    }
    step = (Uint64)(freq / frame_rate);
    now = SDL_GetPerformanceCounter();
    if (next_frame == 0 || now > next_frame + step * 4) {
        next_frame = now;   /* after a stall, don't catch up */
    }
    while (now < next_frame) {
        Uint64 left_ms = (next_frame - now) * 1000 / freq;
        if (left_ms > 2) {
            SDL_Delay((Uint32)(left_ms - 2));
        }
        now = SDL_GetPerformanceCounter();
    }
    next_frame += step;
}

#ifdef __vita__
static int scaling = 0; /* the Vita's 544 lines: 4:3, filtered (integer would leave the picture at 640 by 480) */
#else
static int scaling = 1; /* 0 fit (4:3), 1 integer (the default: every texel of the game evenly sized), 2 stretch */
#endif
static void set_scaling(void);

#ifdef CVS2_SDL3
static SDL_GPUTexture* gpu_wrapped;     /* gpu_screen's */
static int gpu_wrapped_w, gpu_wrapped_h;

/* the GPU's picture settings from cvs2.cfg: resolution (auto or 1 to 12), aa (1 to 4), sprites and hud; a name it
   doesn't know is the default */
static float view_res;
static int view_aa = 1, view_sprites = RD_SPRITES_SHARP, view_hud = RD_HUD_ARCADE;
static const char* const sprite_names[] = { "arcade", "sharp", "pixel", "smooth" };
static const char* const hud_names[] = { "sharp", "smooth", "arcade" };

void view_settings(void) {
    const char* r = config_get("resolution");
    const char* a = config_get("aa");
    const char* sp = config_get("sprites");
    const char* hud = config_get("hud");
    int i;
    view_res = r != NULL && atof(r) >= 1 ? (float)atof(r) : 0;
    view_aa = a != NULL && atoi(a) > 0 ? atoi(a) : 1;
    view_aa = view_aa > 4 ? 4 : view_aa;
    view_sprites = RD_SPRITES_SHARP;
    for (i = 0; i < (int)(sizeof sprite_names / sizeof sprite_names[0]); i++) {
        if (sp != NULL && strcmp(sp, sprite_names[i]) == 0) {
            view_sprites = i;
        }
    }
    view_hud = RD_HUD_ARCADE;
    for (i = 0; i < (int)(sizeof hud_names / sizeof hud_names[0]); i++) {
        if (hud != NULL && strcmp(hud, hud_names[i]) == 0) {
            view_hud = i;
        }
    }
    if (renderer != NULL) {
        set_scaling();
    }
}

/* the game's picture's size in the window, in pixels */
static void view_size(int* w, int* h) {
    SDL_FRect r;
    *w = *h = 0;
    if (SDL_GetRenderLogicalPresentationRect(renderer, &r) && r.w >= 1 && r.h >= 1) {
        *w = (int)(r.w + 0.5f), *h = (int)(r.h + 0.5f);
    }
}

void view_drawn(int* fw, int* fh) {
    int w, h;
    view_size(&w, &h);
    rd_gpu_view_size(view_res, view_aa, h, fw, fh);
}

static SDL_Texture* gpu_frame(void) {
    SDL_GPUCommandBuffer* cmd = SDL_AcquireGPUCommandBuffer(gpu);
    SDL_GPUTexture* t;
    int w, h;
    if (cmd == NULL) {
        return gpu_screen;
    }
    view_size(&w, &h);
    rd_gpu_view(view_res, view_aa, w, h, view_sprites);
    rd_gpu_hud(view_hud);
    t = rd_gpu_end_frame(cmd);
    rd_gpu_submit(cmd);
    rd_gpu_frame_size(&w, &h);
    if (gpu_screen != NULL && (t != gpu_wrapped || w != gpu_wrapped_w || h != gpu_wrapped_h)) {
        SDL_DestroyTexture(gpu_screen);
        gpu_screen = NULL;
    }
    if (gpu_screen == NULL && t != NULL) {
        SDL_PropertiesID props = SDL_CreateProperties();
        SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_FORMAT_NUMBER, SDL_PIXELFORMAT_ABGR8888);
        SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_ACCESS_NUMBER, SDL_TEXTUREACCESS_STATIC);
        SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_WIDTH_NUMBER, w);
        SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_HEIGHT_NUMBER, h);
        SDL_SetPointerProperty(props, SDL_PROP_TEXTURE_CREATE_GPU_TEXTURE_POINTER, t);
        gpu_screen = SDL_CreateTextureWithProperties(renderer, props);
        SDL_DestroyProperties(props);
        if (gpu_screen != NULL) {
            SDL_SetTextureScaleMode(gpu_screen, SDL_SCALEMODE_NEAREST);
            SDL_SetTextureBlendMode(gpu_screen, SDL_BLENDMODE_NONE);    /* the frame's alpha isn't shown */
        }
        gpu_wrapped = t, gpu_wrapped_w = w, gpu_wrapped_h = h;
    }
    return gpu_screen;
}

/* the frame's debug text (nlPrintf: the test program's screens) over the GPU's picture, as rd_soft's frame has it */
static SDL_Texture* print_tex;
static int print_on;

static void print_update(void) {
    static uint32_t text[RD_WIDTH * RD_HEIGHT];
    print_on = nl_print_chars() > 0;
    if (!print_on) {
        nl_print_draw(text, RD_WIDTH);
        return;
    }
    if (print_tex == NULL) {
        print_tex = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, RD_WIDTH, RD_HEIGHT);
        if (print_tex == NULL) {
            print_on = 0;
            return;
        }
        SDL_SetTextureBlendMode(print_tex, SDL_BLENDMODE_BLEND);
        SDL_SetTextureScaleMode(print_tex, SDL_SCALEMODE_NEAREST);
    }
    memset(text, 0, sizeof text);
    nl_print_draw(text, RD_WIDTH);
    SDL_UpdateTexture(print_tex, NULL, text, RD_WIDTH * 4);
}
#endif

/* F3: the game's and the drawing's time a frame, and the frame rate, averaged over half a second */
enum { TIMES_W = 240, TIMES_H = 12 };
static int times_on;
static SDL_Texture* times_tex;
static Uint64 game_ticks, draw_ticks, present_ticks, times_start;
static unsigned times_frames;

static void times_update(void) {
    static uint32_t text[TIMES_W * TIMES_H];
    char line[64];
    double freq = (double)SDL_GetPerformanceFrequency();
    Uint64 now = SDL_GetPerformanceCounter();
    int i;
    if (times_start == 0) {
        game_ticks = draw_ticks = 0, times_frames = 0, times_start = now;
        return;
    }
    if (now - times_start < freq / 2) {
        return;
    }
    snprintf(line, sizeof line, "GAME %5.1f MS  DRAW %5.1f MS  %5.1f FPS", game_ticks * 1000.0 / freq / times_frames,
             draw_ticks * 1000.0 / freq / times_frames, times_frames * freq / (now - times_start));
    game_ticks = draw_ticks = 0, times_frames = 0, times_start = now;
    if (times_tex == NULL) {
        times_tex = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, TIMES_W, TIMES_H);
        if (times_tex == NULL) {
            return;
        }
        SDL_SetTextureBlendMode(times_tex, SDL_BLENDMODE_BLEND);
#ifdef CVS2_SDL3
        SDL_SetTextureScaleMode(times_tex, SDL_SCALEMODE_NEAREST);
#endif
    }
    for (i = 0; i < TIMES_W * TIMES_H; i++) {
        text[i] = 0xA0000000u;
    }
    menu_text(text, TIMES_W, TIMES_H, 3, 2, line, 0xFFFFFFFFu, 1);
    SDL_UpdateTexture(times_tex, NULL, text, TIMES_W * 4);
}

#ifdef CVS2_SDL3
/* the game's picture as the window shows it, at r in the window's pixels, each of the 640 by 480 the average of the
   window's pixels whose centres are in it, saved as window_shot */
static void shot_window(const SDL_FRect* r) {
    static uint32_t shot[RD_WIDTH * RD_HEIGHT];
    SDL_Surface *s, *c = NULL;
    double sx = r->w / RD_WIDTH, sy = r->h / RD_HEIGHT;
    int x, y, i, j;
    SDL_SetRenderLogicalPresentation(renderer, 0, 0, SDL_LOGICAL_PRESENTATION_DISABLED);
    s = SDL_RenderReadPixels(renderer, NULL);
    set_scaling();
    if (s != NULL) {
        c = SDL_ConvertSurface(s, SDL_PIXELFORMAT_ARGB8888);
        SDL_DestroySurface(s);
    }
    if (c == NULL) {
        host_log("shot %s: %s", window_shot, SDL_GetError());
        return;
    }
    if (whole_shot) {
        save_bmp(window_shot, c->pixels, c->w, c->h);   /* ARGB8888's rows are packed */
        SDL_DestroySurface(c);
        return;
    }
    for (y = 0; y < RD_HEIGHT; y++) {
        int y0 = (int)ceil(r->y + y * sy - 0.5), y1 = (int)ceil(r->y + (y + 1) * sy - 0.5);
        y0 = y0 < 0 ? 0 : y0, y1 = y1 > c->h ? c->h : y1;
        for (x = 0; x < RD_WIDTH; x++) {
            int x0 = (int)ceil(r->x + x * sx - 0.5), x1 = (int)ceil(r->x + (x + 1) * sx - 0.5);
            uint32_t sum[3] = { 0, 0, 0 }, n;
            x0 = x0 < 0 ? 0 : x0, x1 = x1 > c->w ? c->w : x1;
            n = (uint32_t)((x1 - x0) * (y1 - y0));
            for (j = y0; j < y1; j++) {
                const uint32_t* p = (const uint32_t*)((const uint8_t*)c->pixels + (size_t)j * c->pitch);
                for (i = x0; i < x1; i++) {
                    sum[0] += p[i] >> 16 & 255, sum[1] += p[i] >> 8 & 255, sum[2] += p[i] & 255;
                }
            }
            /* the window shows no alpha */
            shot[y * RD_WIDTH + x] = n == 0 ? 0xFF000000u : 0xFF000000u | (sum[0] + n / 2) / n << 16 |
                                                                (sum[1] + n / 2) / n << 8 | (sum[2] + n / 2) / n;
        }
    }
    SDL_DestroySurface(c);
    save_bmp(window_shot, shot, RD_WIDTH, RD_HEIGHT);
}
#endif

#ifdef CVS2_SDL3
/* the borders round a picture smaller than the window: CvS2's ground and bands, player 1's red diamond in the left bar
   and player 2's blue in the right, yellow and orange ones (front_art.c, as the handhelds' pillars), at the window's
   own pixels; black with pillars = off in cvs2.cfg */
static SDL_Texture* border_tex;
static uint32_t* border_px;
static int border_w, border_h;
static SDL_Rect border_pic;     /* the picture's place they were drawn round */

static void border_plot(void* to, int x, int y, uint32_t rgb, int alpha) {
    uint32_t* p;
    (void)to;
    if (x < 0 || y < 0 || x >= border_w || y >= border_h) {
        return;
    }
    p = &border_px[(size_t)y * border_w + x];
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

/* a bar's three diamonds, laid out as on the PSP's 59 by 272 bar and scaled to this one, x0 to x0 + bw */
static void border_diamonds(int x0, int bw, int h, int right) {
    static const struct {
        int x, y, r;
    } at[2][3] = { { { 30, 186, 26 }, { 22, 52, 12 }, { 44, 104, 8 } }, { { 29, 86, 26 }, { 37, 220, 12 }, { 15, 168, 8 } } };
    static const uint32_t colour[2][3] = { { FRONT_RED, FRONT_YELLOW, FRONT_ORANGE }, { FRONT_BLUE, FRONT_ORANGE, FRONT_YELLOW } };
    double s = (double)bw / 59 < (double)h / 272 ? (double)bw / 59 : (double)h / 272;
    int i;
    for (i = 0; i < 3; i++) {
        front_diamond(border_plot, NULL, x0 + bw / 2 + (int)((at[right][i].x - 29.5) * s), at[right][i].y * h / 272,
                      (int)(at[right][i].r * s), colour[right][i]);
    }
}

static void draw_borders(const SDL_FRect* r) {
    const char* v = config_get("pillars");
    SDL_Rect pic = { (int)(r->x + 0.5f), (int)(r->y + 0.5f), (int)(r->w + 0.5f), (int)(r->h + 0.5f) };
    int w, h;
    if ((v != NULL && strcmp(v, "off") == 0) || !SDL_GetRenderOutputSize(renderer, &w, &h) ||
        (pic.x <= 0 && pic.y <= 0) || pic.w < 1 || pic.h < 1) {
        return;
    }
    if (border_tex == NULL || w != border_w || h != border_h || memcmp(&pic, &border_pic, sizeof pic) != 0) {
        uint32_t* px = realloc(border_px, (size_t)w * h * 4);
        int right = pic.x + pic.w, below = pic.y + pic.h;
        if (px == NULL) {
            return;
        }
        border_px = px, border_w = w, border_h = h, border_pic = pic;
        memset(px, 0, (size_t)w * h * 4);
        front_ground(border_plot, NULL, 0, 0, pic.x, h);
        front_ground(border_plot, NULL, right, 0, w - right, h);
        front_ground(border_plot, NULL, pic.x, 0, pic.w, pic.y);
        front_ground(border_plot, NULL, pic.x, below, pic.w, h - below);
        if (pic.x >= 24) {
            border_diamonds(0, pic.x, h, 0);
            border_diamonds(right, w - right, h, 1);
        }
        if (border_tex != NULL && (border_tex->w != w || border_tex->h != h)) {
            SDL_DestroyTexture(border_tex);
            border_tex = NULL;
        }
        if (border_tex == NULL) {
            border_tex = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, w, h);
            if (border_tex == NULL) {
                return;
            }
            SDL_SetTextureBlendMode(border_tex, SDL_BLENDMODE_NONE);
            SDL_SetTextureScaleMode(border_tex, SDL_SCALEMODE_NEAREST);
        }
        SDL_UpdateTexture(border_tex, NULL, px, w * 4);
    }
    SDL_SetRenderLogicalPresentation(renderer, 0, 0, SDL_LOGICAL_PRESENTATION_DISABLED);
    SDL_RenderTexture(renderer, border_tex, NULL, NULL);
    set_scaling();
}

#endif

static void show(SDL_Texture* t) {
#ifdef CVS2_SDL3
    SDL_FRect r = { 0, 0, 0, 0 };
#endif
    SDL_RenderClear(renderer);
#ifdef CVS2_SDL3
    SDL_GetRenderLogicalPresentationRect(renderer, &r);
    draw_borders(&r);
    SDL_RenderTexture(renderer, t, NULL, NULL);
    if (gpu && print_on && print_tex != NULL) {
        SDL_RenderTexture(renderer, print_tex, NULL, NULL);
    }
#else
    SDL_RenderTexture(renderer, t, NULL, NULL);
#endif
    if (times_on && times_tex != NULL) {
        render_at(renderer, times_tex, 4, 4, TIMES_W, TIMES_H);
    }
#ifdef CVS2_SDL3
    if (window_shot[0] != 0) {
        shot_window(&r);
        window_shot[0] = 0;
    }
#endif
    pace();
    SDL_RenderPresent(renderer);
}

static Uint64 fl_draw;     /* CVS2_FRAMELOG */
static uint32_t fl_hash;

void host_present(void) {
    SDL_Texture* t = screen;
    Uint64 start = SDL_GetPerformanceCounter();
#ifdef CVS2_SDL3
    if (gpu) {
        t = gpu_frame();
        frame_read = 0;
        print_update();
    } else
#endif
    {
        rd_end_frame(frame, RD_WIDTH);
        nl_print_draw(frame, RD_WIDTH);
    }
    rd_begin_frame();
    presented++;
    screenshot();
    if (!gpu) {
        SDL_UpdateTexture(screen, NULL, frame, RD_WIDTH * 4);
    }
    if (getenv("CVS2_FRAMELOG")) {
        uint32_t h = 2166136261u;
        int i;
        for (i = 0; i < RD_WIDTH * RD_HEIGHT; i += 7) {
            h = (h ^ frame[i]) * 16777619u;
        }
        fl_hash = h;
    }
    draw_ticks += SDL_GetPerformanceCounter() - start;
    fl_draw = SDL_GetPerformanceCounter() - start;
    times_frames++;
    if (times_on) {
        times_update();
    }
    show(t);
    present_ticks += SDL_GetPerformanceCounter() - start;
}

#ifdef CVS2_SDL3
#define FULLSCREEN SDL_WINDOW_FULLSCREEN    /* at the desktop's size */
#else
#define FULLSCREEN SDL_WINDOW_FULLSCREEN_DESKTOP
#endif

static const char* const scalings[] = { "fit", "integer", "stretch" };     /* fit was aspect */
static int keep_settings;

int scale_mode(void) {
    return scaling;
}

/* F10 and F1's SCALE */
void scale_set(int mode) {
    scaling = mode;
    set_scaling();
    if (keep_settings) {
        config_set("scale", scalings[scaling]);
    }
}

static void set_scaling(void) {
    int w, h, small;
#ifdef CVS2_SDL3
    static const SDL_RendererLogicalPresentation mode[] = { SDL_LOGICAL_PRESENTATION_LETTERBOX,
                                                           SDL_LOGICAL_PRESENTATION_INTEGER_SCALE,
                                                           SDL_LOGICAL_PRESENTATION_STRETCH };
    SDL_GetRenderOutputSize(renderer, &w, &h);     /* the window's, not the picture's in it */
    small = w < RD_WIDTH || h < RD_HEIGHT;
    SDL_SetRenderLogicalPresentation(renderer, RD_WIDTH, RD_HEIGHT, mode[scaling == 1 && small ? 0 : scaling]);
#else
    SDL_GetRendererOutputSize(renderer, &w, &h);
    small = w < RD_WIDTH || h < RD_HEIGHT;
    SDL_RenderSetLogicalSize(renderer, scaling == 2 ? 0 : RD_WIDTH, scaling == 2 ? 0 : RD_HEIGHT);
    SDL_RenderSetIntegerScale(renderer, scaling == 1 && !small);
#endif
}

/* the largest whole multiple of 640 by 480 in nine tenths of the desktop */
static void first_size(int* w, int* h) {
    SDL_Rect r;
    int k = 2;
#ifdef __vita__
    (void)r, (void)k;
    *w = VITA_SCREEN_W, *h = VITA_SCREEN_H;     /* the whole screen */
    return;
#endif
#ifdef CVS2_SDL3
    if (SDL_GetDisplayUsableBounds(SDL_GetPrimaryDisplay(), &r)) {
#else
    if (SDL_GetDisplayUsableBounds(0, &r) == 0) {
#endif
        k = r.w * 9 / 10 / RD_WIDTH < r.h * 9 / 10 / RD_HEIGHT ? r.w * 9 / 10 / RD_WIDTH : r.h * 9 / 10 / RD_HEIGHT;
        k = k < 1 ? 1 : k;
    }
    *w = RD_WIDTH * k, *h = RD_HEIGHT * k;
}

#ifdef CVS2_SDL3
/* when a step fails, nothing is kept and the software renderer draws */
static void open_gpu(void) {
    /* Vulkan first: Direct3D 12 makes each new texture and buffer on its own, and a hyper combo's can stall a
       frame by 20 ms or more, enough to run the sound dry */
    static const char* const drivers[] = { "vulkan", NULL };
    int i;
    for (i = 0; i < 2; i++) {
        gpu = SDL_CreateGPUDevice(RD_GPU_SHADER_FORMATS | SDL_GPU_SHADERFORMAT_DXIL | SDL_GPU_SHADERFORMAT_SPIRV |
                                      SDL_GPU_SHADERFORMAT_MSL, false, drivers[i]);
        if (gpu != NULL) {
            if (rd_gpu_init(gpu)) {
                renderer = SDL_CreateGPURenderer(gpu, window);
                if (renderer != NULL) {
                    host_log("renderer: gpu (%s, %s)", SDL_GetGPUDeviceDriver(gpu), SDL_GetCurrentVideoDriver());
                    return;
                }
            }
            rd_gpu_quit();
            SDL_DestroyGPUDevice(gpu);
            gpu = NULL;
        }
    }
    host_log("renderer: no gpu (%s), soft", SDL_GetError());
}

/* rd_gpu.c's state starts again with the other program */
static void gpu_restart(int stop) {
    if (!gpu) {
        return;
    }
    if (stop) {
        SDL_DestroyTexture(gpu_screen);
        gpu_screen = NULL;
        rd_gpu_quit();
    } else if (!rd_gpu_init(gpu)) {
        host_log("rd_gpu: could not start again");
    }
}
#else
#define gpu_restart(stop)
#endif

static int make_renderer(int want_gpu) {
#ifdef CVS2_SDL3
    if (want_gpu) {
        open_gpu();
    }
    if (renderer == NULL) {
        renderer = SDL_CreateRenderer(window, NULL);
    }
    if (renderer == NULL) {
        return 0;
    }
    SDL_SetRenderVSync(renderer, 1);
#else
    (void)want_gpu;
#ifdef __vita__
    /* 640 by 480 to 725 by 544 is no whole multiple: filtered, unless cvs2.cfg says filter = off */
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY,
                config_get("filter") != NULL && strcmp(config_get("filter"), "off") == 0 ? "0" : "1");
#endif
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (renderer == NULL) {
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_PRESENTVSYNC);     /* no GPU: SDL's own */
    }
    if (renderer == NULL) {
        return 0;
    }
#endif
    screen = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, RD_WIDTH, RD_HEIGHT);
    SDL_SetTextureBlendMode(screen, SDL_BLENDMODE_NONE);
#ifdef CVS2_SDL3
    SDL_SetTextureScaleMode(screen, SDL_SCALEMODE_NEAREST);     /* SDL3's default is linear */
#endif
    set_scaling();
    return screen != NULL;
}

int renderer_gpu(void) {
    return gpu != 0;
}

int renderer_set_gpu(int on) {
#ifdef CVS2_SDL3
    SDL_Texture** own[] = { &times_tex, &screen, &gpu_screen, &print_tex, &border_tex };
    size_t i;
    if ((gpu != NULL) == on) {
        return on;
    }
    read_frame();
    for (i = 0; i < sizeof own / sizeof own[0]; i++) {
        if (*own[i] != NULL) {
            SDL_DestroyTexture(*own[i]);
            *own[i] = NULL;
        }
    }
    SDL_DestroyRenderer(renderer);
    renderer = NULL;
    if (gpu != NULL) {
        rd_gpu_quit();
        SDL_DestroyGPUDevice(gpu);
        gpu = NULL;
    }
    if (!make_renderer(on)) {
        host_log("no renderer: %s", SDL_GetError());
    }
    frame_read = 1;     /* frame holds the last picture */
    return gpu != NULL;
#else
    (void)on;
    return 0;
#endif
}

/* sizes in pixels, so a whole multiple stays sharp at any display scaling */
static int open_window(void) {
    const char* size = config_get("window");
    const char* full = config_get("fullscreen");
    const char* scale = config_get("scale");
    const char* r;
    int w, h, i;
    keep_settings = getenv("CVS2_FRAMES") == NULL;
    if (!keep_settings) {
        full = NULL;
    } else if (full == NULL && getenv("GAMESCOPE_WAYLAND_DISPLAY") != NULL) {
        /* Steam's Game Mode scales a window up to the screen: full screen unless cvs2.cfg says */
        full = "yes";
    }
#ifdef __vita__
    size = NULL;
#endif
    if (size == NULL || sscanf(size, "%dx%d", &w, &h) != 2) {
        first_size(&w, &h);
    }
    w = w < RD_WIDTH / 2 ? RD_WIDTH / 2 : w;
    h = h < RD_HEIGHT / 2 ? RD_HEIGHT / 2 : h;
#ifdef CVS2_SDL3
    window = SDL_CreateWindow(game_title(), w, h,
                              SDL_WINDOW_RESIZABLE | (full != NULL && strcmp(full, "yes") == 0 ? SDL_WINDOW_FULLSCREEN : 0));
    if (window == NULL) {
        return 0;
    }
    SDL_SetWindowMinimumSize(window, RD_WIDTH / 2, RD_HEIGHT / 2);
#else
    window = SDL_CreateWindow(game_title(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w, h,
                              SDL_WINDOW_RESIZABLE |
                                  (full != NULL && strcmp(full, "yes") == 0 ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0));
    if (window == NULL) {
        return 0;
    }
    SDL_SetWindowMinimumSize(window, RD_WIDTH / 2, RD_HEIGHT / 2);
#endif
    for (i = 0; i < 3; i++) {
        if (scale != NULL && (strcmp(scale, scalings[i]) == 0 || (i == 0 && strcmp(scale, "aspect") == 0))) {
            scaling = i;
        }
    }
    /* the GPU unless cvs2.cfg says soft; a test run draws by rd_soft.c's rules unless it says gpu */
    r = config_get("renderer");
    return make_renderer(r != NULL ? strcmp(r, "soft") != 0 : !test_run);
}

/* 1 when the window took the event */
static int window_key(const SDL_Event* e) {
    if (window_resized(e)) {
        set_scaling();
        return 0;
    }
    if (e->type != SDL_EVENT_KEY_DOWN || e->key.repeat) {
        return 0;
    }
    if (key_sym(e) == SDLK_F11 || (key_sym(e) == SDLK_RETURN && key_alt(e))) {
        int full = !(SDL_GetWindowFlags(window) & FULLSCREEN);
#ifdef CVS2_SDL3
        SDL_SetWindowFullscreen(window, full);
#else
        SDL_SetWindowFullscreen(window, full ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
#endif
        if (keep_settings) {
            config_set("fullscreen", full ? "yes" : "no");
        }
        return 1;
    }
    if (key_sym(e) == SDLK_F3) {
        times_on = !times_on;
        times_start = 0;
        return 1;
    }
    if (key_sym(e) == SDLK_F10) {
        scale_set(scaling == 1 ? 0 : scaling == 0 ? 2 : 1);     /* integer, fit, stretch */
        return 1;
    }
    return 0;
}

static void save_window(void) {
    char size[32];
    const char* was = config_get("window");
    int w, h;
#ifdef __vita__
    (void)size, (void)was, (void)w, (void)h;
    return;
#endif
    if (!keep_settings || (SDL_GetWindowFlags(window) & (FULLSCREEN | SDL_WINDOW_MAXIMIZED))) {
        return;
    }
    SDL_GetWindowSize(window, &w, &h);
    snprintf(size, sizeof size, "%dx%d", w, h);
    if (was == NULL || strcmp(was, size) != 0) {
        config_set("window", size);
    }
}

static void present_menu(void) {
    static uint32_t shown[RD_WIDTH * RD_HEIGHT];
    read_frame();
    memcpy(shown, frame, sizeof shown);
    menu_draw(shown, RD_WIDTH, RD_HEIGHT);
    SDL_UpdateTexture(screen, NULL, shown, RD_WIDTH * 4);
    show(screen);
}

/* ---- the player's own screens: which game to play, what data is missing, and why the game stops. They are drawn
   in the window and work with a controller, the keyboard or the mouse, never a system dialog, which Steam's Game Mode
   gives no controller. CvS2's yellow diamonds behind them (front_ground.c), its logo, and its font when it can be
   read, else the menus' own ---- */

static int screen_font;     /* the game's font read */
static uint64_t main_thread;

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

static int screen_small;    /* text too long for the large letters: smaller ones */
#define SCREEN_SIZE (screen_small ? 11 : 16)    /* the text's height */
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
    s = line;
    if (screen_font) {
        front_text(screen_plot, NULL, x, y, s, rgb, SCREEN_SIZE, 0);
    } else {
        menu_text(frame, RD_WIDTH, RD_HEIGHT, x, y + 1, s, 0xFF000000u | rgb, screen_small ? 1 : 2);
    }
}

static void screen_centred(int y, const char* s, uint32_t rgb) {
    screen_text((RD_WIDTH - screen_text_width(s)) / 2, y, s, rgb);
}

/* text broken into lines at most w wide (at spaces, or inside a word too long for one line), drawn from y when draw;
   the y below it */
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

/* the ground and the logo, and text on a dark panel below it, with room left for below pixels over the hint; text
   too long for that is drawn without the logo, then smaller. The y below the text */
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
    SDL_UpdateTexture(screen, NULL, frame, RD_WIDTH * 4);
    show(screen);
}

enum { NAV_NONE, NAV_LEFT, NAV_RIGHT, NAV_OK, NAV_BACK, NAV_OTHER, NAV_POINT, NAV_CLICK, NAV_QUIT };

/* an event as a screen's move: the arrows, the d-pad or the left stick; Enter, Space, A or Start; Escape, B or Back;
   the mouse, at *x, *y in the picture's 640 by 480 */
static int screen_nav(SDL_Event* e, int* x, int* y) {
    static int stick;
    if (window_key(e)) {
        return NAV_NONE;
    }
    switch (e->type) {
    case SDL_EVENT_QUIT:
        return NAV_QUIT;
    case SDL_EVENT_GAMEPAD_ADDED:
    case SDL_EVENT_GAMEPAD_REMOVED:
        input_event(e);     /* the controllers opened, as the game will use them */
        return NAV_NONE;
    case SDL_EVENT_KEY_DOWN:
        switch (key_sym(e)) {
        case SDLK_LEFT:
        case SDLK_UP:
            return NAV_LEFT;
        case SDLK_RIGHT:
        case SDLK_DOWN:
            return NAV_RIGHT;
        case SDLK_RETURN:
        case SDLK_KP_ENTER:
        case SDLK_SPACE:
            return e->key.repeat ? NAV_NONE : NAV_OK;
        case SDLK_ESCAPE:
            return e->key.repeat ? NAV_NONE : NAV_BACK;
        default:
            return e->key.repeat ? NAV_NONE : NAV_OTHER;
        }
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        switch (e->gbutton.button) {
        case SDL_GAMEPAD_BUTTON_DPAD_LEFT:
        case SDL_GAMEPAD_BUTTON_DPAD_UP:
            return NAV_LEFT;
        case SDL_GAMEPAD_BUTTON_DPAD_RIGHT:
        case SDL_GAMEPAD_BUTTON_DPAD_DOWN:
            return NAV_RIGHT;
        case SDL_GAMEPAD_BUTTON_SOUTH:
        case SDL_GAMEPAD_BUTTON_START:
            return NAV_OK;
        case SDL_GAMEPAD_BUTTON_EAST:
        case SDL_GAMEPAD_BUTTON_BACK:
            return NAV_BACK;
        default:
            return NAV_OTHER;
        }
    case SDL_EVENT_GAMEPAD_AXIS_MOTION:
        if (e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTX || e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY) {
            int way = e->gaxis.value > 24000 ? 1 : e->gaxis.value < -24000 ? -1 : 0, was = stick;
            stick = way;
            return way != 0 && way != was ? (way < 0 ? NAV_LEFT : NAV_RIGHT) : NAV_NONE;
        }
        return NAV_NONE;
    case SDL_EVENT_MOUSE_MOTION:
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
#ifdef CVS2_SDL3
        SDL_ConvertEventToRenderCoordinates(renderer, e);
#endif
        if (e->type == SDL_EVENT_MOUSE_MOTION) {
            *x = (int)e->motion.x, *y = (int)e->motion.y;
            return NAV_POINT;
        }
        *x = (int)e->button.x, *y = (int)e->button.y;
        return e->button.button == SDL_BUTTON_LEFT ? NAV_CLICK : NAV_OTHER;
    default:
        return NAV_NONE;
    }
}

/* a window for the screens before the game's: 0 when none can be opened */
static int screen_window(void) {
    if (window == NULL && !open_window()) {
        return 0;
    }
    if (!screen_font) {
        screen_font = front_font_load();
    }
    return 1;
}

/* both versions found: which to play, 0 the arcade, 1 the Dreamcast, -1 to quit (start.c) */
int sdl_ask(const char* text) {
    static const char* const name[2] = { "ARCADE", "DREAMCAST" };
    static const char* const note[2] = { "NAOMI", "Japanese disc" };
    static const uint32_t diamond[2] = { FRONT_RED, FRONT_BLUE };
    enum { BOX_W = 240, BOX_H = 64, GAP = 32, BOX_X = (RD_WIDTH - 2 * BOX_W - GAP) / 2 };
    int chosen = 0;
    if (!screen_window()) {
        fprintf(stderr, "%s\nno window: %s\n", text, SDL_GetError());
        return -1;
    }
    SDL_SetWindowTitle(window, "Capcom vs. SNK 2");
    for (;;) {
        SDL_Event e;
        int i, y = screen_back(text, 100), box_y = y + 18;
        for (i = 0; i < 2; i++) {
            int x = BOX_X + i * (BOX_W + GAP), on = i == chosen;
            front_box(screen_plot, NULL, x, box_y, BOX_W, BOX_H, 0, on ? FRONT_YELLOW : 0x484058, 3);
            front_diamond(screen_plot, NULL, x + 26, box_y + BOX_H / 2, 12, diamond[i]);
            screen_text(x + 50, box_y + 10, name[i], on ? FRONT_YELLOW : 0x8088A0);
            screen_text(x + 50, box_y + 36, note[i], on ? 0xFFFFFF : 0x8088A0);
        }
        screen_hint("A or ENTER: PLAY      B or ESC: QUIT");
        screen_show();
        while (SDL_PollEvent(&e)) {
            int mx = -1, my = -1, nav = screen_nav(&e, &mx, &my), at = -1;
            for (i = 0; i < 2; i++) {
                int x = BOX_X + i * (BOX_W + GAP);
                at = mx >= x && mx < x + BOX_W && my >= box_y && my < box_y + BOX_H ? i : at;
            }
            if (nav == NAV_LEFT || nav == NAV_RIGHT) {
                chosen = nav == NAV_LEFT ? 0 : 1;
            } else if (nav == NAV_POINT && at >= 0) {
                chosen = at;
            } else if (nav == NAV_OK || (nav == NAV_CLICK && at >= 0)) {
                return at >= 0 ? at : chosen;
            } else if (nav == NAV_BACK || nav == NAV_QUIT) {
                return -1;
            }
        }
    }
}

/* why the game stops, in the window until a key, a button or a click; with no window, only on stderr. A test run,
   or a call from another thread, says it on stderr alone */
void sdl_stop(const char* text) {
    fprintf(stderr, "%s\n", text);
    if (test_run || thread_id() != main_thread) {
        return;
    }
    if (!SDL_WasInit(SDL_INIT_VIDEO) || !screen_window()) {
#ifdef _WIN32
        if (!console_read) {     /* no window to say it in: Windows' own box, the only way left */
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Capcom vs. SNK 2", text, NULL);
        }
#endif
        return;
    }
    for (;;) {
        SDL_Event e;
        screen_back(text, 0);
        screen_hint("PRESS ANY BUTTON TO QUIT");
        screen_show();
        while (SDL_PollEvent(&e)) {
            int mx, my, nav = screen_nav(&e, &mx, &my);
            if (nav != NAV_NONE && nav != NAV_POINT) {
                return;
            }
        }
    }
}

/* what data is missing, until A or Enter finds it (1) or B or Escape quits (0) */
static int missing_screen(int argc, char** argv) {
    if (pick_message()[0] == 0 || test_run) {
        return 0;
    }
    if (!screen_window()) {
        fprintf(stderr, "no window: %s\n", SDL_GetError());
        return 0;
    }
    SDL_SetWindowTitle(window, "Capcom vs. SNK 2");
    for (;;) {
        SDL_Event e;
        screen_back(pick_message(), 0);
        screen_hint("A or ENTER: LOOK AGAIN      B or ESC: QUIT");
        screen_show();
        while (SDL_PollEvent(&e)) {
            int mx, my, nav = screen_nav(&e, &mx, &my);
            if (nav == NAV_BACK || nav == NAV_QUIT) {
                return 0;
            }
            if (nav == NAV_OK || nav == NAV_CLICK) {
                if (pick_game(argc, argv)) {
                    return 1;
                }
                if (pick_message()[0] == 0) {
                    return 0;
                }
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

/* a start that failed, unless the player was already told why */
static void not_started(void) {
    if (pick_why() == PICK_BAD_DISC) {
        return;
    }
    sdl_stop(console_read || test_run ? "The game could not start."
                                      : "The game could not start. With console = yes in cvs2.cfg, the console says why.");
}

void host_out_of_memory(const char* what, size_t bytes) {
    char text[200];
    snprintf(text, sizeof text, "Out of memory: %s of %lu bytes failed.", what, (unsigned long)bytes);
    host_log("stopped: %s", text);
    sdl_save_flush();
    sdl_stop(text);
    exit(1);
}

int main(int argc, char** argv) {
    int quit = 0;
    long frames_left = getenv("CVS2_FRAMES") ? atol(getenv("CVS2_FRAMES")) : -1;

#ifdef __vita__
    vita_start();       /* the clocks, the data folder, the log, and env.txt's switches */
    frames_left = getenv("CVS2_FRAMES") ? atol(getenv("CVS2_FRAMES")) : -1;
#endif
    test_run = frames_left >= 0;
    main_thread = thread_id();
#ifdef _WIN32
    console_read = console_start();
#endif
    hunting = test_run && hunt_init();

    if (!naomi_map_ram()) {
        char text[100];
        snprintf(text, sizeof text, "Could not map the game's main RAM at %08X.", NAOMI_RAM_BASE);
        sdl_stop(text);
        return 1;
    }
    host_divzero_install();
    pace_init();
#ifdef CVS2_SDL3
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | (test_run ? 0 : SDL_INIT_GAMEPAD))) {
#else
    SDL_SetHint(SDL_HINT_WINDOWS_DPI_AWARENESS, "permonitorv2");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | (test_run ? 0 : SDL_INIT_GAMECONTROLLER)) != 0) {
#endif
        char text[300];
        snprintf(text, sizeof text, "SDL_Init: %s", SDL_GetError());
        sdl_stop(text);
        return 1;
    }
#ifdef _WIN32
    config_read();
    if (config_get("console") != NULL && strcmp(config_get("console"), "yes") == 0) {
        console_open();     /* closed with the game: a stop still shows its box */
    }
#endif
    if (!pick_game(argc, argv) && !missing_screen(argc, argv)) {
        return 1;
    }
    if (window != NULL) {
        SDL_SetWindowTitle(window, game_title());
    }
    rd_quality(config_get("render"));   /* CVS2_RDQUALITY overrides it */
#ifdef CVS2_SDL3
    view_settings();
#endif
    input_init();
    if (window == NULL && !open_window()) {
        char text[300];
        snprintf(text, sizeof text, "No window: %s", SDL_GetError());
        sdl_stop(text);
        return 1;
    }
    if (frames_left < 0 || getenv("CVS2_FL_AUDIO")) {
        sdl_audio_open();
    }
    host_keep_start();
    rd_begin_frame();
    if (!start_game()) {
        not_started();
        return 1;
    }
    while (!quit) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (test_run) {
                quit |= e.type == SDL_EVENT_QUIT;
                continue;
            }
            input_event(&e);
            if (window_key(&e)) {
                continue;
            }
            if (menu_event(&e)) {
                continue;
            }
            if (e.type == SDL_EVENT_QUIT || (e.type == SDL_EVENT_KEY_DOWN && key_sym(&e) == SDLK_ESCAPE)) {
                quit = 1;
            }
            if (e.type == SDL_EVENT_KEY_DOWN && key_sym(&e) == SDLK_F9 && !e.key.repeat) {
                switch_req = 1;
            }
        }
#ifdef __vita__
        quit |= vita_quit_held();     /* SELECT + START held */
#endif
        if (menu_active()) {
            present_menu();
            continue;
        }
        read_input();
        if (switch_req) {
            switch_req = 0;
            gpu_restart(1);
            sdl_save_flush();
            if (!switch_game()) {
                not_started();
                quit = 1;
                continue;
            }
            gpu_restart(0);
            rd_quality(config_get("render"));   /* reset by the switch */
            SDL_SetWindowTitle(window, game_title());
            rd_begin_frame();
        }
        {
            Uint64 start = SDL_GetPerformanceCounter(), presenting = present_ticks;
            naomi_run_frame();
            sdl_audio_frame();
            /* the arcade's test program, or the game again after it: the host's layers and the programs as they
               started */
            if (naomi_jump() != NULL) {
                const HOST_PROGRAM* next = naomi_jump();
                host_log("frame %u: %s", presented, next->test ? "the test program" : "the game again");
                gpu_restart(1);
                sdl_save_flush();
                host_restart();
                gpu_restart(0);
                rd_quality(config_get("render"));
                rd_begin_frame();
                host_keep_program(next);
                if (!naomi_init(next, game_path())) {
                    not_started();
                    quit = 1;
                    continue;
                }
                test_release = 1;
            }
            game_ticks += SDL_GetPerformanceCounter() - start - (present_ticks - presenting);
            if (getenv("CVS2_FRAMELOG")) {
                static FILE* f;
                static uint32_t last_hash;
                double ms = 1000.0 / (double)SDL_GetPerformanceFrequency();
                if (f == NULL) {
                    f = fopen(getenv("CVS2_FRAMELOG"), "w");
                    fprintf(f, "frame game_ms draw_ms gd_ms gd_kb sync req open tex_calls conv conv_ms same hash wall_ms\n");
                }
                fprintf(f, "%u %.3f %.3f %.3f %u %u %u %u %u %u %.3f %d %08X %.3f\n", presented,
                        (double)(SDL_GetPerformanceCounter() - start - (present_ticks - presenting)) * ms,
                        (double)fl_draw * ms, fl.gd_ns / 1e6, fl.gd_bytes >> 10, fl.gd_sync, fl.gd_req, fl.gd_open,
                        fl.tex_calls, fl.tex_conv, fl.conv_ns / 1e6, fl_hash == last_hash, fl_hash, (double)SDL_GetPerformanceCounter() * ms);
                last_hash = fl_hash;
                memset(&fl, 0, sizeof fl);
            }
        }
        if ((frames_left > 0 && --frames_left == 0) || hunt_done) {
            quit = 1;
        }
    }
    save_window();
    sdl_save_flush();
    snd_close();
    sdl_audio_close();
    host_stub_report();
#ifdef CVS2_SDL3
    if (gpu) {
        SDL_DestroyRenderer(renderer);
        rd_gpu_quit();
        SDL_DestroyGPUDevice(gpu);
    }
#endif
    SDL_Quit();
    return 0;
}
