#!/usr/bin/env python3
"""gen_combos.py - a pixel shader of its own for each texture environment rd_gl1 sets (port/x360/msbuild/shaders).

gl1.hlsl's general shader works out GL_COMBINE for three units from constants: right for anything, but some forty
instructions a unit for every pixel, which the 360's GPU feels in the game's full-screen effects. gl_d3d9.cpp names
each combination it meets (env_key: a unit's function and arguments, "-" for a unit that is off) and logs the ones
that have no shader of their own; the names go into gl1_combos.txt, one a line, and this writes a shader for each:
only the arithmetic that combination does, the unit constants where gl1.hlsl keeps them.

    py -3 tools/x360/gen_combos.py          (build.py runs it when gl1_combos.txt is newer than gl1_combos.h)

A unit's name: FUNC:ARGS/FUNC:ARGS (colour, then alpha), FUNC one of REP MOD ADD ADDS SUB INT, each argument its
source (T the unit's texture, K its constant, P the primary colour, V the unit before's result) and operand (c, ic,
a, ia for the colour's; a, ia for the alpha's): "MOD:Tc,Pc/REP:Ta - INT:Kc,Vc,Ta/REP:Va".
"""
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
SHADERS = os.path.join(HERE, '..', '..', 'port', 'x360', 'msbuild', 'shaders')
RXDK = os.environ.get('RXDK360', r'E:\RXDK-360')
FXC = os.path.join(RXDK, 'bin', 'win32', 'fxc.exe')

SRC = {'T': 't', 'K': 'k', 'P': 'i.col', 'V': 'c'}

HEAD = r'''// gl1_combos.hlsl - made by tools/x360/gen_combos.py from gl1_combos.txt: one pixel shader for each texture
// environment rd_gl1 sets, doing only that combination's arithmetic (gl1.hlsl's general shader does any).

struct VSOut {
    float4 pos : POSITION;
    float2 uv0 : TEXCOORD0;
    float2 uv1 : TEXCOORD1;
    float2 uv2 : TEXCOORD2;
    float4 col : COLOR0;
};

sampler2D tex0 : register(s0);
sampler2D tex1 : register(s1);
sampler2D tex2 : register(s2);
float4 kreg[48] : register(c0);     // a unit's constant at 16 * unit + 12, as gl1.hlsl has it
'''


def rgb_arg(a):
    s, op = SRC[a[0]], a[1:]
    return {'c': '%s.rgb' % s, 'ic': '(1 - %s.rgb)' % s, 'a': '%s.aaa' % s, 'ia': '(1 - %s.aaa)' % s}[op]


def alpha_arg(a):
    s, op = SRC[a[0]], a[1:]
    return {'a': '%s.a' % s, 'ia': '(1 - %s.a)' % s}[op]


def func(f, args):
    if f == 'REP':
        return args[0]
    if f == 'MOD':
        return '%s * %s' % (args[0], args[1])
    if f == 'ADD':
        return '%s + %s' % (args[0], args[1])
    if f == 'ADDS':
        return '%s + %s - 0.5' % (args[0], args[1])
    if f == 'SUB':
        return '%s - %s' % (args[0], args[1])
    if f == 'INT':
        return 'lerp(%s, %s, %s)' % (args[1], args[0], args[2])
    raise ValueError('function ' + f)


def unit_code(u, desc):
    if desc == '-':
        return ''
    rgb, alpha = desc.split('/')
    fr, ar = rgb.split(':')
    fa, aa = alpha.split(':')
    ra, la = ar.split(','), aa.split(',')
    used = ''.join(a[0] for a in ra + la)
    out = ['    {']
    if 'T' in used:
        out.append('        float4 t = tex2D(tex%d, i.uv%d);' % (u, u))
    if 'K' in used:
        out.append('        float4 k = kreg[%d];' % (16 * u + 12))
    out.append('        float3 rgb = %s;' % func(fr, [rgb_arg(a) for a in ra]))
    out.append('        float a = %s;' % func(fa, [alpha_arg(a) for a in la]))
    out.append('        c = saturate(float4(rgb, a));')
    out.append('    }')
    return '\n'.join(out)


def main():
    keys = [l.strip() for l in open(os.path.join(SHADERS, 'gl1_combos.txt'), encoding='utf-8')
            if l.strip() and not l.startswith('#')]
    keys = list(dict.fromkeys(keys))
    hlsl = [HEAD]
    for n, key in enumerate(keys):
        units = key.split(' ')
        if len(units) != 3:
            sys.exit('gl1_combos.txt: %r is not three units' % key)
        hlsl.append('// %s\nfloat4 ps%d(VSOut i) : COLOR {\n    float4 c = i.col;' % (key, n))
        for u, d in enumerate(units):
            code = unit_code(u, d)
            if code:
                hlsl.append(code)
        hlsl.append('    return c;\n}\n')
    src = os.path.join(SHADERS, 'gl1_combos.hlsl')
    open(src, 'w', encoding='utf-8', newline='\n').write('\n'.join(hlsl))
    os.makedirs(os.path.join(SHADERS, 'combos'), exist_ok=True)
    table = ['// gl1_combos.h - made by tools/x360/gen_combos.py: each combination\'s pixel shader (gl_d3d9.cpp)']
    for n in range(len(keys)):
        out = os.path.join(SHADERS, 'combos', 'ps%d.h' % n)
        r = subprocess.run([FXC, '/nologo', '/T', 'ps_3_0', '/E', 'ps%d' % n, '/Vn', 'g_combo%d' % n, '/Fh', out, src],
                           capture_output=True, text=True)
        if r.returncode:
            sys.exit('fxc ps%d (%s):\n%s%s' % (n, keys[n], r.stdout, r.stderr))
        table.append('#include "combos/ps%d.h"' % n)
    table.append('static const struct {\n    const char* key;\n    const DWORD* code;\n} g_gl1_combos[] = {')
    for n, key in enumerate(keys):
        table.append('    { "%s", (const DWORD*)g_combo%d },' % (key, n))
    table.append('    { NULL, NULL },\n};')
    open(os.path.join(SHADERS, 'gl1_combos.h'), 'w', encoding='utf-8', newline='\n').write('\n'.join(table) + '\n')
    print('gl1_combos: %d shaders' % len(keys))


if __name__ == '__main__':
    main()
