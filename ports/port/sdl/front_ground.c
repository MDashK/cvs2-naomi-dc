/*
 * front_ground.c  The handhelds' ground: the project's own picture of yellow diamonds on black lines
 * (port/data/art/background.png), scaled to cover the screen when the port is built (port/tools/art.py c-ground).
 */

#include "front_art.h"
#include "front_ground.h"

void front_background(FRONT_PLOT plot, void* to, int x0, int y0, int w, int h, int ix, int iy) {
    int x, y;
    for (y = 0; y < h; y++) {
        const unsigned char* row = front_ground_amount + (iy + y) % FRONT_GROUND_H * FRONT_GROUND_W;
        for (x = 0; x < w; x++) {
            uint32_t a = row[(ix + x) % FRONT_GROUND_W];
            uint32_t rgb = ((FRONT_GROUND_RGB >> 16 & 255) * a / 255) << 16 |
                           ((FRONT_GROUND_RGB >> 8 & 255) * a / 255) << 8 | (FRONT_GROUND_RGB & 255) * a / 255;
            plot(to, x0 + x, y0 + y, rgb, 255);
        }
    }
}

void front_shade(FRONT_PLOT plot, void* to, int x0, int y0, int w, int h) {
    int x, y;
    for (y = y0; y < y0 + h; y++) {
        for (x = x0; x < x0 + w; x++) {
            plot(to, x, y, 0, 200);
        }
    }
}
