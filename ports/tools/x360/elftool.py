#!/usr/bin/env python3
"""elftool.py - the parts of binutils' nm and objcopy the build uses (port/tools/gen_host.py, CMakeLists.txt), for
ELF relocatable objects of any class and byte order: RXDK-360's clang ships no nm or objcopy, and the PowerPC 64
objects it makes (big-endian ELF64) are read by no binutils on a PC.

    elftool.py nm [-n] FILE... | @RSP            GNU nm's output: VALUE KIND NAME, U for undefined
    elftool.py objcopy [--redefine-syms=FILE] [--redefine-sym OLD=NEW] [--globalize-symbol=NAME]
                       [-G NAME | --keep-global-symbol=NAME] IN OUT

objcopy renames symbols, makes locals global (--globalize-symbol) and every defined global but the -G ones local,
then puts the locals first in the symbol table as ELF wants, renumbering the relocations, groups and address
significance tables that name symbols.
"""
import struct
import sys

SHT_SYMTAB, SHT_STRTAB, SHT_RELA, SHT_NOBITS, SHT_REL, SHT_GROUP, SHT_SYMTAB_SHNDX = 2, 3, 4, 8, 9, 17, 18
SHT_LLVM_ADDRSIG = 0x6FFF4C03
SHF_WRITE, SHF_ALLOC, SHF_EXECINSTR = 1, 2, 4
STB_LOCAL, STB_GLOBAL, STB_WEAK = 0, 1, 2
STT_OBJECT, STT_FUNC, STT_SECTION, STT_FILE, STT_COMMON = 1, 2, 3, 4, 5
SHN_UNDEF, SHN_ABS, SHN_COMMON, SHN_XINDEX = 0, 0xFFF1, 0xFFF2, 0xFFFF


def read_args(args):
    """the arguments with @response files read in (one path a line, quoted as gen_host writes them)"""
    out = []
    for a in args:
        if a.startswith('@'):
            for line in open(a[1:], encoding='utf-8').read().splitlines():
                line = line.strip()
                if line.startswith('"') and line.endswith('"'):
                    line = line[1:-1].replace('\\"', '"').replace('\\\\', '\\')
                if line:
                    out.append(line)
        else:
            out.append(a)
    return out


class Elf:
    def __init__(self, path):
        self.path = path
        self.d = bytearray(open(path, 'rb').read())
        d = self.d
        if d[:4] != b'\x7fELF':
            raise ValueError('%s: not an ELF file' % path)
        self.c64 = d[4] == 2
        self.e = '>' if d[5] == 2 else '<'
        e = self.e
        if self.c64:
            (self.shoff,) = struct.unpack_from(e + 'Q', d, 0x28)
            self.shentsize, self.shnum, self.shstrndx = struct.unpack_from(e + 'HHH', d, 0x3A)
        else:
            (self.shoff,) = struct.unpack_from(e + 'I', d, 0x20)
            self.shentsize, self.shnum, self.shstrndx = struct.unpack_from(e + 'HHH', d, 0x2E)
        self.sh = [self.read_sh(i) for i in range(self.shnum)]
        if self.shnum == 0 and self.shoff:
            raise ValueError('%s: extended section numbering is not handled' % path)

    # section header: [name, type, flags, addr, offset, size, link, info, addralign, entsize]
    def read_sh(self, i):
        o = self.shoff + i * self.shentsize
        if self.c64:
            return list(struct.unpack_from(self.e + 'IIQQQQIIQQ', self.d, o))
        return list(struct.unpack_from(self.e + 'IIIIIIIIII', self.d, o))

    def write_sh(self, i):
        o = self.shoff + i * self.shentsize
        struct.pack_into(self.e + ('IIQQQQIIQQ' if self.c64 else 'IIIIIIIIII'), self.d, o, *self.sh[i])

    def data(self, i):
        s = self.sh[i]
        return bytes(self.d[s[4]:s[4] + s[5]]) if s[1] != SHT_NOBITS else b''

    @staticmethod
    def cstr(blob, off):
        end = blob.index(b'\0', off)
        return blob[off:end].decode('latin-1')

    def section_name(self, i):
        return self.cstr(self.data(self.shstrndx), self.sh[i][0])

    def symtab_index(self):
        for i, s in enumerate(self.sh):
            if s[1] == SHT_SYMTAB:
                return i
        return None

    # symbol: [name, value, size, bind, type, other, shndx]
    def symbols(self):
        si = self.symtab_index()
        if si is None:
            return si, []
        strs = self.data(self.sh[si][6])
        blob = self.data(si)
        ent = 24 if self.c64 else 16
        syms = []
        for o in range(0, len(blob), ent):
            if self.c64:
                n, info, other, shndx, value, size = struct.unpack_from(self.e + 'IBBHQQ', blob, o)
            else:
                n, value, size, info, other, shndx = struct.unpack_from(self.e + 'IIIBBH', blob, o)
            syms.append([self.cstr(strs, n), value, size, info >> 4, info & 15, other, shndx, n])
        return si, syms


