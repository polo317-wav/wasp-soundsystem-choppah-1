#!/usr/bin/env python3
"""The film's pages (film.js): 128 x 64, one bit, as the relief stands them up; strips of several pictures side by side for
the ones that move. Writes media/film/*.png.   film_pages.py FONT.ttf PLATTER.png WAVE.raw
FONT: lib/wasp-pixel.woff2 unpacked; PLATTER: the simulator's picture of SCRATCH (240 x 240); WAVE: a voice, 16 bit mono"""
import math, pathlib, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont
here = pathlib.Path(__file__).resolve().parent.parent
out = here / "media/film"; out.mkdir(exist_ok=True)
F = lambda px: ImageFont.truetype(sys.argv[1], px)
FG, BG = (251, 210, 0), (26, 21, 3)

def page():
    im = Image.new("L", (128, 64), 0); d = ImageDraw.Draw(im); d.fontmode = "1"; return im, d
def bar(d, left, right=""):
    d.rectangle((0, 0, 127, 10), fill=255); f = F(PX)
    d.text((2, TOP), left, 0, font=f); w = d.textlength(right, font=f); d.text((126 - w, TOP), right, 0, font=f)
def save(name, pics):
    strip = Image.new("1", (128 * len(pics), 64)); [strip.paste(p.point(lambda v: 255 if v > 127 else 0).convert("1"), (128 * i, 0)) for i, p in enumerate(pics)]
    strip.save(out / f"{name}.png", optimize=True)
    still = pics[len(pics) // 2 if name == "scratch" else 0].point(lambda v: 255 if v > 127 else 0).resize((512, 256), 0)
    a = np.where(np.array(still)[..., None] > 0, np.uint8(FG), np.uint8(BG)); Image.fromarray(a).quantize(2).save(out / f"{name}_still.png", optimize=True)

# the pixel font at its own size
from fontTools.ttLib import TTFont
PX = int(sys.argv[4]) if len(sys.argv) > 4 else 8; TOP = int(sys.argv[5]) if len(sys.argv) > 5 else 1

# 1. his graffiti, the word WASP
g = np.array(Image.open(here / "media/graffiti.webp").convert("RGB").crop((0, 0, 1034, 565))).astype(int)
lit = ((g[..., 0] > 200) & (g[..., 1] > 90)).astype(np.uint8) * 255
im = Image.new("L", (128, 64), 0); w = 116; im.paste(Image.fromarray(lit).resize((w, 63), Image.BOX).point(lambda v: 255 if v > 118 else 0), (6, 0)); save("graffiti", [im])

# 2. VOICE: the waveform, the slice playing lit up from top to bottom
wav = np.fromfile(sys.argv[3], "<i2").astype(float); n = 128; pk = np.array([np.abs(c).max() for c in np.array_split(wav[:66150], n)]); pk = pk / pk.max()
pics = []
for s in range(16):
    im, d = page(); bar(d, "VOICE", "SLICE %d" % (s + 1))
    for x in range(n):
        h = max(0, int(pk[x] * 21 + .5)); on = x // 8 == s
        if on: d.line((x, 13, x, 57), fill=255)
        if x % 2 == 0 or on: d.line((x, 35 - h, x, 35 + h), fill=0 if on else 255)
    for k in range(17): d.line((min(127, k * 8), 60, min(127, k * 8), 63 if k % 4 else 58), fill=255)
    pics.append(im)
save("voice", pics)

# 3. SCRATCH: the record, its label his wasp, to and fro
face = Image.open(sys.argv[2]).convert("RGB").crop((34, 80, 106, 152)); f = np.array(face).astype(int)
face = Image.fromarray((((f[..., 0] > 190) & (f[..., 1] > 150) & (f[..., 2] < 90)) | (f.min(-1) > 200)).astype(np.uint8) * 255)
pics = []
for a in np.linspace(38, -52, 10):
    im, d = page(); cx, cy = 42, 32
    for r in (62, 56, 50, 44, 38):
        for k in range(int(r * 3.2)):
            t = 2 * math.pi * k / int(r * 3.2) + math.radians(-a); x, y = round(cx + r * math.cos(t)), round(cy + r * math.sin(t))
            if (k % 8 < 5 or r == 62) and x < 88: d.point((x, y), 255)
    lab = face.rotate(a, Image.BICUBIC).resize((62, 62), Image.LANCZOS).point(lambda v: 255 if v > 120 else 0)
    m = Image.new("L", (62, 62), 0); ImageDraw.Draw(m).ellipse((0, 0, 61, 61), fill=255); im.paste(lab, (cx - 31, cy - 31), m)
    d.rectangle((90, 0, 127, 63), fill=0); d.line((90, 0, 90, 63), fill=255)
    for y, t, on in ((4, "MOVE", 0), (15, "BABY", 1), (34, "RATE", 0), (45, "1/8", 1)):
        if on: d.rectangle((93, y - 2, 127, y + 9), fill=255)
        d.text((95, y), t, 0 if on else 255, font=F(PX))
    pics.append(im)
save("scratch", pics)

# 4. a kick through HOT DRIVE: the hit, the tail bent into a wall
pics = []
for q in range(4):
    im, d = page(); bar(d, "KICK", "HOT DRIVE")
    ph = 0
    for x in range(128):
        t = x / 128; fr = .035 + .28 * math.exp(-t * 22); ph += fr; e = min(1, 1.25 * math.exp(-t * 1.6)); v = math.tanh(math.sin(2 * math.pi * ph) * (4 + q)) * e
        h = int(abs(v) * 24); y = 38
        if v > 0: d.line((x, y - h, x, y), fill=255)
        else: d.line((x, y, x, y + h), fill=255)
    pics.append(im)
save("kick", pics)

# 5. the FM-1 itself, keys going down in time
pics = []
SEQ = [(0, 16), (4, None), (8, 20), (3, None), (9, 18), (12, None), (4, 24), (14, 26)]
for low, up in SEQ:
    im, d = page(); d.rounded_rectangle((1, 0, 126, 63), 6, outline=255); d.rounded_rectangle((2, 1, 125, 62), 5, outline=255)
    for x in (9, 23, 79, 90, 101, 112): d.ellipse((x, 6, x + 6, 12), fill=255); d.point((x + 3, 7), 0); d.point((x + 3, 8), 0)
    for x in (9, 23): d.ellipse((x, 18, x + 6, 24), fill=255); d.point((x + 3, 19), 0); d.point((x + 3, 20), 0)
    d.rectangle((40, 5, 68, 29), outline=255); s = SEQ.index((low, up))
    for x in range(12): h = int(abs(math.sin(x * 1.7) * math.cos(x * .8 + 1)) * 9) + 1; d.line((43 + x * 2, 17 - h, 43 + x * 2, 17 + h), fill=255)
    for r in range(2):
        for i in range(6): d.rectangle((78 + i * 7, 17 + r * 7, 82 + i * 7, 21 + r * 7), fill=255)
    for i in range(16):
        x = 8 + i * 7
        d.rectangle((x, 46, x + 5, 59), fill=255, outline=255)
        if i == low: d.rectangle((x + 1, 47, x + 4, 58), fill=0)
    for j, a in enumerate((0, 1, 2, 4, 5, 7, 8, 9, 11, 12, 14)):
        x = 8 + a * 7 + 4; d.rectangle((x, 33, x + 5, 43), fill=255)
        if up is not None and up - 16 == j: d.rectangle((x + 1, 34, x + 4, 42), fill=0)
    pics.append(im)
save("fm1", pics)

# the graffiti as ink on the yellow, for the still hero
a = np.array(Image.open(out / "graffiti.png").convert("L")); ink = np.zeros((64, 128, 4), np.uint8); ink[a > 0] = (19, 16, 10, 255); Image.fromarray(ink).save(out / "graffiti_ink.png", optimize=True)
