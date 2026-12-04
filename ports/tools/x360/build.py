#!/usr/bin/env python3
"""build.py - Capcom vs. SNK 2 for the Xbox 360: default.xex (see X360.md).

  1. the shaders (port/x360/msbuild/shaders/gl1.hlsl) to headers with the XDK's fxc, when they are older;
  2. CMake (Ninja, tools/x360/x360.toolchain.cmake) builds the little-endian world into build-x360/x360/cvs2.lib:
     the game's C, the port's layers and the front end, each file through cc_le.py and leswap.py;
  3. MSBuild (RXDK-360's clang toolset) compiles the native layer (port/x360/msbuild) and links default.xex
     into build-x360/xex.

    py -3 tools/x360/build.py [BUILD_DIR]        (from ports/; BUILD_DIR defaults to build-x360)

Needs RXDK-360 (RXDK360, default E:\\RXDK-360, fixed by the S3AIR port's fix_rxdk_ppc64.py), the Xbox 360 SDK, Visual
Studio 2022 (MSBuild, and its CMake and Ninja), and Python 3 with Pillow (port/tools/art.py).
"""

import os
import subprocess
import sys

PORTS = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
VS = os.environ.get('CVS2_VS', r'E:\Microsoft Visual Studio\2022\Professional')
MSBUILD = os.path.join(VS, 'MSBuild', 'Current', 'Bin', 'MSBuild.exe')
CMAKE_DIR = os.path.join(VS, 'Common7', 'IDE', 'CommonExtensions', 'Microsoft', 'CMake')
NINJA = os.path.join(CMAKE_DIR, 'Ninja', 'ninja.exe')
CMAKE = 'cmake'
SHADERS = os.path.join(PORTS, 'port', 'x360', 'msbuild', 'shaders')
PROJECT = os.path.join(PORTS, 'port', 'x360', 'msbuild', 'cvs2.vcxproj')


def run(cmd, **kw):
    print('>', ' '.join('"%s"' % c if ' ' in c else c for c in cmd), flush=True)
    r = subprocess.run(cmd, **kw)
    if r.returncode:
        sys.exit(r.returncode)


def mtime(p):
    return os.path.getmtime(p) if os.path.exists(p) else 0


def main():
    build = os.path.abspath(os.path.join(PORTS, sys.argv[1] if len(sys.argv) > 1 else 'build-x360'))
    # 1. the shaders
    hlsl = os.path.join(SHADERS, 'gl1.hlsl')
    if any(mtime(os.path.join(SHADERS, h)) < mtime(hlsl) for h in ('gl1_vs.h', 'gl1_ps.h')):
        run(['cmd', '/c', os.path.join(SHADERS, 'build_shaders.cmd')])
    # each texture environment's own shader (gen_combos.py), when the list changed
    combos = os.path.join(SHADERS, 'gl1_combos.txt')
    if mtime(os.path.join(SHADERS, 'gl1_combos.h')) < max(mtime(combos), mtime(__file__.replace('build.py',
                                                                                              'gen_combos.py'))):
        run([sys.executable, os.path.join(PORTS, 'tools', 'x360', 'gen_combos.py')])
    # 2. the little-endian world
    if not os.path.exists(os.path.join(build, 'CMakeCache.txt')):
        run([CMAKE, '-G', 'Ninja', '-B', build, '-S', PORTS,
             '-DCMAKE_TOOLCHAIN_FILE=' + os.path.join(PORTS, 'tools', 'x360', 'x360.toolchain.cmake'),
             '-DCMAKE_MAKE_PROGRAM=' + NINJA])
    run([CMAKE, '--build', build, '--target', 'cvs2'])
    lib = os.path.join(build, 'x360', 'cvs2.lib')
    # 3. default.xex (MSBuild's switches given straight, not through a shell that would mangle /p:)
    out = os.path.join(build, 'xex') + os.sep
    # RXDK-360's toolset follows no headers: a native object older than any header it may include is made again
    native = os.path.join(PORTS, 'port', 'x360')
    headers = [os.path.join(d, f) for d, _, fs in os.walk(native) for f in fs if f.endswith('.h')]
    newest = max(mtime(h) for h in headers)
    for o in os.listdir(os.path.join(out, 'obj')) if os.path.isdir(os.path.join(out, 'obj')) else []:
        if o.endswith('.o') and mtime(os.path.join(out, 'obj', o)) < newest:
            os.remove(os.path.join(out, 'obj', o))
    run([MSBUILD, PROJECT, '/p:Configuration=Release', '/p:Platform=Xbox 360', '/v:minimal', '/nologo',
         '/p:CvS2Lib=' + lib, '/p:CvS2Out=' + out])
    xex = os.path.join(out, 'default.xex')
    print('%s: %d bytes' % (xex, os.path.getsize(xex)) if os.path.exists(xex) else 'no default.xex')


if __name__ == '__main__':
    main()
