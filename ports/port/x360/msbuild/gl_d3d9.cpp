/*
 * gl_d3d9.cpp  The OpenGL 1.4 fixed function rd_gl1 draws with (port/render/rd_gl1.c), over the Xbox 360's D3D9
 * (Xenos has shaders only): three texture units with GL_COMBINE (shaders/gl1.hlsl), client arrays and a buffer
 * object, and the video device itself (plat_video_open, plat_present, plat_gl_proc in x360_plat.h).
 *
 * rd_gl1 is in the little-endian world (tools/x360/cc_le.py): every array and value it hands over through a pointer
 * is little-endian (floats, shorts, the texels as 16- or 32-bit words), and what is written back for it (glGenTextures,
 * glGetIntegerv) is stored so. The textures use Xenos formats with GPUENDIAN_NONE, whose texels go up byte for byte;
 * the vertices are made native while they are interleaved (a user-pointer draw's declaration has no endian of its
 * own); the indices are D3DFMT_LE_INDEX16.
 *
 * State is kept here and applied at each draw. GL's viewport and scissor count from the bottom.
 */

#include <xtl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "../x360_plat.h"
#include "shaders/gl1_ps.h"
#include "shaders/gl1_vs.h"
#include "shaders/gl1_combos.h"

extern "C" void host_log(const char* fmt, ...);

typedef unsigned int GLenum;
typedef unsigned int GLuint;
typedef int GLint;
typedef int GLsizei;
typedef float GLfloat;
typedef unsigned char GLboolean;
typedef unsigned int GLbitfield;
typedef double GLclampd;

enum {
    GL_POINTS = 0, GL_LINES = 1, GL_LINE_STRIP = 3, GL_TRIANGLES = 4, GL_TRIANGLE_STRIP = 5, GL_TRIANGLE_FAN = 6,
    GL_QUADS = 7,
    GL_NEVER = 0x0200, GL_ALWAYS = 0x0207,
    GL_ZERO = 0, GL_ONE = 1, GL_SRC_COLOR = 0x0300, GL_ONE_MINUS_SRC_COLOR = 0x0301, GL_SRC_ALPHA = 0x0302,
    GL_ONE_MINUS_SRC_ALPHA = 0x0303, GL_DST_ALPHA = 0x0304, GL_ONE_MINUS_DST_ALPHA = 0x0305, GL_DST_COLOR = 0x0306,
    GL_ONE_MINUS_DST_COLOR = 0x0307, GL_SRC_ALPHA_SATURATE = 0x0308,
    GL_CULL_FACE = 0x0B44, GL_DEPTH_TEST = 0x0B71, GL_ALPHA_TEST = 0x0BC0, GL_BLEND = 0x0BE2, GL_SCISSOR_TEST = 0x0C11,
    GL_TEXTURE_2D = 0x0DE1,
    GL_UNPACK_ROW_LENGTH = 0x0CF2, GL_MAX_TEXTURE_SIZE = 0x0D33, GL_ALPHA_BITS = 0x0D55, GL_DEPTH_BITS = 0x0D56,
    GL_UNSIGNED_BYTE = 0x1401, GL_UNSIGNED_SHORT = 0x1403, GL_UNSIGNED_INT = 0x1405, GL_FLOAT = 0x1406,
    GL_MODELVIEW = 0x1700, GL_PROJECTION = 0x1701, GL_TEXTURE = 0x1702,
    GL_RGB = 0x1907, GL_RGBA = 0x1908,
    GL_VENDOR = 0x1F00, GL_RENDERER = 0x1F01, GL_VERSION = 0x1F02, GL_EXTENSIONS = 0x1F03,
    GL_REPLACE = 0x1E01, GL_MODULATE = 0x2100, GL_DECAL = 0x2101, GL_ADD = 0x0104,
    GL_TEXTURE_ENV_MODE = 0x2200, GL_TEXTURE_ENV_COLOR = 0x2201, GL_TEXTURE_ENV = 0x2300,
    GL_NEAREST = 0x2600, GL_LINEAR = 0x2601, GL_NEAREST_MIPMAP_NEAREST = 0x2700, GL_LINEAR_MIPMAP_NEAREST = 0x2701,
    GL_NEAREST_MIPMAP_LINEAR = 0x2702, GL_LINEAR_MIPMAP_LINEAR = 0x2703,
    GL_TEXTURE_MAG_FILTER = 0x2800, GL_TEXTURE_MIN_FILTER = 0x2801, GL_TEXTURE_WRAP_S = 0x2802,
    GL_TEXTURE_WRAP_T = 0x2803, GL_CLAMP = 0x2900, GL_REPEAT = 0x2901,
    GL_UNSIGNED_SHORT_4_4_4_4 = 0x8033, GL_UNSIGNED_SHORT_5_5_5_1 = 0x8034,
    GL_VERTEX_ARRAY = 0x8074, GL_COLOR_ARRAY = 0x8076, GL_TEXTURE_COORD_ARRAY = 0x8078,
    GL_CLAMP_TO_EDGE = 0x812F, GL_TEXTURE_MAX_LEVEL = 0x813D,
    GL_UNSIGNED_SHORT_5_6_5 = 0x8363, GL_UNSIGNED_SHORT_4_4_4_4_REV = 0x8365, GL_UNSIGNED_SHORT_1_5_5_5_REV = 0x8366,
    GL_MIRRORED_REPEAT = 0x8370,
    GL_TEXTURE0 = 0x84C0, GL_MAX_TEXTURE_UNITS = 0x84E2, GL_SUBTRACT = 0x84E7,
    GL_TEXTURE_FILTER_CONTROL = 0x8500, GL_TEXTURE_LOD_BIAS = 0x8501,
    GL_COMBINE = 0x8570, GL_COMBINE_RGB = 0x8571, GL_COMBINE_ALPHA = 0x8572, GL_ADD_SIGNED = 0x8574,
    GL_INTERPOLATE = 0x8575, GL_CONSTANT = 0x8576, GL_PRIMARY_COLOR = 0x8577, GL_PREVIOUS = 0x8578,
    GL_SOURCE0_RGB = 0x8580, GL_SOURCE0_ALPHA = 0x8588, GL_OPERAND0_RGB = 0x8590, GL_OPERAND0_ALPHA = 0x8598,
    GL_ARRAY_BUFFER = 0x8892,
    GL_COLOR_BUFFER_BIT = 0x4000, GL_DEPTH_BUFFER_BIT = 0x0100, GL_STENCIL_BUFFER_BIT = 0x0400,
};

#define UNITS 3

/* Xenos formats read byte for byte (the texels as little-endian words, as rd_gl1 writes them) */
#define LE_FMT(gpu, swz) ((D3DFORMAT)MAKELINFMT(MAKED3DFMT(gpu, GPUENDIAN_NONE, TRUE, GPUSIGN_ALL_UNSIGNED, \
                                                           GPUNUMFORMAT_FRACTION, swz)))
