// gl1.hlsl - the shaders behind gl_d3d9.cpp: the OpenGL 1.4 fixed function rd_gl1 draws with, on the Xbox 360's
// Xenos (shaders only).
//
// The vertex shader applies GL's projection and model-view (rd_gl1's glLoadMatrixf) and moves the depth from GL's
// [-w, w] to D3D's [0, w]. The pixel shader is GL's texture environment for up to three units, GL_COMBINE at its
// most general, steered by constants (gl_d3d9.cpp's unit_constants): for each unit and each of the colour's and the
// alpha's three arguments, its source as weights (texture, the unit's constant, the primary colour, the previous
// unit's), its operand (the colour or the alpha, inverted or not), and the function as weights over
// a0, a0 * a1, a1, a0 * a2 + a1 * (1 - a2) and a bias: REPLACE, MODULATE, ADD, ADD_SIGNED, SUBTRACT and INTERPOLATE.
// GL_MODULATE, GL_REPLACE, GL_DECAL and GL_ADD are given as the combinations they are.

float4 mvp[4] : register(c0);       // rows of the projection times the model-view

struct VSIn {
    float4 pos : POSITION;
    float2 uv0 : TEXCOORD0;
    float2 uv1 : TEXCOORD1;
    float2 uv2 : TEXCOORD2;
    float4 col : COLOR0;
};

struct VSOut {
    float4 pos : POSITION;
    float2 uv0 : TEXCOORD0;
    float2 uv1 : TEXCOORD1;
    float2 uv2 : TEXCOORD2;
    float4 col : COLOR0;
};

VSOut mainVS(VSIn i) {
    VSOut o;
    o.pos = float4(dot(mvp[0], i.pos), dot(mvp[1], i.pos), dot(mvp[2], i.pos), dot(mvp[3], i.pos));
    o.pos.z = (o.pos.z + o.pos.w) * 0.5;
    o.uv0 = i.uv0;
    o.uv1 = i.uv1;
    o.uv2 = i.uv2;
    o.col = i.col;
    return o;
}

sampler2D tex0 : register(s0);
sampler2D tex1 : register(s1);
sampler2D tex2 : register(s2);

// per unit, 16 registers from c(16 * u)
float4 k[48] : register(c0);

#define SRC(r, t, kc, p, prev) ((r).x * (t) + (r).y * (kc) + (r).z * (p) + (r).w * (prev))

float4 unit_env(int b, float4 t, float4 p, float4 prev) {
    float4 kc = k[b + 12];
    // the colour's arguments
    float4 s0 = SRC(k[b + 0], t, kc, p, prev);
    float4 s1 = SRC(k[b + 1], t, kc, p, prev);
    float4 s2 = SRC(k[b + 2], t, kc, p, prev);
    float3 a0 = lerp(s0.rgb, s0.aaa, k[b + 3].x);
    float3 a1 = lerp(s1.rgb, s1.aaa, k[b + 3].y);
    float3 a2 = lerp(s2.rgb, s2.aaa, k[b + 3].z);
    a0 = lerp(a0, 1 - a0, k[b + 4].x);
    a1 = lerp(a1, 1 - a1, k[b + 4].y);
    a2 = lerp(a2, 1 - a2, k[b + 4].z);
    float4 f = k[b + 5];
    float3 rgb = f.x * a0 + f.y * a0 * a1 + f.z * a1 + f.w * (a0 * a2 + a1 * (1 - a2)) + k[b + 6].x;
    // the alpha's
    float4 t0 = SRC(k[b + 7], t, kc, p, prev);
    float4 t1 = SRC(k[b + 8], t, kc, p, prev);
    float4 t2 = SRC(k[b + 9], t, kc, p, prev);
    float b0 = lerp(t0.a, 1 - t0.a, k[b + 10].x);
    float b1 = lerp(t1.a, 1 - t1.a, k[b + 10].y);
    float b2 = lerp(t2.a, 1 - t2.a, k[b + 10].z);
    float4 g = k[b + 11];
    float a = g.x * b0 + g.y * b0 * b1 + g.z * b1 + g.w * (b0 * b2 + b1 * (1 - b2)) + k[b + 6].y;
    float4 r = saturate(float4(rgb, a));
    // a unit that is off passes the previous one's on
    return lerp(prev, r, k[b + 13].x);
}

float4 mainPS(VSOut i) : COLOR {
    float4 c = i.col;
    c = unit_env(0, tex2D(tex0, i.uv0), i.col, c);
    c = unit_env(16, tex2D(tex1, i.uv1), i.col, c);
    c = unit_env(32, tex2D(tex2, i.uv2), i.col, c);
    return c;
}
