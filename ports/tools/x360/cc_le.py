#!/usr/bin/env python3
"""cc_le.py - the Xbox 360's compiler launcher (CMAKE_C_COMPILER_LAUNCHER, tools/x360/x360.toolchain.cmake): each C
file is compiled into the little-endian world.

The game's C and the port's layers keep memory as the SH-4 did, little-endian: the disc's files and the program's
image are read straight into structures, values are written as four bytes and read back one by one. The 360 is
big-endian. So, as the Daytona USA DX and Sega Rally ports do:

  1. clang emits the file's LLVM IR straight from the front end (-Xclang -disable-llvm-passes: an optimised module
     has already folded byte sequences into native-order constants);
  2. leswap.py byte-reverses every 16/32/64-bit, float, double and pointer load and store (lhbrx/lwbrx/sthbrx/
     stwbrx), swaps the constants of static data, gives division by zero 0 (as SHC's code did) and, for the game's
     own C, keeps its static routines and variables (gcc's -fkeep-static-functions);
  3. the swapped IR is optimised and compiled to the object CMake asked for.

    py -3 cc_le.py CLANG ARGS... -o OBJ -c SRC        (as CMake runs a compiler; assembly passes straight through)
"""
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
LESWAP = os.path.join(HERE, 'leswap.py')
NATIVE = os.path.join(HERE, 'native_globals.txt')
# the flags that matter when the IR is compiled to an object
CODEGEN = ('-O', '-ffunction-sections', '-fdata-sections', '-fno-function-sections', '-fno-data-sections',
           '-ffp-contract=', '-g', '-mcpu=', '--target=', '-target', '-fno-addrsig')


# what gcc let pass in the decomp's C and clang does not, mended in the copy compiled (the decomp itself is left as it
# is, as its own build matches the original byte for byte): file name -> (text, replacement), each found once
CLANG_FIXES = {
    # a strcpy given memcpy's three arguments: gcc called it with the first two
    'vms.c': [(b'strcpy( head.pal, vms_pal_tbl[no], 16 )', b'strcpy( head.pal, vms_pal_tbl[no] )')],
}


def run(cmd):
    r = subprocess.run(cmd, capture_output=True, text=True, errors='replace')
    if r.stdout or r.stderr:
        sys.stderr.write(r.stdout + r.stderr)
    return r.returncode


def sjis_to_escapes(src, dst):
    """src/dc's Japanese text is Shift JIS, which gcc read with -finput-charset=CP932 and wrote back with
    -fexec-charset=CP932 (a character's second byte may be a backslash, which must not start an escape); clang reads
    UTF-8 alone. So each string and character literal's Japanese characters are written as octal escapes of their
    Shift JIS bytes, which gives the program the same bytes; comments go over as UTF-8."""
    text = open(src, 'rb').read().decode('cp932', errors='surrogateescape')
    out, i, n = [], 0, len(text)
    while i < n:
        c = text[i]
        if c == '/' and text.startswith('/*', i):
            j = text.find('*/', i + 2)
            j = n if j < 0 else j + 2
            out.append(text[i:j])
            i = j
        elif c == '/' and text.startswith('//', i):
            j = text.find('\n', i)
            j = n if j < 0 else j
            out.append(text[i:j])
            i = j
        elif c in '"\'':
            j = i + 1
            lit = [c]
            while j < n and text[j] != c and text[j] != '\n':
                if text[j] == '\\' and j + 1 < n:
                    lit.append(text[j:j + 2])
                    j += 2
                    continue
                ch = text[j]
                if ord(ch) < 128:
                    lit.append(ch)
                else:
                    try:
                        raw = ch.encode('cp932', errors='surrogateescape')
                    except UnicodeEncodeError:
                        raw = ch.encode('utf-8')
                    lit.append(''.join('\\%03o' % b for b in raw))
                j += 1
            if j < n and text[j] == c:
                lit.append(c)
                j += 1
            out.append(''.join(lit))
            i = j
        else:
            out.append(c)
            i += 1
    open(dst, 'w', encoding='utf-8', errors='surrogateescape', newline='').write(''.join(out))


def rsp_tokens(path):
    """a response file's arguments, one a line, quoted or not (gen_host.py and CMake write them so)"""
    out = []
    for line in open(path, encoding='utf-8').read().splitlines():
        line = line.strip()
        if len(line) >= 2 and line[0] == '"' and line[-1] == '"':
            line = line[1:-1].replace('\\"', '"').replace('\\\\', '\\')
        if line:
            out.append(line)
    return out


