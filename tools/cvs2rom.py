"""Take from your own copy of the game what the build does not make from source.

usage: cvs2rom.py [--us] ROMDIR BUILDDIR
       cvs2rom.py [--us] --encrypt ROMDIR IMAGE OUT

ROMDIR holds the disc and its PIC, from the MAME set cvs2: gdl-0007a.chd (or SNKGD_SL.BIN as the
GD-ROM has it) and cvs2gd.zip (or 317-5078-com.pic). The game image, SNKGD_SL.BIN, is DES-encrypted
with the PIC's key (an SNKGD_SL.BIN decrypted already needs no PIC). Written to BUILDDIR:

  link/data_800000.bin  the game's files (0x800000 to 0x93DB8C0): the pictures, the sound and the stages
  orig/nla6149.h        the program Sega's library sends to the I/O controller's own processor

With --us, the disc is the US one, GDL-0008 (gdl-0008.chd, with the same PIC, as 317-5078-com.pic or
in cvs2.zip), and its data are written to BUILDDIR/linkus.
With --encrypt, IMAGE (the build's decrypted SNKGD_SL.BIN) is encrypted again with the PIC's key and
written to OUT, which is then the GD-ROM's file, and checked against it.
"""
import hashlib
import struct
import sys
import zipfile
from pathlib import Path

from Crypto.Cipher import DES

sys.path.insert(0, str(Path(__file__).resolve().parent))
import chd  # noqa: E402

CHD = "gdl-0007a.chd"
GAME = "SNKGD_SL.BIN"
PIC = "317-5078-com.pic"
PICS = ("cvs2gd.zip", "cvs2.zip", "cvs2mf.zip", PIC)  # the sets that hold the PIC, either disc's
SHA1 = "27186663ebae9e8c7206327ba012296b63c29568"  # the decrypted image
DISC_SHA1 = "0c2b935ae3cfb6c85410a209fec4eab497066d84"  # the image as the GD-ROM has it
HIGH = 45000  # the high-density area's first LBA: track 3, with the file system
DATA, DATA_END = 0x800000, 0x93DB8C0  # the game's files (the build makes the rest of the image)
IO6149 = (0x189A74, 0x1FF0)  # the I/O controller's program in the image (main's D)
# the US disc's (GDL-0008, of 2001-08-04): the same PIC, its own image
US = dict(CHD="gdl-0008.chd", SHA1="1258fc29838da2b7d1202474df2e71be9615350f",
          DISC_SHA1="ce1af4eaf9add2cacfc9a0c728263d9e9c12c631", IO6149=(0x18A794, 0x1FF0), LINK="linkus")
LINK = "link"


def use_us():
    """The US disc's names and sums in place of the arcade's."""
    globals().update(US)


