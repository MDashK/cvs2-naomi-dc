"""The ports' package art, made at build time from port/data/art: CvS2's logo and icon on its diamonds (a red diamond
for player 1, a blue one for player 2, yellow and orange ones, each with a black outline, on black diagonal bands),
the project's own background.png (yellow diamonds on black lines) for the handhelds' grounds, and truelove.wav for
the sounds.

usage: art.py KIND OUT [ATRACDENC]

KIND             OUT
ctr-icon         the 3DS's icon, 48x48 PNG (bannertool and smdhtool make the SMDH's 24x24 from it)
ctr-icon24       the same at 24x24
ctr-banner       the CIA's banner, 256x128 PNG
ctr-wav          the banner's sound: truelove.wav from 4 s to 7 s, faded in and out over 10 ms (the HOME Menu's limit is 3 s)
psp-icon0        the XMB's ICON0, 144x80 PNG
psp-pic1         the XMB's background, PIC1, 480x272 PNG: background.png with the logo
psp-snd0         the XMB's music, SND0.AT3: truelove.wav looped whole, as ATRAC3 132 kbps, by atracdenc (ATRACDENC);
                 the PSP's build packs port/psp/SND0.AT3, made by this
vita-icon0       the Vita's bubble, 128x128 8-bit PNG
vita-bg          the Vita's LiveArea ground, 840x500 8-bit PNG: background.png with the logo
vita-startup     the LiveArea's start button, 280x158 8-bit PNG
vita-border      the ground behind the Vita's 4:3 picture, 960x544 PNG: the game's yellow diamonds carried on
win-ico          the Windows icon: 16, 24, 32, 48 and 64 as bitmaps, 256 as a PNG
png256           the icon as a 256x256 PNG (the Linux AppImage's)
c-logo           the logo, 112 high, as a C header for the handhelds' own screens (port/sdl/front_art.c)
c-ground-WxH     background.png scaled to cover W by H, as a C header for the handhelds' ground
                 (port/sdl/front_ground.c)
"""
import os
import struct
import subprocess
import sys
import tempfile
import zlib

ART = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'data', 'art')

RED = (0xE0, 0x18, 0x20)
BLUE = (0x20, 0x50, 0xE0)
YELLOW = (0xFF, 0xD8, 0x10)
ORANGE = (0xFF, 0x80, 0x10)
BLACK = (0, 0, 0)
BACK = (0x20, 0x18, 0x30)
SS = 4                                  # the diamonds' samples a pixel, each way
SKIP = 1093                             # ATRAC3's delay, which Sony's files skip
RUN_ON = 4096                           # the music's first samples again after its end, where its loop starts


def png_read(path):
    """an 8-bit RGBA PNG's width, height and rows of R, G, B, A bytes"""
    d = open(path, 'rb').read()
    i, idat = 8, b''
    while i < len(d):
        n, t = struct.unpack_from('>I4s', d, i)
        if t == b'IHDR':
            w, h, depth, kind, _, _, lace = struct.unpack_from('>IIBBBBB', d, i + 8)
            assert depth == 8 and kind == 6 and not lace, path
        elif t == b'IDAT':
            idat += d[i + 8:i + 8 + n]
        i += 12 + n
    raw, stride, rows = zlib.decompress(idat), w * 4, []
    prev = bytearray(stride)
    for y in range(h):
        f, line = raw[y * (stride + 1)], bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        for x in range(stride):
            a = line[x - 4] if x >= 4 else 0
            b = prev[x]
            c = prev[x - 4] if x >= 4 else 0
            if f == 1:
                line[x] = (line[x] + a) & 255
            elif f == 2:
                line[x] = (line[x] + b) & 255
            elif f == 3:
                line[x] = (line[x] + (a + b) // 2) & 255
            elif f == 4:
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                line[x] = (line[x] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        rows.append(line)
        prev = line
    return w, h, rows


def png_bytes(w, h, px):
    """px: w*h (R, G, B, A) tuples"""
    raw = bytearray()
    for y in range(h):
        raw.append(0)
        for r, g, b, a in px[y * w:(y + 1) * w]:
            raw += bytes((r, g, b, a))

    def chunk(t, b):
        return struct.pack('>I', len(b)) + t + b + struct.pack('>I', zlib.crc32(t + b) & 0xFFFFFFFF)
    return (b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0)) +
            chunk(b'IDAT', zlib.compress(bytes(raw), 9)) + chunk(b'IEND', b''))


