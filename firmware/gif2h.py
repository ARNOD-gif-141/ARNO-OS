#!/usr/bin/env python3
"""
Convert YOUR OWN gif into bootlogo.h (128x64 mono) for the ARNO OS boot animation.

  python gif2h.py my_boot.gif
  python gif2h.py my_boot.gif --invert            # if black/white look swapped
  python gif2h.py my_boot.gif --threshold 50      # lower = brighter / thicker lines
  python gif2h.py my_boot.gif --mode dither       # for photos / shaded pictures

What it does for you:
  * AUTO-CROPS the empty border around the picture, so a small logo on a big black
    canvas is enlarged to fill the screen (this is what makes the logo big).
  * Keeps the bottom 9 rows free for the loading bar the firmware draws.
  * Keeps every frame (up to --max-frames) so the animation really plays.
"""
import argparse
from PIL import Image, ImageSequence, ImageFilter

ap = argparse.ArgumentParser()
ap.add_argument("input")
ap.add_argument("--out", default="bootlogo.h")
ap.add_argument("--ms", type=int, default=0, help="ms per frame (0 = use the GIF's own timing)")
ap.add_argument("--max-frames", type=int, default=100, help="~1 KB flash per frame")
ap.add_argument("--mode", choices=["threshold", "dither"], default="")
ap.add_argument("--threshold", type=int, default=34, help="0-255 brightness cutoff (threshold mode)")
ap.add_argument("--thicken", type=int, default=-1, help="0 = off, 1 = slightly thicker thin lines (keeps line art visible when shrunk)")
ap.add_argument("--bar", type=int, default=0, help="rows kept free at the bottom for the loading bar")
ap.add_argument("--pad", type=int, default=3, help="empty pixels kept around the cropped picture")
ap.add_argument("--area-w", type=int, default=58, help="width of the picture area (rest of the screen is used for the ARNO OS text)")
ap.add_argument("--align", choices=["left", "center"], default="left")
ap.add_argument("--no-crop", action="store_true", help="do not auto-crop the empty border")
ap.add_argument("--invert", action="store_true", help="swap black/white")
ap.add_argument("--slot", type=int, default=0, help="0 = Transformer, 1 = The Bird, 2 = Glitch, 3 = LIB, 4 = Ultra (slots 2-4 are full-screen)")
ap.add_argument("--full", action="store_true", help="full-screen picture (128x64, centred, no text area)")
ap.add_argument("--preview", default="", help="optional PNG file showing a few frames enlarged")
a = ap.parse_args()
if a.slot >= 2: a.full = True
if a.full: a.area_w = 128; a.align = "center"
if a.thicken < 0: a.thicken = 1 if a.slot in (1, 2, 3) else 0   # Bird: slightly thicker lines so the thin parts stay visible
if not a.mode: a.mode = "dither" if a.slot in (0, 4) else "threshold"   # Transformer = shaded art (ordered dither), Bird = flat shapes (clean threshold)

img = Image.open(a.input)
frames, durs = [], []
for f in ImageSequence.Iterator(img):
    rgba = f.convert("RGBA")
    bg = Image.new("RGBA", rgba.size, (0, 0, 0, 255))
    bg.alpha_composite(rgba)
    frames.append(bg.convert("L"))
    durs.append(f.info.get("duration", 80) or 80)