#define LE_ABGR8 LE_FMT(GPUTEXTUREFORMAT_8_8_8_8, GPUSWIZZLE_ABGR)
#define LE_R5G6B5 LE_FMT(GPUTEXTUREFORMAT_5_6_5, GPUSWIZZLE_ORGB)
#define LE_A1R5G5B5 LE_FMT(GPUTEXTUREFORMAT_1_5_5_5, GPUSWIZZLE_ARGB)
#define LE_A4R4G4B4 LE_FMT(GPUTEXTUREFORMAT_4_4_4_4, GPUSWIZZLE_ARGB)

/* ---- little-endian helpers ---- */

static inline unsigned le16(const unsigned char* p) {
    return p[0] | (p[1] << 8);
}
static inline unsigned le32(const unsigned char* p) {
    return p[0] | (p[1] << 8) | (p[2] << 16) | ((unsigned)p[3] << 24);
}
static inline void put_le32(void* q, unsigned v) {
    unsigned char* p = (unsigned char*)q;
    p[0] = (unsigned char)v, p[1] = (unsigned char)(v >> 8), p[2] = (unsigned char)(v >> 16), p[3] = (unsigned char)(v >> 24);
}
static inline float lef(const unsigned char* p) {
    unsigned v = le32(p);
    float f;
    memcpy(&f, &v, 4);
    return f;
}

/* ---- the device ---- */

static IDirect3D9* s_d3d;
static IDirect3DDevice9* s_dev;
static int s_bb_w = 1280, s_bb_h = 720;
static IDirect3DVertexDeclaration9* s_decl;
static IDirect3DVertexShader9* s_vs;
static IDirect3DPixelShader9* s_ps;
static IDirect3DTexture9* s_white;

struct Vtx {
    float pos[4];
    float uv[UNITS][2];
    D3DCOLOR col;
};

/* ---- textures ---- */

struct Tex {
    IDirect3DTexture9* t;
    int w, h, bpp, max_level;
    D3DFORMAT fmt;
    DWORD minf, magf, wraps, wrapt;
    Tex() : t(NULL), w(0), h(0), bpp(4), max_level(1000), fmt(D3DFMT_UNKNOWN), minf(D3DTEXF_LINEAR),
            magf(D3DTEXF_LINEAR), wraps(D3DTADDRESS_WRAP), wrapt(D3DTADDRESS_WRAP) {}
};
static std::vector<Tex> s_tex(1);       /* id 0: none */
static std::vector<GLuint> s_free_ids;

/* ---- state ---- */

struct Env {
    GLenum mode, crgb, calpha, srgb[3], orgb[3], sa[3], oa[3];
    float color[4];
};

static struct {
    bool blend, alpha, depth, cull, scissor;
    bool tex2d[UNITS];
    GLuint bound[UNITS];
    Env env[UNITS];
    int active, client;
    GLenum bsrc, bdst, afunc, dfunc;
    float aref;
    bool dmask;
    float clear[4], cleardepth;
    int vp[4], sc[4];
    int row_length;
    GLenum matrix_mode;
    float proj[16], model[16];
    bool mvp_dirty;
} g;

struct Arr {
    bool on;
    int size;
    GLenum type;
    int stride;
    const unsigned char* p;
};
static Arr s_va, s_ca, s_ta[UNITS];
static std::vector<Vtx> s_verts;

/* buffer objects: a copy kept here; a pointer given while one is bound is an offset into it */
static std::vector<std::vector<unsigned char> > s_bufs(1);
static GLuint s_array_buffer;

static struct {
    unsigned draws, verts, uploads, upload_kb, frames, renewed, general;
    uint64_t us_gather, us_draw, us_upload, us_state;
} s_st;

static void state_reset(void);

/* a texture the GPU may still read, let go once it is done (plat_present looks) */
static std::vector<IDirect3DTexture9*> s_dead;

static void let_go(IDirect3DTexture9* t) {
    if (t != NULL) {
        s_dead.push_back(t);
    }
}

/* each texture environment's own pixel shader (shaders/gl1_combos.h, tools/x360/gen_combos.py), by its name */
static std::map<std::string, IDirect3DPixelShader9*> s_combos;
static std::set<std::string> s_told;

static float s_pk[UNITS][16][4];        /* the pixel shader's constants as last set, a unit's 16 registers */
static bool s_pk_valid[UNITS];

static void identity(float* m) {
    memset(m, 0, 16 * sizeof *m);
    m[0] = m[5] = m[10] = m[15] = 1.0f;
}

static void env_default(Env& e) {
    e.mode = GL_MODULATE;
    e.crgb = e.calpha = GL_MODULATE;
    e.srgb[0] = GL_TEXTURE, e.srgb[1] = GL_PREVIOUS, e.srgb[2] = GL_CONSTANT;
    e.sa[0] = GL_TEXTURE, e.sa[1] = GL_PREVIOUS, e.sa[2] = GL_CONSTANT;
    e.orgb[0] = e.orgb[1] = GL_SRC_COLOR, e.orgb[2] = GL_SRC_ALPHA;
    e.oa[0] = e.oa[1] = e.oa[2] = GL_SRC_ALPHA;
    e.color[0] = e.color[1] = e.color[2] = e.color[3] = 0.0f;
}

/* ---- the device's start (x360_plat.h) ---- */