def premultiplied(path):
    w, h, rows = png_read(path)
    px = []
    for line in rows:
        for x in range(w):
            r, g, b, a = line[x * 4:x * 4 + 4]
            px.append((r * a / 255, g * a / 255, b * a / 255, a / 1.0))
    return w, h, px


def resize(w, h, px, nw, nh):
    """premultiplied pixels to nw by nh: each new pixel the mean of the old ones it covers (bilinear when larger)"""
    def weights(n, nn):
        out, s = [], n / nn
        for i in range(nn):
            if s >= 1:
                a, b, ws = i * s, (i + 1) * s, []
                for j in range(int(a), min(n, int(b) + 1)):
                    c = min(b, j + 1) - max(a, j)
                    if c > 0:
                        ws.append((j, c / s))
            else:
                p = max(0.0, min(n - 1.0, (i + 0.5) * s - 0.5))
                j = min(int(p), n - 2)
                ws = [(j, 1 - (p - j)), (j + 1, p - j)]
            out.append(ws)
        return out
    wx, wy = weights(w, nw), weights(h, nh)
    rows = []
    for y in range(h):
        line = px[y * w:(y + 1) * w]
        rows.append([tuple(sum(line[j][k] * c for j, c in ws) for k in range(4)) for ws in wx])
    out = []
    for ws in wy:
        for x in range(nw):
            out.append(tuple(sum(rows[j][x][k] * c for j, c in ws) for k in range(4)))
    return out


class Canvas:
    """diamonds and bands drawn SS times larger, then each pixel the mean of its samples"""

    def __init__(self, w, h, back):
        self.w, self.h = w, h
        self.rows = [[back] * (w * SS) for _ in range(h * SS)]

    def poly(self, pts, colour):
        """a convex shape, its corners in pixels"""
        pts = [(x * SS, y * SS) for x, y in pts]
        top = max(0, int(min(y for _, y in pts)))
        bottom = min(self.h * SS, int(max(y for _, y in pts)) + 1)
        for y in range(top, bottom):
            cy, xs = y + 0.5, []
            for i in range(len(pts)):
                (x0, y0), (x1, y1) = pts[i], pts[(i + 1) % len(pts)]
                if (y0 <= cy < y1) or (y1 <= cy < y0):
                    xs.append(x0 + (cy - y0) * (x1 - x0) / (y1 - y0))
            if len(xs) >= 2:
                a = max(0, int(min(xs) + 0.5))
                b = min(self.w * SS, int(max(xs) + 0.5))
                if b > a:
                    self.rows[y][a:b] = [colour] * (b - a)

    def diamond(self, cx, cy, r, colour, edge=None):
        """a square at 45 degrees, r from its centre to each corner, with a black outline edge wide"""
        edge = max(1.0, r * 0.12) if edge is None else edge
        self.poly([(cx, cy - r), (cx + r, cy), (cx, cy + r), (cx - r, cy)], BLACK)
        r -= edge * 1.41421356
        self.poly([(cx, cy - r), (cx + r, cy), (cx, cy + r), (cx - r, cy)], colour)

    def band(self, x, width):
        """a black band from the bottom left to the top right, crossing the top at x"""
        h = self.h
        self.poly([(x, 0), (x + width, 0), (x + width - h, h), (x - h, h)], BLACK)

    def pixels(self):
        out, n = [], SS * SS
        for y in range(self.h):
            block = self.rows[y * SS:(y + 1) * SS]
            for x in range(self.w):
                r = g = b = 0
                for line in block:
                    for c in line[x * SS:(x + 1) * SS]:
                        r += c[0]
                        g += c[1]
                        b += c[2]
                out.append((r / n * 1.0, g / n * 1.0, b / n * 1.0, 255.0))
        return out