step = max(1, -(-len(frames) // a.max_frames))
frames, durs = frames[::step], [sum(durs[i:i + step]) for i in range(0, len(durs), step)][: len(frames)]
ms = a.ms or max(30, min(200, int(sum(durs) / len(durs))))   # = the GIF's real frame time

# ---- auto-crop: union of everything that is not (nearly) black in ANY frame
W0, H0 = frames[0].size
box = [W0, H0, 0, 0]
if not a.no_crop:
    for g in frames:
        b = g.point(lambda v: 255 if v > 40 else 0).getbbox()
        if b:
            box = [min(box[0], b[0]), min(box[1], b[1]), max(box[2], b[2]), max(box[3], b[3])]
if box[2] <= box[0] or box[3] <= box[1]:
    box = [0, 0, W0, H0]
box = [max(0, box[0] - a.pad), max(0, box[1] - a.pad), min(W0, box[2] + a.pad), min(H0, box[3] + a.pad)]
cw, ch = box[2] - box[0], box[3] - box[1]

AREA_W, AREA_H = a.area_w, 64 - a.bar
scale = min(AREA_W / cw, AREA_H / ch)
nw, nh = max(1, int(cw * scale)), max(1, int(ch * scale))
ox = 0 if a.align == "left" else (128 - nw) // 2
oy = (AREA_H - nh) // 2
print(f"source {W0}x{H0} -> cropped {cw}x{ch} -> on screen {nw}x{nh} px (was ~{int(cw * min(128 / W0, 64 / H0))} px wide before)")

blobs, previews = [], []
for g in frames:
    c = g.crop(tuple(box))
    if a.thicken:
        c = c.filter(ImageFilter.MaxFilter(3))
    c = c.resize((nw, nh), Image.LANCZOS)
    canvas = Image.new("L", (128, 64), 0)
    canvas.paste(c, (ox, oy))
    if a.mode == "dither":
        from PIL import ImageOps
        canvas = ImageOps.autocontrast(canvas.filter(ImageFilter.UnsharpMask(1, 120, 2)), cutoff=2)
        px = canvas.load()
        BAY = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]   # ordered (Bayer) dither: steady between frames, no flicker
        on = lambda x, y: px[x, y] > (BAY[y & 3][x & 3] * 16 + 8)
    else:
        px = canvas.load()
        on = lambda x, y: px[x, y] > a.threshold
    # clean-up: nothing outside the picture box, no stray single pixels / hairlines at the edges
    grid = [[bool(on(x, y)) if (ox <= x < ox + nw and oy <= y < oy + nh) else False for x in range(128)] for y in range(64)]
    def nb(x, y):
        return sum(1 for dy in (-1, 0, 1) for dx in (-1, 0, 1) if (dx or dy) and 0 <= x + dx < 128 and 0 <= y + dy < 64 and grid[y + dy][x + dx])
    kill = [(x, y) for y in range(64) for x in range(128) if grid[y][x] and nb(x, y) <= 1]
    for x, y in kill:
        grid[y][x] = False
    on = lambda x, y: grid[y][x]
    data, prev = [], Image.new("L", (128, 64), 0)
    pp = prev.load()
    for y in range(64):
        for xb in range(16):
            b = 0
            for bit in range(8):
                v = on(xb * 8 + bit, y)
                if a.invert:
                    v = not v
                pp[xb * 8 + bit, y] = 255 if v else 0
                b = (b << 1) | (1 if v else 0)
            data.append(b)
    blobs.append(data)
    previews.append(prev)

with open(a.out, "w") as o:
    o.write("// generated by gif2h.py\n#pragma once\n#include <Arduino.h>\n")
    fd = [max(30, min(500, int(x))) for x in durs]
    o.write(f"#define BOOT{a.slot}_N {len(blobs)}\n#define BOOT{a.slot}_MS {ms}\n#define BOOT{a.slot}_TOTAL {sum(fd)}\n")
    o.write(f"const uint16_t bootDur{a.slot}[BOOT{a.slot}_N] PROGMEM = {{" + ",".join(str(x) for x in fd) + "};\n")
    o.write(f"const uint8_t bootFrames{a.slot}[BOOT{a.slot}_N][1024] PROGMEM = {{\n")
    for data in blobs:
        o.write("{" + ",".join(str(v) for v in data) + "},\n")
    o.write("};\n")
print(f"wrote {a.out}: {len(blobs)} frames at {ms} ms, ~{len(blobs)} KB flash")

if a.preview:
    n = min(8, len(previews))
    idx = [int(i * (len(previews) - 1) / max(1, n - 1)) for i in range(n)]
    sheet = Image.new("L", (256 * 4 + 12, 128 * 2 + 4), 60)
    for k, i in enumerate(idx):
        p = previews[i].copy()
        pp = p.load()
        for x in range(62 if not a.full else 200, 128):                      # fake loading bar outline (right half only)
            for y in (56, 63):
                pp[x, y] = 255
        sheet.paste(p.resize((256, 128), Image.NEAREST), ((k % 4) * 260, (k // 4) * 132))
    sheet.save(a.preview)