extern "C" int plat_video_open(void) {
    D3DPRESENT_PARAMETERS pp;
    if (s_dev != NULL) {
        return 1;
    }
    s_d3d = Direct3DCreate9(D3D_SDK_VERSION);
    if (s_d3d == NULL) {
        return 0;
    }
    memset(&pp, 0, sizeof pp);
    pp.BackBufferWidth = s_bb_w;
    pp.BackBufferHeight = s_bb_h;
    pp.BackBufferFormat = D3DFMT_A8R8G8B8;
    pp.BackBufferCount = 1;
    pp.EnableAutoDepthStencil = TRUE;
    pp.AutoDepthStencilFormat = D3DFMT_D24S8;
    pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    pp.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
    if (FAILED(s_d3d->CreateDevice(0, D3DDEVTYPE_HAL, NULL, D3DCREATE_HARDWARE_VERTEXPROCESSING, &pp, &s_dev))) {
        host_log("gl_d3d9: CreateDevice failed");
        return 0;
    }
    D3DVERTEXELEMENT9 el[] = {
        { 0, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0 },
        { 0, 16, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0 },
        { 0, 24, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1 },
        { 0, 32, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 2 },
        { 0, 40, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0 },
        D3DDECL_END()
    };
    if (FAILED(s_dev->CreateVertexDeclaration(el, &s_decl)) ||
        FAILED(s_dev->CreateVertexShader((const DWORD*)g_gl1VS, &s_vs)) ||
        FAILED(s_dev->CreatePixelShader((const DWORD*)g_gl1PS, &s_ps))) {
        host_log("gl_d3d9: the shaders or the vertex declaration could not be made");
        return 0;
    }
    /* a white texel for the units with no texture of their own */
    if (SUCCEEDED(s_dev->CreateTexture(1, 1, 1, 0, LE_ABGR8, 0, &s_white, NULL))) {
        D3DLOCKED_RECT lr;
        if (SUCCEEDED(s_white->LockRect(0, &lr, NULL, 0))) {
            memset(lr.pBits, 0xFF, 4);
            s_white->UnlockRect(0);
        }
    }
    memset(&g, 0, sizeof g);
    for (int u = 0; u < UNITS; u++) {
        env_default(g.env[u]);
    }
    g.bsrc = GL_ONE, g.bdst = GL_ZERO, g.afunc = GL_ALWAYS, g.dfunc = 0x0201 /* GL_LESS */;
    g.dmask = true;
    g.cleardepth = 1.0f;
    g.vp[2] = s_bb_w, g.vp[3] = s_bb_h;
    g.matrix_mode = GL_MODELVIEW;
    identity(g.proj);
    identity(g.model);
    g.mvp_dirty = true;
    s_dev->SetRenderState(D3DRS_HALFPIXELOFFSET, TRUE);     /* pixel centres as in GL */
    for (int i = 0; g_gl1_combos[i].key != NULL; i++) {
        IDirect3DPixelShader9* ps = NULL;
        if (SUCCEEDED(s_dev->CreatePixelShader(g_gl1_combos[i].code, &ps))) {
            s_combos[g_gl1_combos[i].key] = ps;
        }
    }
    host_log("gl_d3d9: %dx%d, D3D9 on Xenos; %u texture environments with shaders of their own", s_bb_w, s_bb_h,
             (unsigned)s_combos.size());
    return 1;
}

/* the 360's device belongs to a thread at a time: the drawing thread (main_x360.c's pipe) takes it from the one that
   made it, and gives it back when it stops */
extern "C" void plat_video_give(void) {
    s_dev->ReleaseThreadOwnership();
}

extern "C" void plat_video_take(void) {
    s_dev->AcquireThreadOwnership();
    state_reset();
}

extern "C" int plat_screen_w(void) {
    return s_bb_w;
}

extern "C" int plat_screen_h(void) {
    return s_bb_h;
}

extern "C" void plat_present(void) {
    if (++s_st.frames % 600 == 0) {
        host_log("gl_d3d9: 600 frames: %u draws (%u by the general shader), %u vertices, %u uploads (%u KB, %u into a "
                 "new texture); a frame: gather %.2f, draws %.2f, uploads %.2f, state %.2f ms",
                 s_st.draws, s_st.general, s_st.verts, s_st.uploads, s_st.upload_kb, s_st.renewed,
                 s_st.us_gather / 600000.0, s_st.us_draw / 600000.0, s_st.us_upload / 600000.0,
                 s_st.us_state / 600000.0);
        memset(&s_st, 0, sizeof s_st);
        s_st.frames = 600;
    }
    for (size_t i = 0; i < s_dead.size();) {
        if (!s_dead[i]->IsBusy()) {
            s_dead[i]->Release();
            s_dead[i] = s_dead.back();
            s_dead.pop_back();
        } else {
            i++;
        }
    }
    s_dev->Present(NULL, NULL, NULL, NULL);
    state_reset();
}

/* ---- textures ---- */

extern "C" void glGenTextures(GLsizei n, GLuint* out) {
    for (int i = 0; i < n; i++) {
        GLuint id;
        if (!s_free_ids.empty()) {
            id = s_free_ids.back();
            s_free_ids.pop_back();
        } else {
            s_tex.push_back(Tex());
            id = (GLuint)(s_tex.size() - 1);
        }
        put_le32(out + i, id);      /* into little-endian memory */
    }
}

extern "C" void glDeleteTextures(GLsizei n, const GLuint* ids) {
    for (int i = 0; i < n; i++) {
        unsigned id = le32((const unsigned char*)(ids + i));
        if (id != 0 && id < s_tex.size()) {
            let_go(s_tex[id].t);
            s_tex[id] = Tex();
            s_free_ids.push_back(id);
            for (int u = 0; u < UNITS; u++) {
                if (g.bound[u] == id) {
                    g.bound[u] = 0;
                }
            }
        }
    }
}

extern "C" void glBindTexture(GLenum, GLuint t) {
    g.bound[g.active] = t < s_tex.size() ? t : 0;
}

extern "C" void glTexParameteri(GLenum, GLenum pname, GLint v) {
    Tex& t = s_tex[g.bound[g.active]];
    DWORD f = v == GL_NEAREST || v == GL_NEAREST_MIPMAP_NEAREST || v == GL_NEAREST_MIPMAP_LINEAR ? D3DTEXF_POINT
                                                                                               : D3DTEXF_LINEAR;
    DWORD a = v == GL_CLAMP_TO_EDGE || v == GL_CLAMP ? D3DTADDRESS_CLAMP
              : v == GL_MIRRORED_REPEAT              ? D3DTADDRESS_MIRROR
                                                     : D3DTADDRESS_WRAP;
    if (pname == GL_TEXTURE_MIN_FILTER) {
        t.minf = f;
    } else if (pname == GL_TEXTURE_MAG_FILTER) {
        t.magf = f;
    } else if (pname == GL_TEXTURE_WRAP_S) {
        t.wraps = a;
    } else if (pname == GL_TEXTURE_WRAP_T) {
        t.wrapt = a;
    } else if (pname == GL_TEXTURE_MAX_LEVEL) {
        t.max_level = v;
    }
}

extern "C" void glPixelStorei(GLenum pname, GLint v) {
    if (pname == GL_UNPACK_ROW_LENGTH) {
        g.row_length = v;
    }
}

/* texels written. The 360 does not keep the CPU and the GPU apart: a texture the GPU may still read is not waited
   for. Given new texels whole, it is replaced by a new one (the old let go once the GPU is done); a part of one (an
   atlas's slot) is written where it is, as that part is not in a draw still to come */