def iso_files(disc, track):
    """the volume's name and {name: (lba, size)} of the files in the file system's root"""
    sector = lambda lba, n=1: disc.user_data(track + lba - HIGH, n)
    pvd = sector(HIGH + 16)
    assert pvd[1:6] == b"CD001", "no ISO9660 volume"
    lba, size = struct.unpack_from("<I", pvd, 158)[0], struct.unpack_from("<I", pvd, 166)[0]
    data, out, o = sector(lba, -(-size // 2048)), {}, 0
    while o < len(data):
        if not data[o]:  # records don't cross a sector
            o = (o // 2048 + 1) * 2048
            continue
        rec = data[o:o + data[o]]
        name = rec[33:33 + rec[32]]
        if name not in (b"\0", b"\1") and not rec[25] & 2:
            out[name.decode().split(";")[0]] = struct.unpack_from("<I", rec, 2)[0], struct.unpack_from("<I", rec, 10)[0]
        o += len(rec)
    return pvd[40:72].decode().strip(), out


def disc_files(path):
    """the volume's name and {name: bytes} of every file of the CHD's data track"""
    disc = chd.CHD(path)
    track = next(first for num, kind, first, n in disc.tracks() if num == 3)
    volume, files = iso_files(disc, track)
    return volume, {name: disc.user_data(track + lba - HIGH, -(-size // 2048))[:size]
                    for name, (lba, size) in files.items()}


def des(pic):
    """DES with the PIC's key"""
    return DES.new((bytes(pic[0x780 + 2 * i] for i in range(7)) + bytes([pic[0x7A0]]))[::-1], DES.MODE_ECB)


def decrypt(pic, data):
    """ECB, each 8-byte block byte-reversed before and after (reversing the whole buffer reverses
    each block, and their order, which ECB ignores); a last part block is left as it is"""
    n = len(data) // 8 * 8
    return des(pic).decrypt(data[:n][::-1])[::-1] + data[n:]


def encrypt(pic, data):
    n = len(data) // 8 * 8
    return des(pic).encrypt(data[:n][::-1])[::-1] + data[n:]


def find(folder, *names):
    """the first of names in folder, or in a folder cvs2* in it as MAME keeps a set's CHD"""
    for name in names:
        for path in (folder / name, *sorted(folder.glob("cvs2*/" + name))):
            if path.is_file():
                return path
    sys.exit(f"put {' or '.join(names)} in {folder}")


def read_pic(folder):
    return pic_file(find(folder, *PICS))


def pic_file(path):
    """the PIC's bytes, from the PIC or a set's zip that holds it"""
    path = Path(path)
    if path.suffix.lower() != ".zip":
        return path.read_bytes()
    with zipfile.ZipFile(path) as z:
        if PIC not in z.namelist():
            sys.exit(f"{path} has no {PIC}")
        return z.read(PIC)


def read_image(folder):
    """the decrypted image, from SNKGD_SL.BIN as the GD-ROM has it (or one decrypted already)"""
    path = find(folder, CHD, GAME)
    game = disc_files(path)[1].get(GAME) if path.name == CHD else path.read_bytes()
    if game is None:
        sys.exit(f"{path} has no {GAME}")
    sha = hashlib.sha1(game).hexdigest()
    if sha == SHA1:
        return game
    if sha != DISC_SHA1:
        sys.exit(f"{path.name}'s {GAME} is not the one this source builds (SHA-1 {DISC_SHA1})")
    return decrypt(read_pic(folder), game)


def io6149(image):
    """the I/O controller's program, as C initialisers"""
    at, size = IO6149
    data = image[at:at + size]
    return ",\n".join(", ".join(f"0x{b:02x}" for b in data[i:i + 16]) for i in range(0, size, 16)) + "\n"


def main():
    args = sys.argv[1:]
    if args[:1] == ["--us"]:
        use_us()
        args = args[1:]
    if args[:1] == ["--encrypt"] and len(args) == 4:
        folder, image, out = Path(args[1]), Path(args[2]), Path(args[3])
        data = encrypt(read_pic(folder), image.read_bytes())
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_bytes(data)
        sha = hashlib.sha1(data).hexdigest()
        if sha != DISC_SHA1:
            sys.exit(f"{args[3]} is not the GD-ROM's {GAME}")
        print(f"{args[3]} is the GD-ROM's {GAME}: SHA-1 {sha}")
        return
    if len(args) != 2:
        sys.exit(__doc__)
    folder, out = Path(args[0]), Path(args[1])
    image = read_image(folder)
    if hashlib.sha1(image).hexdigest() != SHA1:
        sys.exit(f"{GAME} does not decrypt to the image this source builds: is {PIC} the set's?")
    (out / LINK).mkdir(parents=True, exist_ok=True)
    (out / "orig").mkdir(parents=True, exist_ok=True)
    (out / LINK / f"data_{DATA:06X}.bin").write_bytes(image[DATA:DATA_END])
    (out / "orig" / "nla6149.h").write_text(io6149(image), newline="\n")
    print(f"{GAME} decrypted; what the build takes from it is in {args[1]}/{LINK} and {args[1]}/orig")


if __name__ == "__main__":
    main()