def reloc_link(clang, args):
    """clang -r -nostdlib -Wl,... @rsp... -o OUT, as CMakeLists.txt links a program or the host's layers into one
    relocatable: RXDK-360's clang would hand that to a gcc it does not have, so ld.lld runs it"""
    lld = os.path.join(os.path.dirname(clang), 'ld.lld.exe')
    flat = []
    for a in args:
        flat += rsp_tokens(a[1:]) if a.startswith('@') else [a]
    cmd = [lld]
    for a in flat:
        if a in ('-nostdlib', '-nostartfiles') or a.startswith('--target=') or a.startswith('-O'):
            continue
        if a.startswith('-Wl,'):
            cmd += [p for p in a[4:].split(',') if p]
        else:
            cmd.append(a)
    rsp = next((flat[i + 1] for i, a in enumerate(flat) if a == '-o'), 'reloc') + '.lld.rsp'
    open(rsp, 'w', encoding='utf-8').write('\n'.join('"%s"' % c.replace('\\', '/') for c in cmd[1:]) + '\n')
    return run([lld, '@' + rsp])


def main():
    clang, args = sys.argv[1], sys.argv[2:]
    if '-r' in args and '-c' not in args:
        return reloc_link(clang, args)
    if '-c' not in args or '-o' not in args:
        return subprocess.run([clang] + args).returncode      # a link, or CMake's look at the compiler
    out = args[args.index('-o') + 1]
    src = args[args.index('-c') + 1]
    if os.path.splitext(src)[1].lower() in ('.s', '.asm') or '-DX360_NATIVE' in args:
        return subprocess.run([clang] + args).returncode      # assembly, or native code (port/x360/x360_libc.c)
    front, codegen = [], []
    skip = False
    for i, a in enumerate(args):
        if skip:
            skip = False
            continue
        if a in ('-o', '-c'):
            skip = True
            continue
        front.append(a)
        if a.startswith(CODEGEN) or a in CODEGEN:
            codegen.append(a)
            if a == '-target':
                codegen.append(args[i + 1])
    # src/dc's Shift JIS: the literals as escapes, the file's own folder searched for its includes; and the few
    # places gcc let pass that clang makes errors of (CLANG_FIXES)
    fixes = CLANG_FIXES.get(os.path.basename(src), [])
    if '-finput-charset=CP932' in front or fixes:
        sjis = '-finput-charset=CP932' in front
        front = [a for a in front if a not in ('-finput-charset=CP932', '-fexec-charset=CP932')]
        conv = out + '.sjis.c'
        if sjis:
            sjis_to_escapes(src, conv)
        else:
            open(conv, 'wb').write(open(src, 'rb').read())
        if fixes:
            text = open(conv, 'rb').read()
            for old, new in fixes:
                if text.count(old) != 1:
                    sys.stderr.write('cc_le.py: %s: %r found %d times\n' % (src, old, text.count(old)))
                    return 1
                text = text.replace(old, new)
            open(conv, 'wb').write(text)
        front += ['-iquote', os.path.dirname(os.path.abspath(src))]
        src = conv
    # the game's C (port_prefix.h stands in for SHC's built-ins): its statics kept as gcc kept them
    game = any(a.endswith('port_prefix.h') for a in args)
    ll, le = out + '.ll', out + '.le.ll'
    extra = ['-femit-all-decls'] if game else []
    rc = run([clang] + front + extra + ['-fno-addrsig', '-Xclang', '-disable-llvm-passes', '-S', '-emit-llvm',
                                        '-o', ll, src])
    if rc:
        return rc
    swap = [sys.executable, LESWAP, '--native-globals', NATIVE, '--divzero'] + (['--keep-statics'] if game else [])
    rc = run(swap + [ll, le])
    if rc:
        return rc
    rc = run([clang] + codegen + ['-fno-addrsig', '-fno-vectorize', '-fno-slp-vectorize', '-w', '-c', le, '-o', out])
    if rc == 0 and not os.environ.get('CVS2_X360_KEEP_IR'):
        for f in (ll, le, out + '.sjis.c'):
            try:
                os.remove(f)
            except OSError:
                pass
    return rc


if __name__ == '__main__':
    sys.exit(main())
