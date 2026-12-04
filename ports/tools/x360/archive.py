#!/usr/bin/env python3
"""archive.py - the Xbox 360's little-endian world in one archive (CMakeLists.txt's cvs2_x360_archive): the host's
layers, the programs and the front end, for build.py to link with the native layer into default.xex.

  * each object's calls to the C library that write a multi-byte value through a pointer (stat, strtol's end, ...)
    or take a path are renamed to the native layer's little-endian versions (le_names.txt, elftool.py objcopy);
  * the programs' fixed addresses (gen_host.py's host_defsyms.rsp: --defsym NAME=ADDRESS, the data the game's image
    keeps in its RAM) become an object of absolute names, as the archive has no link options of its own.

    archive.py CLANG AR OUT.lib OBJECTS.txt [host_defsyms.rsp...]
"""
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ELFTOOL = os.path.join(HERE, 'elftool.py')


def main():
    clang, ar, out, listing = sys.argv[1:5]
    defsyms = sys.argv[5:]
    work = os.path.join(os.path.dirname(out), os.path.splitext(os.path.basename(out))[0] + '_objs')
    os.makedirs(work, exist_ok=True)
    names = os.path.join(work, 'le_names.txt')
    rows = [l.split() for l in open(os.path.join(HERE, 'le_names.txt'), encoding='utf-8')
            if l.strip() and not l.startswith('#')]
    open(names, 'w', encoding='utf-8').write(''.join('%s %s\n' % (a, b) for a, b in rows))
    objs = [l.strip() for l in open(listing, encoding='utf-8') if l.strip()]
    made = []
    for k, o in enumerate(objs):
        dst = os.path.join(work, '%03d_%s' % (k, os.path.basename(o)))
        if not dst.endswith('.o'):
            dst += '.o'
        # the native layer's own C (x360_libc.c) calls the C library as it is
        renames = [] if 'x360_libc' in os.path.basename(o) else ['--redefine-syms=' + names]
        r = subprocess.run([sys.executable, ELFTOOL, 'objcopy'] + renames + [o, dst],
                           capture_output=True, text=True)
        if r.returncode:
            sys.exit(r.stdout + r.stderr)
        made.append(dst)
    # the fixed addresses as absolute names
    asm = os.path.join(work, 'defsyms.s')
    lines = []
    for f in defsyms:
        for l in open(f, encoding='utf-8').read().splitlines():
            m = re.match(r'^-Wl,--defsym,([^=]+)=(.+)$', l.strip())
            if m:
                lines.append('\t.globl\t"%s"\n\t.set\t"%s", %s\n' % (m.group(1), m.group(1), m.group(2)))
            elif l.strip():
                sys.exit('archive.py: %s: %s is not a --defsym' % (f, l))
    open(asm, 'w', encoding='utf-8').write(''.join(lines))
    if lines:
        obj = os.path.join(work, 'defsyms.o')
        r = subprocess.run([clang, '--target=powerpc64-unknown-xbox360', '-c', asm, '-o', obj],
                           capture_output=True, text=True)
        if r.returncode:
            sys.exit(r.stdout + r.stderr)
        made.append(obj)
    if os.path.exists(out):
        os.remove(out)
    rsp = out + '.rsp'
    open(rsp, 'w', encoding='utf-8').write('\n'.join('"%s"' % m.replace('\\', '/') for m in made) + '\n')
    r = subprocess.run([ar, 'rcs', out, '@' + rsp], capture_output=True, text=True)
    if r.returncode:
        sys.exit(r.stdout + r.stderr)
    print('%s: %d objects, %d fixed addresses' % (out, len(made), len(lines)))


if __name__ == '__main__':
    main()