def over(base, w, layer, lw, lh, x0, y0):
    """premultiplied layer laid on premultiplied base at x0, y0"""
    for y in range(lh):
        for x in range(lw):
            r, g, b, a = layer[y * lw + x]
            if a <= 0:
                continue
            i = (y0 + y) * w + x0 + x
            k = 1 - a / 255
            br, bg, bb, ba = base[i]
            base[i] = (r + br * k, g + bg * k, b + bb * k, a + ba * k)


def unpremultiplied(px):
    out = []
    for r, g, b, a in px:
        if a <= 0:
            out.append((0, 0, 0, 0))
        else:
            out.append(tuple(max(0, min(255, round(v * 255 / a))) for v in (r, g, b)) + (max(0, min(255, round(a))),))
    return out


def logo_on_diamonds(w, h, logo_h, logo_x=None, logo_y=None):
    """the logo logo_h high on bands and diamonds: red for player 1 at the left, blue for player 2 at the right;
    centred unless placed"""
    c = Canvas(w, h, BACK)
    for x in range(-h, w + h, h * 2 // 3):
        c.band(x, h / 5)
    r = h * 0.42
    c.diamond(r * 0.9, h * 0.62, r, RED)
    c.diamond(w - r * 0.9, h * 0.62, r, BLUE)
    c.diamond(r * 1.55, h * 0.2, r * 0.32, YELLOW)
    c.diamond(w - r * 1.55, h * 0.22, r * 0.28, ORANGE)
    c.diamond(r * 0.25, h * 0.12, r * 0.22, ORANGE)
    c.diamond(w - r * 0.3, h * 0.1, r * 0.2, YELLOW)
    px = c.pixels()
    lw, lh, logo = premultiplied(os.path.join(ART, 'cvs2_logo.png'))
    nw = round(lw * logo_h / lh)
    if logo_x is None:
        logo_x = (w - nw) // 2
    if logo_y is None:
        logo_y = (h - logo_h) // 2
    over(px, w, resize(lw, lh, logo, nw, logo_h), nw, logo_h, logo_x, logo_y)
    return unpremultiplied(px)


def background(w, h):
    """background.png scaled to cover w by h and centred, premultiplied; its first 3 columns and last 2 rows, the
    drawing's edges, left out"""
    bw, bh, px = premultiplied(os.path.join(ART, 'background.png'))
    cw, ch = bw - 3, bh - 2
    px = [px[y * bw + x] for y in range(ch) for x in range(3, bw)]
    s = max(w / cw, h / ch)
    nw, nh = max(w, round(cw * s)), max(h, round(ch * s))
    big = resize(cw, ch, px, nw, nh)
    ox, oy = (nw - w) // 2, (nh - h) // 2
    return [big[(oy + y) * nw + ox + x] for y in range(h) for x in range(w)]


def logo_on_background(w, h, logo_h, logo_x, logo_y):
    """the logo logo_h high on the background, at logo_x, logo_y"""
    px = background(w, h)
    lw, lh, logo = premultiplied(os.path.join(ART, 'cvs2_logo.png'))
    nw = round(lw * logo_h / lh)
    over(px, w, resize(lw, lh, logo, nw, logo_h), nw, logo_h, logo_x, logo_y)
    return unpremultiplied(px)


def c_ground(out, w, h):
    """the background w by h as a C header for port/sdl/front_ground.c: its yellow, and each pixel's share of it (the
    rest black)"""
    px = background(w, h)
    lum = [0.299 * r + 0.587 * g + 0.114 * b for r, g, b, _ in px]
    top = max(lum)
    bright = [p for p, v in zip(px, lum) if v >= top * 0.9]
    yellow = tuple(round(sum(p[k] for p in bright) / len(bright)) for k in range(3))
    full = 0.299 * yellow[0] + 0.587 * yellow[1] + 0.114 * yellow[2]
    amount = [max(0, min(255, round(v * 255 / full))) for v in lum]
    lines = ['/* the ground, %dx%d: port/data/art/background.png scaled to cover it, made by port/tools/art.py' % (w, h),
             '   c-ground; each byte its share of FRONT_GROUND_RGB, the rest black */',
             '#define FRONT_GROUND_W %d' % w, '#define FRONT_GROUND_H %d' % h,
             '#define FRONT_GROUND_RGB 0x%02X%02X%02Xu' % yellow,
             'static const unsigned char front_ground_amount[] = {']
    for i in range(0, len(amount), 40):
        lines.append(','.join(str(v) for v in amount[i:i + 40]) + ',')
    lines.append('};')
    open(out, 'w', newline='\n').write('\n'.join(lines) + '\n')


def icon(size, opaque):
    """the round icon on a diamond whose four corners are red, blue, yellow and orange; with opaque, on bands"""
    c = Canvas(size, size, BACK if opaque else (0, 0, 0))
    if opaque:
        for x in range(-size, size * 2, size * 2 // 3):
            c.band(x, size / 5)
    m = size / 2
    c.poly([(m, 0), (size, m), (m, size), (0, m)], BLACK)
    e = max(1.0, size * 0.035) * 1.41421356
    q = m - e
    for colour, pts in ((YELLOW, [(m, m - q), (m + q / 2, m - q / 2), (m, m), (m - q / 2, m - q / 2)]),
                        (BLUE, [(m + q / 2, m - q / 2), (m + q, m), (m + q / 2, m + q / 2), (m, m)]),
                        (ORANGE, [(m, m), (m + q / 2, m + q / 2), (m, m + q), (m - q / 2, m + q / 2)]),
                        (RED, [(m - q / 2, m - q / 2), (m, m), (m - q / 2, m + q / 2), (m - q, m)])):
        c.poly(pts, colour)
    px = c.pixels()
    if not opaque:
        # only the diamond is drawn: the rest of the square is clear
        inside = Canvas(size, size, (0, 0, 0))
        inside.poly([(m, 0), (size, m), (m, size), (0, m)], (255, 255, 255))
        px = [(r * a / 255, g * a / 255, b * a / 255, a) for (r, g, b, _), (a, _, _, _) in zip(px, inside.pixels())]
    iw, ih, im = premultiplied(os.path.join(ART, 'cvs2_icon.png'))
    n = round(size * 0.86)
    over(px, size, resize(iw, ih, im, n, n), n, n, (size - n) // 2, (size - n) // 2)
    return unpremultiplied(px)


def write_png(out, w, h, px):
    open(out, 'wb').write(png_bytes(w, h, px))


def vita_border(out):
    """the Vita's 960x544 ground behind the game's 4:3 picture (725x544 from x 117): the game's own transition, yellow
    diamonds between black lines at 45 degrees, carried on into the borders. Measured from the game's frame: the lines
    every 113.5 of its 640x480 pixels each way, crossing at its centre, 7 screen pixels across"""
    w, h, pic_w, pic_x = 960, 544, 725, 117
    k = pic_w / 640                 # screen pixels to a game pixel
    period, half = 113.5, 3.5 / k   # half a line's width across, in game pixels
    yellow = (253, 202, 11)
    px = []
    for y in range(h):
        gy = (y + 0.5) * 480 / h - 240
        for x in range(w):
            gx = (x + 0.5 - pic_x) / k - 320
            a, b = gx - gy, gx + gy
            d = min(abs(a - period * round(a / period)), abs(b - period * round(b / period)))
            ink = max(0.0, min(1.0, (half - d) * k + 0.5))     # the line's cover of the pixel
            px.append(tuple(round(c * (1 - ink)) for c in yellow) + (255,))
    write_png(out, w, h, px)


def write_png8(out, w, h, px):
    """px opaque, as an 8-bit paletted PNG (the Vita's LiveArea takes no other): the 256 most used colours at 5 bits
    a channel, each pixel the nearest of them"""
    counts = {}
    for r, g, b, _ in px:
        k = (r >> 3, g >> 3, b >> 3)
        counts[k] = counts.get(k, 0) + 1
    top = sorted(counts, key=lambda k: -counts[k])[:256]
    pal = [(r << 3 | r >> 2, g << 3 | g >> 2, b << 3 | b >> 2) for r, g, b in top]
    near = {}

    def index(c):
        k = (c[0] >> 3, c[1] >> 3, c[2] >> 3)
        if k not in near:
            near[k] = min(range(len(pal)), key=lambda i: (pal[i][0] - c[0]) ** 2 * 3 + (pal[i][1] - c[1]) ** 2 * 4 +
                          (pal[i][2] - c[2]) ** 2 * 2)
        return near[k]
    raw = bytearray()
    for y in range(h):
        raw.append(0)
        raw += bytes(index(p) for p in px[y * w:(y + 1) * w])

    def chunk(t, b):
        return struct.pack('>I', len(b)) + t + b + struct.pack('>I', zlib.crc32(t + b) & 0xFFFFFFFF)
    data = (b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 3, 0, 0, 0)) +
            chunk(b'PLTE', bytes(v for c in pal for v in c)) + chunk(b'IDAT', zlib.compress(bytes(raw), 9)) +
            chunk(b'IEND', b''))
    open(out, 'wb').write(data)


def ico(out):
    sizes, images = (16, 24, 32, 48, 64, 256), []
    for s in sizes:
        px = icon(s, False)
        if s == 256:
            images.append(png_bytes(s, s, px))
            continue
        # a bottom-up BGRA bitmap twice as high as the picture, for its AND mask (all clear: the alpha decides)
        bits = bytearray()
        for y in range(s - 1, -1, -1):
            for r, g, b, a in px[y * s:(y + 1) * s]:
                bits += bytes((b, g, r, a))
        mask = b'\0' * (((s + 31) // 32 * 4) * s)
        images.append(struct.pack('<IiiHHIIiiII', 40, s, s * 2, 1, 32, 0, len(bits) + len(mask), 0, 0, 0, 0) +
                      bytes(bits) + mask)
    head = struct.pack('<HHH', 0, 1, len(sizes))
    at = len(head) + 16 * len(sizes)
    for s, im in zip(sizes, images):
        head += struct.pack('<BBBBHHII', s % 256, s % 256, 0, 0, 1, 32, len(im), at)
        at += len(im)
    open(out, 'wb').write(head + b''.join(images))


def wav_read(path):
    """a 16-bit PCM WAV's channels, rate and samples (interleaved)"""
    d = open(path, 'rb').read()
    assert d[:4] == b'RIFF' and d[8:12] == b'WAVE', path
    i, fmt, data = 12, None, None
    while i + 8 <= len(d):
        t, n = d[i:i + 4], struct.unpack_from('<I', d, i + 4)[0]
        if t == b'fmt ':
            fmt = struct.unpack_from('<HHIIHH', d, i + 8)
        elif t == b'data':
            data = d[i + 8:i + 8 + n]
        i += 8 + n + (n & 1)
    kind, chans, rate, _, _, bits = fmt
    assert kind == 1 and bits == 16, fmt
    return chans, rate, list(struct.unpack('<%dh' % (len(data) // 2), data))


def wav_bytes(chans, rate, s):
    raw = struct.pack('<%dh' % len(s), *s)
    return (b'RIFF' + struct.pack('<I', 36 + len(raw)) + b'WAVEfmt ' +
            struct.pack('<IHHIIHH', 16, 1, chans, rate, rate * chans * 2, chans * 2, 16) + b'data' +
            struct.pack('<I', len(raw)) + raw)


def banner_wav(out):
    chans, rate, s = wav_read(os.path.join(ART, 'truelove.wav'))
    part = s[4 * rate * chans:7 * rate * chans]
    n, fade = len(part) // chans, rate // 100
    for i in range(fade):
        for c in range(chans):
            part[i * chans + c] = int(part[i * chans + c] * i / fade)
            part[(n - 1 - i) * chans + c] = int(part[(n - 1 - i) * chans + c] * i / fade)
    open(out, 'wb').write(wav_bytes(chans, rate, part))


def snd0(out, atracdenc):
    """atracdenc's ATRAC3 in a RIFF with Sony's fact (1093 samples skipped) and smpl chunks, in place of atracdenc's
    own. truelove.wav is one whole loop: it is encoded with its first RUN_ON samples again after its end, and the
    loop runs from RUN_ON to the end, exactly one length of it"""
    chans, rate, s = wav_read(os.path.join(ART, 'truelove.wav'))
    assert chans == 2 and rate == 44100, (chans, rate)
    s = s + s[:RUN_ON * chans]
    with tempfile.TemporaryDirectory() as tmp:
        wav, at3 = os.path.join(tmp, 'in.wav'), os.path.join(tmp, 'out.at3')
        open(wav, 'wb').write(wav_bytes(chans, rate, s))
        subprocess.run([atracdenc, '-e', 'atrac3', '-i', wav, '-o', at3], capture_output=True, check=True)
        d = open(at3, 'rb').read()
    i, fmt, frames = 12, None, None
    while i + 8 <= len(d):
        t, n = d[i:i + 4], struct.unpack_from('<I', d, i + 4)[0]
        if t == b'fmt ':
            fmt = d[i:i + 8 + n]
        elif t == b'data':
            frames = d[i + 8:]          # all of its frames, past the size some versions' header gives
            break
        i += 8 + n + (n & 1)
    assert fmt is not None and frames is not None, 'atracdenc wrote no fmt or data'
    align = struct.unpack_from('<H', fmt, 20)[0]
    frames = frames[:len(frames) // align * align]
    n = len(s) // chans
    smpl = (b'smpl' + struct.pack('<10I', 60, 0, 0, 22676, 60, 0, 0, 0, 1, 0) +
            struct.pack('<6I', 0, 0, RUN_ON + SKIP, n - 1 + SKIP, 0, 0))
    body = (b'WAVE' + fmt + b'fact' + struct.pack('<III', 8, n, SKIP) + smpl + b'data' +
            struct.pack('<I', len(frames)) + frames)
    open(out, 'wb').write(b'RIFF' + struct.pack('<I', len(body)) + body)


def c_logo(out, h):
    """the logo h high as a C header for port/sdl/front_art.c: its size and straight RGBA bytes"""
    lw, lh, logo = premultiplied(os.path.join(ART, 'cvs2_logo.png'))
    w = round(lw * h / lh)
    px = unpremultiplied(resize(lw, lh, logo, w, h))
    lines = ['/* CvS2\'s logo, %dx%d RGBA, made by port/tools/art.py c-logo from port/data/art/cvs2_logo.png */' % (w, h),
             '#define FRONT_LOGO_W %d' % w, '#define FRONT_LOGO_H %d' % h,
             'static const unsigned char front_logo_rgba[] = {']
    flat = [v for p in px for v in p]
    for i in range(0, len(flat), 32):
        lines.append(','.join(str(v) for v in flat[i:i + 32]) + ',')
    lines.append('};')
    open(out, 'w', newline='\n').write('\n'.join(lines) + '\n')


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    kind, out = sys.argv[1:3]
    if kind == 'ctr-icon':
        write_png(out, 48, 48, icon(48, True))
    elif kind == 'ctr-icon24':
        write_png(out, 24, 24, icon(24, True))
    elif kind == 'ctr-banner':
        write_png(out, 256, 128, logo_on_diamonds(256, 128, 118))
    elif kind == 'ctr-wav':
        banner_wav(out)
    elif kind == 'psp-icon0':
        write_png(out, 144, 80, logo_on_diamonds(144, 80, 76))
    elif kind == 'psp-pic1':
        # the background with the logo at the bottom right, below the XMB's icon and title
        write_png(out, 480, 272, logo_on_background(480, 272, 124, 480 - 178 - 12, 272 - 124 - 10))
    elif kind == 'psp-snd0':
        snd0(out, sys.argv[3])
    elif kind == 'vita-icon0':
        write_png8(out, 128, 128, icon(128, True))
    elif kind == 'vita-bg':
        # the LiveArea's ground: background.png with the logo at the right
        lw, lh, _ = premultiplied(os.path.join(ART, 'cvs2_logo.png'))
        nw = min(round(lw * 200 / lh), 840 - 80)
        write_png8(out, 840, 500, logo_on_background(840, 500, 200, 840 - nw - 40, 500 - 200 - 40))
    elif kind == 'vita-border':
        vita_border(out)
    elif kind == 'vita-startup':
        write_png8(out, 280, 158, logo_on_diamonds(280, 158, 140))
    elif kind == 'win-ico':
        ico(out)
    elif kind == 'png256':
        write_png(out, 256, 256, icon(256, False))
    elif kind == 'c-logo':
        c_logo(out, 112)
    elif kind.startswith('c-ground-'):
        w, h = kind[len('c-ground-'):].split('x')
        c_ground(out, int(w), int(h))
    else:
        sys.exit(__doc__)


main()