def kind(elf, s):
    name, value, size, bind, typ, other, shndx = s[:7]
    if shndx == SHN_UNDEF:
        return 'w' if bind == STB_WEAK else 'U'
    if shndx == SHN_ABS:
        k = 'a'
    elif shndx == SHN_COMMON or typ == STT_COMMON:
        return 'C'
    elif shndx >= len(elf.sh):
        k = '?'
    else:
        sh = elf.sh[shndx]
        if sh[2] & SHF_EXECINSTR:
            k = 't'
        elif sh[1] == SHT_NOBITS:
            k = 'b'
        elif sh[2] & SHF_WRITE:
            k = 'd'
        elif sh[2] & SHF_ALLOC:
            k = 'r'
        else:
            k = 'n'
    if bind == STB_WEAK:
        return 'v' if typ == STT_OBJECT else 'W'
    return k.upper() if bind == STB_GLOBAL else k


def nm(args):
    by_value = False
    files = []
    for a in read_args(args):
        if a == '-n' or a == '--numeric-sort':
            by_value = True
        elif a.startswith('-'):
            sys.exit('elftool nm: unknown option ' + a)
        else:
            files.append(a)
    out = []
    for f in files:
        elf = Elf(f)
        _, syms = elf.symbols()
        rows = []
        for s in syms[1:]:
            if not s[0] or s[4] in (STT_SECTION, STT_FILE):
                continue
            rows.append((s[1], kind(elf, s), s[0]))
        if by_value:
            rows.sort(key=lambda r: (r[1] not in 'Uw', r[0], r[2]))
        else:
            rows.sort(key=lambda r: r[2])
        if len(files) > 1:
            out.append('')
            out.append(f + ':')
        width = 16 if elf.c64 else 8
        for value, k, name in rows:
            if k in 'Uw':
                out.append('%s %s %s' % (' ' * width, k, name))
            else:
                out.append('%0*x %s %s' % (width, value, k, name))
    sys.stdout.write('\n'.join(out) + ('\n' if out else ''))


def uleb(blob, i):
    v, shift = 0, 0
    while True:
        b = blob[i]
        i += 1
        v |= (b & 0x7F) << shift
        shift += 7
        if not b & 0x80:
            return v, i


def put_uleb(v):
    out = bytearray()
    while True:
        b = v & 0x7F
        v >>= 7
        if v:
            out.append(b | 0x80)
        else:
            out.append(b)
            return bytes(out)