static void upload(Tex& t, int x, int y, int w, int h, const unsigned char* px) {
    D3DLOCKED_RECT lr;
    RECT r = { x, y, x + w, y + h };
    int stride = (g.row_length ? g.row_length : w) * t.bpp;
    uint64_t t0 = plat_time_us();
    s_st.uploads++;
    s_st.upload_kb += (unsigned)(w * h * t.bpp) >> 10;
    if (x == 0 && y == 0 && w == t.w && h == t.h && t.t->IsBusy()) {
        IDirect3DTexture9* fresh = NULL;
        if (SUCCEEDED(s_dev->CreateTexture(t.w, t.h, 1, 0, t.fmt, 0, &fresh, NULL))) {
            let_go(t.t);
            t.t = fresh;
            s_st.renewed++;
        }
    }
    if (FAILED(t.t->LockRect(0, &lr, &r, 0))) {
        return;
    }
    for (int row = 0; row < h; row++) {
        unsigned char* d = (unsigned char*)lr.pBits + row * lr.Pitch;
        if (px == NULL) {
            memset(d, 0, w * t.bpp);
        } else {
            memcpy(d, px + row * stride, w * t.bpp);
        }
    }
    t.t->UnlockRect(0);
    s_st.us_upload += plat_time_us() - t0;
}

/* level 0 only, for now: a mip level is dropped (the texture is drawn from its largest) */
extern "C" void glTexImage2D(GLenum, GLint level, GLint, GLsizei w, GLsizei h, GLint, GLenum format, GLenum type,
                             const void* pixels) {
    GLuint id = g.bound[g.active];
    if (level != 0 || id == 0) {
        return;
    }
    Tex& t = s_tex[id];
    D3DFORMAT fmt = LE_ABGR8;
    int bpp = 4;
    if (type == GL_UNSIGNED_SHORT_5_6_5) {
        fmt = LE_R5G6B5, bpp = 2;
    } else if (type == GL_UNSIGNED_SHORT_1_5_5_5_REV) {
        fmt = LE_A1R5G5B5, bpp = 2;
    } else if (type == GL_UNSIGNED_SHORT_4_4_4_4_REV) {
        fmt = LE_A4R4G4B4, bpp = 2;
    } else if (type != GL_UNSIGNED_BYTE || format != GL_RGBA) {
        static int told;
        if (!told++) {
            host_log("gl_d3d9: texture format %x/%x not handled", format, type);
        }
    }
    if (t.t == NULL || t.w != w || t.h != h || t.fmt != fmt) {
        let_go(t.t);
        t.t = NULL;
        if (FAILED(s_dev->CreateTexture(w, h, 1, 0, fmt, 0, &t.t, NULL))) {
            host_log("gl_d3d9: CreateTexture %dx%d failed", w, h);
            t.t = NULL;
            return;
        }
        t.w = w, t.h = h, t.fmt = fmt, t.bpp = bpp;
    }
    upload(t, 0, 0, w, h, (const unsigned char*)pixels);
}

extern "C" void glTexSubImage2D(GLenum, GLint level, GLint x, GLint y, GLsizei w, GLsizei h, GLenum, GLenum,
                                const void* pixels) {
    GLuint id = g.bound[g.active];
    if (level != 0 || id == 0 || s_tex[id].t == NULL) {
        return;
    }
    upload(s_tex[id], x, y, w, h, (const unsigned char*)pixels);
}

/* ---- the texture environment ---- */

static void env_set(GLenum pname, GLint v) {
    Env& e = g.env[g.active];
    if (pname == GL_TEXTURE_ENV_MODE) {
        e.mode = (GLenum)v;
    } else if (pname == GL_COMBINE_RGB) {
        e.crgb = (GLenum)v;
    } else if (pname == GL_COMBINE_ALPHA) {
        e.calpha = (GLenum)v;
    } else if (pname >= GL_SOURCE0_RGB && pname < GL_SOURCE0_RGB + 3) {
        e.srgb[pname - GL_SOURCE0_RGB] = (GLenum)v;
    } else if (pname >= GL_SOURCE0_ALPHA && pname < GL_SOURCE0_ALPHA + 3) {
        e.sa[pname - GL_SOURCE0_ALPHA] = (GLenum)v;
    } else if (pname >= GL_OPERAND0_RGB && pname < GL_OPERAND0_RGB + 3) {
        e.orgb[pname - GL_OPERAND0_RGB] = (GLenum)v;
    } else if (pname >= GL_OPERAND0_ALPHA && pname < GL_OPERAND0_ALPHA + 3) {
        e.oa[pname - GL_OPERAND0_ALPHA] = (GLenum)v;
    }
}

extern "C" void glTexEnvi(GLenum target, GLenum pname, GLint v) {
    if (target == GL_TEXTURE_ENV) {
        env_set(pname, v);
    }
}

extern "C" void glTexEnvf(GLenum target, GLenum pname, GLfloat v) {
    if (target == GL_TEXTURE_ENV) {
        env_set(pname, (GLint)v);
    }
    /* GL_TEXTURE_FILTER_CONTROL's LOD bias: no mip levels yet, nothing to bias */
}

extern "C" void glTexEnvfv(GLenum target, GLenum pname, const GLfloat* v) {
    if (target == GL_TEXTURE_ENV && pname == GL_TEXTURE_ENV_COLOR) {
        for (int i = 0; i < 4; i++) {
            g.env[g.active].color[i] = lef((const unsigned char*)(v + i));
        }
    }
}

static int src_slot(GLenum s) {
    switch (s) {
    case GL_CONSTANT:
        return 1;
    case GL_PRIMARY_COLOR:
        return 2;
    case GL_PREVIOUS:
        return 3;
    default:
        return 0;           /* GL_TEXTURE (and a unit's own, GL_TEXTUREn) */
    }
}

/* a function's weights over a0, a0 * a1, a1, a0 * a2 + a1 * (1 - a2), and its bias */
static void func_weights(GLenum f, float* w, float* bias) {
    w[0] = w[1] = w[2] = w[3] = 0;
    *bias = 0;
    switch (f) {
    case GL_REPLACE:
        w[0] = 1;
        break;
    case GL_ADD:
        w[0] = w[2] = 1;
        break;
    case GL_ADD_SIGNED:
        w[0] = w[2] = 1;
        *bias = -0.5f;
        break;
    case GL_SUBTRACT:
        w[0] = 1, w[2] = -1;
        break;
    case GL_INTERPOLATE:
        w[3] = 1;
        break;
    default:
        w[1] = 1;           /* GL_MODULATE */
        break;
    }
}

/* GL_MODULATE, GL_REPLACE, GL_DECAL and GL_ADD as the combinations they are */
static Env as_combine(Env e) {
    if (e.mode != GL_COMBINE) {
        Env c;
        env_default(c);
        c.color[0] = e.color[0], c.color[1] = e.color[1], c.color[2] = e.color[2], c.color[3] = e.color[3];
        c.srgb[0] = c.sa[0] = GL_TEXTURE;
        c.srgb[1] = c.sa[1] = GL_PREVIOUS;
        if (e.mode == GL_REPLACE) {
            c.crgb = c.calpha = GL_REPLACE;
        } else if (e.mode == GL_DECAL) {
            c.crgb = GL_INTERPOLATE, c.srgb[2] = GL_TEXTURE, c.orgb[2] = GL_SRC_ALPHA;
            c.calpha = GL_REPLACE, c.sa[0] = GL_PREVIOUS;
        } else if (e.mode == GL_ADD) {
            c.crgb = GL_ADD, c.calpha = GL_MODULATE;
        } else {
            c.crgb = c.calpha = GL_MODULATE;
        }
        e = c;
    }
    return e;
}

