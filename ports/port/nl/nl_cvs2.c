/*
 * nl_cvs2.c  What CvS2's NAOMI library has beyond the port's shared layers: the system set-up
 * the renderer has no use for, the lights, which the models take one of, and the multi-light model put
 * From the first Capcom vs. SNK 2 port (port/nl/nl_cvs2.c).
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "naomi_host.h"
#include "nl_port.h"

typedef struct {
    float x, y, z;
} NLV3;

typedef struct {
    float a, r, g, b;
} NLCOLOR;

void nlObjPutSetLightDirectionV(const NLV3* v);
void nlObjPutSetGlobalAmbience(float amb);
void nlObjPutSetTrnslMode(int src, int dst);
void nlObjPutUseViewMatrix(int* obj);
void nlObjPutUseViewMatrixTrnsl(int* obj, float trnsl);

/* the system: the vertex buffers, the latency, the metrics */
int nlCreateVertexBuffer(int op, int opmod, int tr, int trmod) {
    (void)op, (void)opmod, (void)tr, (void)trmod;
    return 0;
}

void nlSysCreatePunchBuffer(int size) {
    (void)size;
}

void nlSysMetricsInit(void) {
}

void nlSysSetAutoSortMode(int32_t on) {
    (void)on;
}

void nlSysSetDirectListTypeLatency2V(int list) {
    (void)list;
}

void nlSysSetTextureSize(int size) {
    (void)size;
}

void nlSysSetTimeOutCount(int vtx, int rnd) {
    (void)vtx, (void)rnd;
}

void nlSysSetVertexBufferBaseAddress(void* base) {
    (void)base;
}

void nlSysUseLatency2V(void) {
}

void nlSetBorderColor(uint32_t color) {
    (void)color;
}

void nlSetFilterMode(int32_t mode) {
    (void)mode;
}

/* the blend of the see-through models and strips drawn after it (the TSP's source and destination instructions) */
void nlSetTrnslMode(int32_t src, int32_t dst) {
    nlObjPutSetTrnslMode(src, dst);
    nl_strip_trnsl_mode(src, dst);
}

/* the lights: light 0's direction and the ambient light are the models' one light */
void nlLightInit(void) {
}

void nlLightMode(int mode) {
    (void)mode;
}

void nlLightSwitch(int no, int on) {
    (void)no, (void)on;
}

void nlLightType(int no, int type) {
    (void)no, (void)type;
}

void nlLightViewTrans(void) {
}

void nlLightDir(int no, float x, float y, float z) {
    if (no == 0) {
        NLV3 v = { x, y, z };
        nlObjPutSetLightDirectionV(&v);
    }
}

void nlLightDiffuse(int no, const NLCOLOR* col) {
    (void)no, (void)col;
}

void nlLightGlobalAmbient(const NLCOLOR* col) {
    nlObjPutSetGlobalAmbience((col->r + col->g + col->b) / 3.0f);
}

/* the multi-light put, and its intensity */
void nlObjPutMLUseViewMatrix(int* obj) {
    nlObjPutUseViewMatrix(obj);
}

void nlObjPutMLUseViewMatrixTrnsl(int* obj, float trnsl) {
    nlObjPutUseViewMatrixTrnsl(obj, trnsl);
}

void nlObjPutMvInit(int intensity) {
    (void)intensity;
}

void nlObjPutMvSetIntensity(int intensity) {
    (void)intensity;
}

void nlObjPutMvSetMode(int mode) {
    (void)mode;
}

/* The common textures' places and surfaces (nlcmntex's), which char_tex.c reads to write a fighter's cells
   straight into a strip texture's surface. A strip texture's surface is a copy of its source, as the texture
   memory holds it; a write there loads it again. */
typedef struct {
    int32_t loaded;
    int32_t slot;
} NLTEXLOAD;

typedef struct {
    uint32_t type;
    uint32_t unk_04[5];
    uint32_t flags;         /* 0x80000000 clear: it may be written */
    uint32_t* surface;
    int32_t unk_20[2];
    int32_t status;         /* 0 when its surface is made */
    uint32_t unk_2c[4];
} NLTEXPARAM;

int nl_trace;

static NLTEXLOAD loadflag[NL_MAX_TEX];
static NLTEXPARAM param[NL_MAX_TEX];
static size_t surface_bytes[NL_MAX_TEX];
NLTEXLOAD* nl_texture_loadflag = loadflag;
NLTEXPARAM* nl_texture_param = param;

static size_t source_size(int type, int w, int h) {
    switch (type >> 8 & 0xff) {
    case 5: return (size_t)w * h / 2;       /* 4-bit palette */
    case 7: return (size_t)w * h;           /* 8-bit palette */
    case 1:
    case 0xd:
    case 9: return (size_t)w * h * 2;
    default: return 0;
    }
}

/* nlDispStripLoadTexture's texture, loaded (nl_strip.c) */
void nl_surface_made(int index, const NLthd* thd) {
    size_t n = source_size(thd->type, thd->width, thd->height);
    NLTEXPARAM* p = &param[index];
    if (n == 0 || index < 0 || index >= NL_MAX_TEX) {
        return;
    }
    if (surface_bytes[index] != n) {
        free(p->surface);
        p->surface = malloc(n);
        surface_bytes[index] = p->surface != NULL ? n : 0;
    }
    if (p->surface == NULL) {
        loadflag[index].loaded = 0;
        return;
    }
    memcpy(p->surface, thd->address, n);
    p->type = (uint32_t)thd->type;
    p->flags = 0;
    p->status = 0;
    loadflag[index].loaded = 1;
    loadflag[index].slot = index;
}

void nl_surface_freed(int index) {
    if (index >= 0 && index < NL_MAX_TEX) {
        loadflag[index].loaded = 0;
    }
}

/* at a restart: the copies given back */
void nl_surface_free_all(void) {
    int i;
    for (i = 0; i < NL_MAX_TEX; i++) {
        free(param[i].surface);
        param[i].surface = NULL;
        surface_bytes[i] = 0;
        loadflag[i].loaded = 0;
    }
}

int32_t kmyCopyToTextureRom(uint32_t* dst, const void* src, int32_t size, int32_t mode) {
    uint8_t* d = (uint8_t*)dst;
    int i;
    (void)mode;
    for (i = 0; i < NL_MAX_TEX; i++) {
        uint8_t* s = (uint8_t*)param[i].surface;
        if (loadflag[i].loaded && s != NULL && d >= s && d + size <= s + surface_bytes[i]) {
            memcpy(d, src, (size_t)size);
            nl_tex_reload_part(&nl_tex[i], s, (size_t)(d - s), (size_t)size);
            return 0;
        }
    }
    host_log("kmyCopyToTextureRom: %p is no strip texture's", (void*)dst);
    return -1;
}