def objcopy(args):
    rename, globalize, keep = {}, set(), None
    files = []
    args = read_args(args)
    i = 0
    while i < len(args):
        a = args[i]
        if a.startswith('--redefine-syms='):
            for line in open(a.split('=', 1)[1], encoding='utf-8').read().splitlines():
                p = line.split()
                if len(p) == 2:
                    rename[p[0]] = p[1]
        elif a == '--redefine-sym':
            i += 1
            old, new = args[i].split('=', 1)
            rename[old] = new
        elif a.startswith('--redefine-sym='):
            old, new = a.split('=', 1)[1].split('=', 1)
            rename[old] = new
        elif a.startswith('--globalize-symbol='):
            globalize.add(a.split('=', 1)[1])
        elif a == '--globalize-symbol':
            i += 1
            globalize.add(args[i])
        elif a == '-G' or a == '--keep-global-symbol':
            i += 1
            keep = (keep or set()) | {args[i]}
        elif a.startswith('--keep-global-symbol='):
            keep = (keep or set()) | {a.split('=', 1)[1]}
        elif a.startswith('-'):
            sys.exit('elftool objcopy: unknown option ' + a)
        else:
            files.append(a)
        i += 1
    if len(files) != 2:
        sys.exit('elftool objcopy: IN OUT')
    elf = Elf(files[0])
    e = elf.e
    si, syms = elf.symbols()
    if si is None:
        open(files[1], 'wb').write(elf.d)
        return
    for s in syms[1:]:
        if s[0] in rename:
            s[0] = rename[s[0]]
        if s[0] in globalize and s[3] == STB_LOCAL and s[4] not in (STT_SECTION, STT_FILE):
            s[3] = STB_GLOBAL
        if keep is not None and s[3] in (STB_GLOBAL, STB_WEAK) and s[6] != SHN_UNDEF and s[0] not in keep:
            s[3] = STB_LOCAL
    # locals first: the null symbol, then each local in its old order, then the globals
    order = [0] + [k for k in range(1, len(syms)) if syms[k][3] == STB_LOCAL] + \
        [k for k in range(1, len(syms)) if syms[k][3] != STB_LOCAL]
    new_of = {old: new for new, old in enumerate(order)}
    first_global = 1 + sum(1 for k in range(1, len(syms)) if syms[k][3] == STB_LOCAL)
    # the string table as it is (LLVM's objects share it with the section names), with the new names at its end
    str_index = elf.sh[si][6]
    strs = bytearray(elf.data(str_index))
    old_names = {}
    for s in syms:
        old_names.setdefault(Elf.cstr(strs, s[7]) if s[7] < len(strs) else '', s[7])
    added = {}
    for s in syms:
        if Elf.cstr(strs, s[7]) != s[0]:
            if s[0] in old_names:
                s[7] = old_names[s[0]]
            else:
                if s[0] not in added:
                    added[s[0]] = len(strs)
                    strs += s[0].encode('latin-1') + b'\0'
                s[7] = added[s[0]]
    blob = bytearray()
    for k in order:
        n, value, size, bind, typ, other, shndx, name_at = syms[k]
        if elf.c64:
            blob += struct.pack(e + 'IBBHQQ', name_at, bind << 4 | typ, other, shndx, value, size)
        else:
            blob += struct.pack(e + 'IIIBBH', name_at, value, size, bind << 4 | typ, other, shndx)
    appended = []      # (section index, new contents) for sections that move to the end of the file

    def replace(idx, content):
        if len(content) == elf.sh[idx][5]:
            o = elf.sh[idx][4]
            elf.d[o:o + len(content)] = content
        else:
            appended.append((idx, bytes(content)))

    replace(si, blob)
    elf.sh[si][7] = first_global
    replace(str_index, strs)
    for idx, sh in enumerate(elf.sh):
        typ, link, info = sh[1], sh[6], sh[7]
        if typ in (SHT_RELA, SHT_REL) and link == si:
            content = bytearray(elf.data(idx))
            ent = sh[9] or ((24 if typ == SHT_RELA else 16) if elf.c64 else (12 if typ == SHT_RELA else 8))
            for o in range(0, len(content), ent):
                if elf.c64:
                    (r_info,) = struct.unpack_from(e + 'Q', content, o + 8)
                    sym, rtype = r_info >> 32, r_info & 0xFFFFFFFF
                    struct.pack_into(e + 'Q', content, o + 8, new_of[sym] << 32 | rtype)
                else:
                    (r_info,) = struct.unpack_from(e + 'I', content, o + 4)
                    sym, rtype = r_info >> 8, r_info & 0xFF
                    struct.pack_into(e + 'I', content, o + 4, new_of[sym] << 8 | rtype)
            replace(idx, content)
        elif typ == SHT_GROUP and link == si:
            sh[7] = new_of[info]
        elif typ == SHT_LLVM_ADDRSIG and link == si:
            old = elf.data(idx)
            p, content = 0, bytearray()
            while p < len(old):
                v, p = uleb(old, p)
                content += put_uleb(new_of[v])
            replace(idx, content)
        elif typ == SHT_SYMTAB_SHNDX and link == si:
            old = elf.data(idx)
            words = [old[k * 4:k * 4 + 4] for k in range(len(old) // 4)]
            replace(idx, b''.join(words[k] for k in order))
    for idx, content in appended:
        while len(elf.d) % 8:
            elf.d.append(0)
        elf.sh[idx][4] = len(elf.d)
        elf.sh[idx][5] = len(content)
        elf.d += content
    for idx in range(len(elf.sh)):
        elf.write_sh(idx)
    open(files[1], 'wb').write(elf.d)


def main():
    if len(sys.argv) < 2 or sys.argv[1] not in ('nm', 'objcopy'):
        sys.exit(__doc__)
    try:
        (nm if sys.argv[1] == 'nm' else objcopy)(sys.argv[2:])
    except (OSError, ValueError, struct.error) as err:
        sys.exit('elftool %s: %s' % (sys.argv[1], err))


if __name__ == '__main__':
    main()