/* a unit's 16 registers for gl1.hlsl's unit_env */
static void unit_constants(int u, bool on, float k[16][4]) {
    Env e = as_combine(g.env[u]);
    memset(k, 0, 16 * 4 * sizeof(float));
    for (int i = 0; i < 3; i++) {
        k[i][src_slot(e.srgb[i])] = 1;
        k[3][i] = e.orgb[i] == GL_SRC_ALPHA || e.orgb[i] == GL_ONE_MINUS_SRC_ALPHA ? 1.0f : 0.0f;
        k[4][i] = e.orgb[i] == GL_ONE_MINUS_SRC_COLOR || e.orgb[i] == GL_ONE_MINUS_SRC_ALPHA ? 1.0f : 0.0f;
        k[7 + i][src_slot(e.sa[i])] = 1;
        k[10][i] = e.oa[i] == GL_ONE_MINUS_SRC_ALPHA ? 1.0f : 0.0f;
    }
    func_weights(e.crgb, k[5], &k[6][0]);
    func_weights(e.calpha, k[11], &k[6][1]);
    for (int i = 0; i < 4; i++) {
        k[12][i] = e.color[i];
    }
    k[13][0] = on ? 1.0f : 0.0f;
}

/* a unit's name, as tools/x360/gen_combos.py reads it: "-" when off, else FUNC:ARGS/FUNC:ARGS */
static int func_args(GLenum f) {
    return f == GL_REPLACE ? 1 : f == GL_INTERPOLATE ? 3 : 2;
}

static const char* func_name(GLenum f) {
    switch (f) {
    case GL_REPLACE:
        return "REP";
    case GL_ADD:
        return "ADD";
    case GL_ADD_SIGNED:
        return "ADDS";
    case GL_SUBTRACT:
        return "SUB";
    case GL_INTERPOLATE:
        return "INT";
    default:
        return "MOD";
    }
}

static void unit_key(int u, bool on, std::string& out) {
    static const char* const src = "TKPV";
    if (!on) {
        out += '-';
        return;
    }
    Env e = as_combine(g.env[u]);
    char b[96];
    int n = 0;
    n += sprintf(b + n, "%s:", func_name(e.crgb));
    for (int i = 0; i < func_args(e.crgb); i++) {
        int s = src_slot(e.srgb[i]);
        GLenum o = e.orgb[i];
        if (u == 0 && s == 3) {
            s = 2;          /* the first unit's previous is the primary colour */
        }
        n += sprintf(b + n, "%s%c%s", i ? "," : "", src[s],
                     o == GL_ONE_MINUS_SRC_COLOR ? "ic" : o == GL_SRC_ALPHA ? "a" : o == GL_ONE_MINUS_SRC_ALPHA ? "ia" : "c");
    }
    n += sprintf(b + n, "/%s:", func_name(e.calpha));
    for (int i = 0; i < func_args(e.calpha); i++) {
        int s = src_slot(e.sa[i]);
        if (u == 0 && s == 3) {
            s = 2;
        }
        n += sprintf(b + n, "%s%c%s", i ? "," : "", src[s], e.oa[i] == GL_ONE_MINUS_SRC_ALPHA ? "ia" : "a");
    }
    out += b;
}

/* ---- state ---- */

static bool* cap_flag(GLenum cap) {
    switch (cap) {
    case GL_TEXTURE_2D:
        return &g.tex2d[g.active];
    case GL_BLEND:
        return &g.blend;
    case GL_ALPHA_TEST:
        return &g.alpha;
    case GL_DEPTH_TEST:
        return &g.depth;
    case GL_CULL_FACE:
        return &g.cull;
    case GL_SCISSOR_TEST:
        return &g.scissor;
    }
    return NULL;
}

extern "C" void glEnable(GLenum cap) {
    if (bool* f = cap_flag(cap)) {
        *f = true;
    }
}

extern "C" void glDisable(GLenum cap) {
    if (bool* f = cap_flag(cap)) {
        *f = false;
    }
}

extern "C" void glBlendFunc(GLenum s, GLenum d) {
    g.bsrc = s, g.bdst = d;
}

extern "C" void glAlphaFunc(GLenum f, GLfloat ref) {
    g.afunc = f, g.aref = ref;
}

extern "C" void glDepthFunc(GLenum f) {
    g.dfunc = f;
}

extern "C" void glDepthMask(GLboolean m) {
    g.dmask = m != 0;
}

extern "C" void glShadeModel(GLenum) {
}

extern "C" void glHint(GLenum, GLenum) {
}

extern "C" void glMatrixMode(GLenum m) {
    g.matrix_mode = m;
}

extern "C" void glLoadIdentity(void) {
    if (g.matrix_mode == GL_PROJECTION) {
        identity(g.proj);
    } else if (g.matrix_mode == GL_MODELVIEW) {
        identity(g.model);
    }
    g.mvp_dirty = true;
}

extern "C" void glLoadMatrixf(const GLfloat* m) {
    float* to = g.matrix_mode == GL_PROJECTION ? g.proj : g.matrix_mode == GL_MODELVIEW ? g.model : NULL;
    if (to == NULL) {
        return;     /* the texture matrices stay the identity */
    }
    for (int i = 0; i < 16; i++) {
        to[i] = lef((const unsigned char*)(m + i));
    }
    g.mvp_dirty = true;
}

extern "C" void glClearColor(GLfloat r, GLfloat gg, GLfloat b, GLfloat a) {
    g.clear[0] = r, g.clear[1] = gg, g.clear[2] = b, g.clear[3] = a;
}

extern "C" void glClearDepth(GLclampd d) {
    g.cleardepth = (float)d;
}

extern "C" void glViewport(GLint x, GLint y, GLsizei w, GLsizei h) {
    g.vp[0] = x, g.vp[1] = y, g.vp[2] = w, g.vp[3] = h;
}

extern "C" void glScissor(GLint x, GLint y, GLsizei w, GLsizei h) {
    g.sc[0] = x, g.sc[1] = y, g.sc[2] = w, g.sc[3] = h;
}

extern "C" void glActiveTexture(GLenum t) {
    int u = (int)t - GL_TEXTURE0;
    g.active = u >= 0 && u < UNITS ? u : 0;
}

extern "C" void glClientActiveTexture(GLenum t) {
    int u = (int)t - GL_TEXTURE0;
    g.client = u >= 0 && u < UNITS ? u : 0;
}

static Arr* arr_of(GLenum a) {
    return a == GL_VERTEX_ARRAY ? &s_va : a == GL_COLOR_ARRAY ? &s_ca : a == GL_TEXTURE_COORD_ARRAY ? &s_ta[g.client] : NULL;
}

extern "C" void glEnableClientState(GLenum a) {
    if (Arr* p = arr_of(a)) {
        p->on = true;
    }
}

extern "C" void glDisableClientState(GLenum a) {
    if (Arr* p = arr_of(a)) {
        p->on = false;
    }
}

static const unsigned char* array_base(const void* p) {
    if (s_array_buffer != 0 && s_array_buffer < s_bufs.size()) {
        return s_bufs[s_array_buffer].empty() ? NULL : &s_bufs[s_array_buffer][0] + (size_t)p;
    }
    return (const unsigned char*)p;
}

static void set_array(Arr& a, GLint size, GLenum type, GLsizei stride, const void* p) {
    a.size = size, a.type = type, a.stride = stride, a.p = array_base(p);
}

extern "C" void glVertexPointer(GLint size, GLenum type, GLsizei stride, const void* p) {
    set_array(s_va, size, type, stride, p);
}

extern "C" void glColorPointer(GLint size, GLenum type, GLsizei stride, const void* p) {
    set_array(s_ca, size, type, stride, p);
}

extern "C" void glTexCoordPointer(GLint size, GLenum type, GLsizei stride, const void* p) {
    set_array(s_ta[g.client], size, type, stride, p);
}

extern "C" void glGenBuffers(GLsizei n, GLuint* out) {
    for (int i = 0; i < n; i++) {
        s_bufs.push_back(std::vector<unsigned char>());
        put_le32(out + i, (unsigned)(s_bufs.size() - 1));
    }
}

extern "C" void glBindBuffer(GLenum target, GLuint b) {
    if (target == GL_ARRAY_BUFFER) {
        s_array_buffer = b < s_bufs.size() ? b : 0;
    }
}

extern "C" void glBufferData(GLenum target, long size, const void* data, GLenum) {
    if (target != GL_ARRAY_BUFFER || s_array_buffer == 0 || size <= 0) {
        return;
    }
    std::vector<unsigned char>& b = s_bufs[s_array_buffer];
    b.resize((size_t)size);
    if (data != NULL) {
        memcpy(&b[0], data, (size_t)size);
    }
}

/* ---- drawing ---- */

static D3DBLEND blend_of(GLenum f) {
    switch (f) {
    case GL_ZERO:
        return D3DBLEND_ZERO;
    case GL_ONE:
        return D3DBLEND_ONE;
    case GL_SRC_COLOR:
        return D3DBLEND_SRCCOLOR;
    case GL_ONE_MINUS_SRC_COLOR:
        return D3DBLEND_INVSRCCOLOR;
    case GL_SRC_ALPHA:
        return D3DBLEND_SRCALPHA;
    case GL_ONE_MINUS_SRC_ALPHA:
        return D3DBLEND_INVSRCALPHA;
    case GL_DST_ALPHA:
        return D3DBLEND_DESTALPHA;
    case GL_ONE_MINUS_DST_ALPHA:
        return D3DBLEND_INVDESTALPHA;
    case GL_DST_COLOR:
        return D3DBLEND_DESTCOLOR;
    case GL_ONE_MINUS_DST_COLOR:
        return D3DBLEND_INVDESTCOLOR;
    case GL_SRC_ALPHA_SATURATE:
        return D3DBLEND_SRCALPHASAT;
    }
    return D3DBLEND_ONE;
}

static D3DCMPFUNC cmp_of(GLenum f) {
    return (D3DCMPFUNC)(f - GL_NEVER + D3DCMP_NEVER);
}

static void window_rect(const int* v, RECT* r) {
    r->left = v[0], r->right = v[0] + v[2];
    r->top = s_bb_h - (v[1] + v[3]), r->bottom = s_bb_h - v[1];
    if (r->left < 0) r->left = 0;
    if (r->top < 0) r->top = 0;
    if (r->right > s_bb_w) r->right = s_bb_w;
    if (r->bottom > s_bb_h) r->bottom = s_bb_h;
}

static bool unit_on(int u) {
    return g.tex2d[u] && g.bound[u] != 0 && s_tex[g.bound[u]].t != NULL;
}

/* what the device was last given, so a draw sets only what changed (state_reset forgets it: a frame's start, a clear's
   viewport) */
enum { RS_SCISSOR, RS_BLEND, RS_SRC, RS_DST, RS_ATEST, RS_AREF, RS_AFUNC, RS_Z, RS_ZFUNC, RS_ZWRITE, RS_COUNT };
static const D3DRENDERSTATETYPE rs_type[RS_COUNT] = {
    D3DRS_SCISSORTESTENABLE, D3DRS_ALPHABLENDENABLE, D3DRS_SRCBLEND, D3DRS_DESTBLEND, D3DRS_ALPHATESTENABLE,
    D3DRS_ALPHAREF, D3DRS_ALPHAFUNC, D3DRS_ZENABLE, D3DRS_ZFUNC, D3DRS_ZWRITEENABLE,
};
static struct {
    bool valid;
    DWORD rs[RS_COUNT];
    D3DVIEWPORT9 vp;
    RECT sc;
    IDirect3DPixelShader9* ps;
    IDirect3DBaseTexture9* tex[UNITS];
    DWORD samp[UNITS][4];
    bool on[UNITS];
    Env env[UNITS];
    IDirect3DPixelShader9* combo;       /* the units' combination's shader, for on and env as above */
} s_dc;

static void state_reset(void) {
    s_dc.valid = false;
}

static inline void rs(int i, DWORD v) {
    if (!s_dc.valid || s_dc.rs[i] != v) {
        s_dc.rs[i] = v;
        s_dev->SetRenderState(rs_type[i], v);
    }
}

static void apply_state(void) {
    D3DVIEWPORT9 vp;
    RECT r;
    bool fresh = !s_dc.valid;
    s_st.draws++;
    if (fresh) {
        s_dev->SetVertexDeclaration(s_decl);
        s_dev->SetVertexShader(s_vs);
        s_dev->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
        s_dev->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        g.mvp_dirty = true;
        for (int u = 0; u < UNITS; u++) {
            s_pk_valid[u] = false;
        }
    }
    window_rect(g.vp, &r);
    vp.X = r.left, vp.Y = r.top, vp.Width = r.right - r.left, vp.Height = r.bottom - r.top;
    vp.MinZ = 0, vp.MaxZ = 1;
    if (fresh || memcmp(&vp, &s_dc.vp, sizeof vp) != 0) {
        s_dc.vp = vp;
        s_dev->SetViewport(&vp);
    }
    if (g.scissor) {
        window_rect(g.sc, &r);
        if (fresh || memcmp(&r, &s_dc.sc, sizeof r) != 0) {
            s_dc.sc = r;
            s_dev->SetScissorRect(&r);
        }
    }
    rs(RS_SCISSOR, g.scissor);
    rs(RS_BLEND, g.blend);
    if (g.blend) {
        rs(RS_SRC, blend_of(g.bsrc));
        rs(RS_DST, blend_of(g.bdst));
    }
    rs(RS_ATEST, g.alpha);
    if (g.alpha) {
        int ref = (int)(g.aref * 255.0f + 0.5f);
        rs(RS_AREF, ref < 0 ? 0 : ref > 255 ? 255 : ref);
        rs(RS_AFUNC, cmp_of(g.afunc));
    }
    rs(RS_Z, g.depth ? D3DZB_TRUE : D3DZB_FALSE);
    rs(RS_ZFUNC, cmp_of(g.dfunc));
    rs(RS_ZWRITE, g.depth && g.dmask);
    /* the units: their combination's shader and constants only when a unit went on or off or its environment changed */
    bool on[UNITS], env_changed = fresh;
    for (int u = 0; u < UNITS; u++) {
        on[u] = unit_on(u);
        if (on[u] != s_dc.on[u] || memcmp(&g.env[u], &s_dc.env[u], sizeof(Env)) != 0) {
            env_changed = true;
        }
    }
    if (env_changed) {
        std::string key;
        for (int u = 0; u < UNITS; u++) {
            if (u) {
                key += ' ';
            }
            unit_key(u, on[u], key);
            s_dc.on[u] = on[u];
            s_dc.env[u] = g.env[u];
        }
        std::map<std::string, IDirect3DPixelShader9*>::iterator it = s_combos.find(key);
        s_dc.combo = it != s_combos.end() ? it->second : s_ps;
        if (s_dc.combo == s_ps && s_told.insert(key).second) {
            host_log("gl_d3d9: combine %s", key.c_str());     /* for shaders/gl1_combos.txt */
        }
        for (int u = 0; u < UNITS; u++) {
            float k[16][4];
            unit_constants(u, on[u], k);
            if (!s_pk_valid[u] || memcmp(k, s_pk[u], 14 * 4 * sizeof(float)) != 0) {
                memcpy(s_pk[u], k, sizeof k);
                s_pk_valid[u] = true;
                s_dev->SetPixelShaderConstantF(u * 16, &k[0][0], 14);
            }
        }
    }
    if (s_dc.combo == s_ps) {
        s_st.general++;
    }
    if (fresh || s_dc.ps != s_dc.combo) {
        s_dc.ps = s_dc.combo;
        s_dev->SetPixelShader(s_dc.combo);
    }
    if (g.mvp_dirty) {
        /* the rows of projection x model-view, GL's matrices being column-major */
        float rows[4][4];
        for (int r4 = 0; r4 < 4; r4++) {
            for (int c = 0; c < 4; c++) {
                float sum = 0;
                for (int k = 0; k < 4; k++) {
                    sum += g.proj[k * 4 + r4] * g.model[c * 4 + k];
                }
                rows[r4][c] = sum;
            }
        }
        s_dev->SetVertexShaderConstantF(0, &rows[0][0], 4);
        g.mvp_dirty = false;
    }
    for (int u = 0; u < UNITS; u++) {
        IDirect3DBaseTexture9* t = s_white;
        DWORD samp[4] = { D3DTEXF_POINT, D3DTEXF_POINT, D3DTADDRESS_CLAMP, D3DTADDRESS_CLAMP };
        if (on[u]) {
            Tex& x = s_tex[g.bound[u]];
            t = x.t;
            samp[0] = x.minf, samp[1] = x.magf, samp[2] = x.wraps, samp[3] = x.wrapt;
        }
        if (fresh || s_dc.tex[u] != t) {
            s_dc.tex[u] = t;
            s_dev->SetTexture(u, t);
        }
        if (fresh || memcmp(samp, s_dc.samp[u], sizeof samp) != 0) {
            memcpy(s_dc.samp[u], samp, sizeof samp);
            s_dev->SetSamplerState(u, D3DSAMP_MINFILTER, samp[0]);
            s_dev->SetSamplerState(u, D3DSAMP_MAGFILTER, samp[1]);
            s_dev->SetSamplerState(u, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
            s_dev->SetSamplerState(u, D3DSAMP_ADDRESSU, samp[2]);
            s_dev->SetSamplerState(u, D3DSAMP_ADDRESSV, samp[3]);
        }
    }
    s_dc.valid = true;
}

static inline D3DCOLOR argb(const unsigned char* c) {
    return (D3DCOLOR)c[3] << 24 | (D3DCOLOR)c[0] << 16 | (D3DCOLOR)c[1] << 8 | c[2];
}

/* vertices [first, first + n) of the client arrays, interleaved and made native */
static void gather(int first, int n) {
    s_verts.resize(n);
    int vs = s_va.stride ? s_va.stride : s_va.size * 4;
    int cs = s_ca.stride ? s_ca.stride : 4;
    bool cc = s_ca.on && s_ca.p != NULL && s_ca.type == GL_UNSIGNED_BYTE;
    const unsigned char* tp[UNITS];
    int ts[UNITS];
    for (int u = 0; u < UNITS; u++) {
        tp[u] = s_ta[u].on && s_ta[u].p != NULL && unit_on(u) ? s_ta[u].p : NULL;
        ts[u] = s_ta[u].stride ? s_ta[u].stride : s_ta[u].size * 4;
    }
    for (int i = 0; i < n; i++) {
        Vtx& v = s_verts[i];
        int at = first + i;
        const unsigned char* p = s_va.p + at * vs;
        v.pos[0] = lef(p);
        v.pos[1] = lef(p + 4);
        v.pos[2] = s_va.size > 2 ? lef(p + 8) : 0.0f;
        v.pos[3] = s_va.size > 3 ? lef(p + 12) : 1.0f;
        for (int u = 0; u < UNITS; u++) {
            if (tp[u] != NULL) {
                const unsigned char* t = tp[u] + at * ts[u];
                v.uv[u][0] = lef(t);
                v.uv[u][1] = lef(t + 4);
            } else {
                v.uv[u][0] = v.uv[u][1] = 0.0f;
            }
        }
        v.col = cc ? argb(s_ca.p + at * cs) : 0xFFFFFFFFu;
    }
}

static bool prim_of(GLenum mode, int count, D3DPRIMITIVETYPE* pt, UINT* prims) {
    switch (mode) {
    case GL_TRIANGLES:
        *pt = D3DPT_TRIANGLELIST, *prims = count / 3;
        break;
    case GL_TRIANGLE_STRIP:
        *pt = D3DPT_TRIANGLESTRIP, *prims = count - 2;
        break;
    case GL_TRIANGLE_FAN:
        *pt = D3DPT_TRIANGLEFAN, *prims = count - 2;
        break;
    case GL_LINES:
        *pt = D3DPT_LINELIST, *prims = count / 2;
        break;
    case GL_LINE_STRIP:
        *pt = D3DPT_LINESTRIP, *prims = count - 1;
        break;
    case GL_POINTS:
        *pt = D3DPT_POINTLIST, *prims = count;
        break;
    default:
        return false;
    }
    return (int)*prims > 0;
}

#define CHUNK 3000      /* vertices a user-pointer draw: a triangle list split in pieces of whole triangles */

extern "C" void glDrawArrays(GLenum mode, GLint first, GLsizei count) {
    D3DPRIMITIVETYPE pt;
    UINT prims;
    if (!s_va.on || s_va.p == NULL || !prim_of(mode, count, &pt, &prims)) {
        return;
    }
    uint64_t t0 = plat_time_us(), t1, t2;
    apply_state();
    t1 = plat_time_us();
    s_st.us_state += t1 - t0;
    s_st.verts += count;
    if (mode == GL_TRIANGLES && count > CHUNK) {
        for (int at = 0; at < count - 2; at += CHUNK) {
            int n = count - at < CHUNK ? (count - at) / 3 * 3 : CHUNK;
            t1 = plat_time_us();
            gather(first + at, n);
            t2 = plat_time_us();
            s_dev->DrawPrimitiveUP(pt, n / 3, &s_verts[0], sizeof(Vtx));
            s_st.us_gather += t2 - t1;
            s_st.us_draw += plat_time_us() - t2;
        }
        return;
    }
    gather(first, count);
    t2 = plat_time_us();
    s_dev->DrawPrimitiveUP(pt, prims, &s_verts[0], sizeof(Vtx));
    s_st.us_gather += t2 - t1;
    s_st.us_draw += plat_time_us() - t2;
}

extern "C" void glDrawElements(GLenum mode, GLsizei count, GLenum type, const void* idx) {
    D3DPRIMITIVETYPE pt;
    UINT prims;
    if (!s_va.on || s_va.p == NULL || type != GL_UNSIGNED_SHORT || !prim_of(mode, count, &pt, &prims)) {
        return;
    }
    const unsigned char* ix = (const unsigned char*)idx;
    unsigned most = 0;
    for (int i = 0; i < count; i++) {
        unsigned v = le16(ix + 2 * i);
        most = v > most ? v : most;
    }
    gather(0, (int)most + 1);
    apply_state();
    s_st.verts += count;
    s_dev->DrawIndexedPrimitiveUP(pt, 0, most + 1, prims, idx, D3DFMT_LE_INDEX16, &s_verts[0], sizeof(Vtx));
}

extern "C" void glClear(GLbitfield mask) {
    DWORD flags = 0;
    if (mask & GL_COLOR_BUFFER_BIT) {
        flags |= D3DCLEAR_TARGET;
    }
    if (mask & GL_DEPTH_BUFFER_BIT) {
        flags |= D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL;
    }
    if (flags == 0) {
        return;
    }
    D3DCOLOR c = D3DCOLOR_COLORVALUE(g.clear[0], g.clear[1], g.clear[2], g.clear[3]);
    D3DVIEWPORT9 vp = { 0, 0, (DWORD)s_bb_w, (DWORD)s_bb_h, 0, 1 };
    s_dev->SetViewport(&vp);
    /* D3D9's Clear keeps to the scissor rectangle while the test is on, and the device may still have the last draw's
       (the 4:3 picture's): the sides were never cleared, and kept what the Xbox guide drew over them */
    s_dev->SetRenderState(D3DRS_SCISSORTESTENABLE, g.scissor);
    state_reset();
    if (g.scissor) {
        RECT r;
        window_rect(g.sc, &r);
        D3DRECT dr = { r.left, r.top, r.right, r.bottom };
        if (dr.x2 > dr.x1 && dr.y2 > dr.y1) {
            s_dev->Clear(1, &dr, flags, c, g.cleardepth, 0);
        }
    } else {
        s_dev->Clear(0, NULL, flags, c, g.cleardepth, 0);
    }
}

extern "C" void glReadPixels(GLint, GLint, GLsizei w, GLsizei h, GLenum, GLenum, void* pixels) {
    memset(pixels, 0, (size_t)w * h * 4);
}

extern "C" void glGetIntegerv(GLenum pname, GLint* out) {
    int v = 0;
    switch (pname) {
    case GL_MAX_TEXTURE_UNITS:
        v = UNITS;
        break;
    case GL_DEPTH_BITS:
        v = 24;
        break;
    case GL_MAX_TEXTURE_SIZE:
        v = 2048;
        break;
    case GL_ALPHA_BITS:
        v = 8;
        break;
    }
    put_le32(out, (unsigned)v);
}

extern "C" const unsigned char* glGetString(GLenum name) {
    switch (name) {
    case GL_VENDOR:
        return (const unsigned char*)"cvs2 x360";
    case GL_RENDERER:
        return (const unsigned char*)"D3D9 (Xenos)";
    case GL_VERSION:
        return (const unsigned char*)"1.4";
    }
    return (const unsigned char*)"";
}

extern "C" GLenum glGetError(void) {
    return 0;
}

/* ---- rd_gl1_init's lookup ---- */

#define PROC(name) { #name, (void*)name }
static const struct {
    const char* name;
    void* fn;
} s_procs[] = {
    PROC(glViewport), PROC(glScissor), PROC(glClearColor), PROC(glClearDepth), PROC(glClear), PROC(glEnable),
    PROC(glDisable), PROC(glHint), PROC(glDepthFunc), PROC(glDepthMask), PROC(glBlendFunc), PROC(glAlphaFunc),
    PROC(glShadeModel), PROC(glMatrixMode), PROC(glLoadIdentity), PROC(glLoadMatrixf), PROC(glTexEnvi),
    PROC(glTexEnvf), PROC(glTexEnvfv), PROC(glGenTextures), PROC(glDeleteTextures), PROC(glBindTexture),
    PROC(glTexImage2D), PROC(glTexSubImage2D), PROC(glTexParameteri), PROC(glPixelStorei), PROC(glActiveTexture),
    PROC(glClientActiveTexture), PROC(glEnableClientState), PROC(glDisableClientState), PROC(glVertexPointer),
    PROC(glColorPointer), PROC(glTexCoordPointer), PROC(glDrawArrays), PROC(glDrawElements), PROC(glReadPixels),
    PROC(glGetIntegerv), PROC(glGetString), PROC(glGetError), PROC(glGenBuffers), PROC(glBindBuffer),
    PROC(glBufferData),
};

extern "C" void* plat_gl_proc(const char* name) {
    for (size_t i = 0; i < sizeof s_procs / sizeof *s_procs; i++) {
        if (strcmp(s_procs[i].name, name) == 0) {
            return s_procs[i].fn;
        }
    }
    return NULL;
}
