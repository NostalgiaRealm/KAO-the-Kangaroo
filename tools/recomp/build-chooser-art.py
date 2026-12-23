#!/usr/bin/env python3
"""The language chooser's pictures and sounds (PD209), from the original disc and kao.pak. Needs Pillow and numpy.

  python3 tools/recomp/build-chooser-art.py [--out recomp/web/chooser]

  stage.webp   the launcher's own picture (disc data/eng_normal.jpg, 640x398) three times as large, cut out with
               data/mask.bmp; its seven buttons are painted black, the page draws the language ovals over them
  scene.webp   the middle of it for an upright screen: Kao and the lagoon, the corners the buttons covered filled in
  logo.webp    the title, cut out
  glove.webp   Kao's right glove, cut out: the chooser's pointer
  names.webp   the seven language names in the game's menu letters (misc/fontstga, kao.pak), one row each
  move.wav, punch.wav   the menu's sound of moving (engine/mnu_move) and Kao's punch (engine/punch)
"""
import argparse, io, os, sys
import numpy as np
from PIL import Image, ImageChops, ImageDraw, ImageFilter
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from kao_formats import pak_members  # noqa: E402

ap = argparse.ArgumentParser()
ap.add_argument('--out', default=os.path.join(ROOT, 'recomp', 'web', 'chooser'))
OUT = ap.parse_args().out
os.makedirs(OUT, exist_ok=True)
DISC = os.path.join(ROOT, 'original-game', 'disc', 'data')
K = 3
# the launcher's buttons in its picture: left, top, right, bottom (with their black edge), as recomp/web/chooser.js
BUTTONS = [(49, 95, 234, 161), (17, 165, 229, 231), (40, 243, 243, 303), (242, 294, 390, 350),
           (404, 95, 583, 161), (408, 166, 613, 231), (396, 243, 597, 303)]
NAMES = ['ENGLISH', 'NEDERLANDS', 'DEUTSCH', 'FRANÇAIS', 'ESPAÑOL', 'ITALIANO', 'POLSKI']

big = lambda im: im.resize((im.width * K, im.height * K), Image.LANCZOS)
picture = Image.open(os.path.join(DISC, 'eng_normal.jpg')).convert('RGB')
shape = ImageChops.invert(Image.open(os.path.join(DISC, 'mask.bmp')).convert('L'))


def ellipse_mask(size, box, grow=0):
    m = Image.new('L', (size[0] * 4, size[1] * 4))
    l, t, r, b = box
    ImageDraw.Draw(m).ellipse([(l - grow) * 4, (t - grow) * 4, (r + grow) * 4, (b + grow) * 4], fill=255)
    return m.resize(size, Image.LANCZOS)


def save(im, name, quality=86):
    im.save(os.path.join(OUT, name), 'WEBP', quality=quality, method=6, alpha_quality=95)


# --- the stage
stage = big(picture).filter(ImageFilter.UnsharpMask(2, 60, 2))
alpha = big(shape.filter(ImageFilter.GaussianBlur(0.6))).point(lambda v: max(0, min(255, (v - 96) * 4)))
for b in BUTTONS:
    stage.paste((0, 0, 0), None, ellipse_mask(stage.size, [v * K for v in b]))
stage.putalpha(alpha)
save(stage, 'stage.webp')

# --- the upright scene: the buttons' ellipses filled from around them (diffusion), then the crop
a = np.asarray(picture).astype(np.float64)
hole = np.zeros(a.shape[:2], bool)
for b in BUTTONS:
    hole |= np.asarray(ellipse_mask(picture.size, b, 6)) > 8
L, T, R, B = 214, 104, 408, 294                        # under the title, above the lowest button
fill = a.copy()
yy, xx = np.nonzero(~hole)
for y, x in zip(*np.nonzero(hole)):                      # start: the nearest seen pixel of the row, towards the middle
    if L - 4 <= x <= R + 4 and y < 294:
        step = 1 if x < 320 else -1
        q = x
        while hole[y, q]:
            q += step
        row = 268 + (268 - y) // 3 if step > 0 and 236 <= y < 268 else y     # not Kao's glove: the ground below it
        fill[y, x] = a[row, min(max(q + step * abs(q - x), 0), 639)]
for _ in range(60):                                      # a light blend over the seam
    n = (np.roll(fill, 1, 0) + np.roll(fill, -1, 0) + np.roll(fill, 1, 1) + np.roll(fill, -1, 1)) / 4
    edge = hole & ~(np.roll(hole, 2, 1) & np.roll(hole, -2, 1))
    fill[edge] = n[edge]
scene = big(Image.fromarray(fill.clip(0, 255).astype(np.uint8)).crop((L, T, R, B))).filter(ImageFilter.UnsharpMask(2, 60, 2))
save(scene, 'scene.webp', 84)

# --- the title: everything a flood from outside cannot reach through pixels that are not its black edge
box = (226, 0, 418, 108)
part = np.asarray(picture.crop(box)).astype(int)
dark = part.max(2) < 40
h, w = dark.shape
top = np.asarray(shape.crop(box)) < 128                  # outside the launcher's own cut-out
out = np.zeros((h, w), bool)
todo = [(y, x) for y in range(h) for x in (0, w - 1)] + [(h - 1, x) for x in range(w)] + list(zip(*np.nonzero(top)))
while todo:
    y, x = todo.pop()
    if 0 <= y < h and 0 <= x < w and not out[y, x] and (top[y, x] or not dark[y, x]):
        out[y, x] = True
        todo += [(y + 1, x), (y - 1, x), (y, x + 1), (y, x - 1)]
keep = Image.fromarray(((~out) * 255).astype(np.uint8))
keep = keep.filter(ImageFilter.MinFilter(7)).filter(ImageFilter.MaxFilter(7))     # the frame's thin black lines beside it
seen = np.asarray(keep) > 0                              # only the piece the letters are in
lab = np.zeros_like(seen)
todo = [(50, 60)]
while todo:
    y, x = todo.pop()
    if 0 <= y < h and 0 <= x < w and seen[y, x] and not lab[y, x]:
        lab[y, x] = True
        todo += [(y + 1, x), (y - 1, x), (y, x + 1), (y, x - 1)]
m = big(Image.fromarray((lab * 255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(0.7))).point(lambda v: max(0, min(255, (v - 90) * 4)))
logo = big(picture.crop(box)).filter(ImageFilter.UnsharpMask(2, 60, 2))
logo.putalpha(m)
save(logo.crop(m.getbbox()), 'logo.webp')

# --- the glove: the red pixels' hull
box = (306, 202, 364, 262)
g = np.asarray(picture.crop(box)).astype(int)
red = (g[..., 0] > 105) & (g[..., 1] < 62) & (g[..., 2] < 62)
red[:, :5] = False
pts = sorted(set((int(x), int(y)) for y, x in zip(*np.nonzero(red))))


def half(ps):
    out = []
    for p in ps:
        while len(out) > 1 and (out[-1][0] - out[-2][0]) * (p[1] - out[-2][1]) - (out[-1][1] - out[-2][1]) * (p[0] - out[-2][0]) <= 0:
            out.pop()
        out.append(p)
    return out


hull = half(pts)[:-1] + half(pts[::-1])[:-1]
m = Image.new('L', ((box[2] - box[0]) * K, (box[3] - box[1]) * K))
ImageDraw.Draw(m).polygon([(x * K + K // 2, y * K + K // 2) for x, y in hull], fill=255)
glove = big(picture.crop(box))
rim = m.filter(ImageFilter.MaxFilter(9)).filter(ImageFilter.GaussianBlur(1))      # a black edge, as the title has
body = m.filter(ImageFilter.GaussianBlur(1))
im = Image.new('RGBA', glove.size)
im.paste((0, 0, 0, 255), None, rim)
im.paste(glove, None, body)
im.putalpha(rim)
save(im.crop(rim.getbbox()), 'glove.webp', 90)

# --- the names
pak = open(os.path.join(ROOT, 'original-game', 'installed', 'kao.pak'), 'rb').read()
want = {'waves.win/engine/mnu_move.wav': 'move.wav', 'waves.win/engine/punch.wav': 'punch.wav'}
glyphs, sounds = {}, {}
for name, at, size in pak_members(pak):
    data = pak[at:at + size]
    n = name.replace('\\', '/').lower()
    if n.startswith('misc/fontstga/') and n.endswith('.tga'):
        glyphs[n[14:-4]] = data
    elif n in want:
        sounds[want[n]] = data
assert len(sounds) == 2, sounds.keys()
for f, data in sounds.items():
    open(os.path.join(OUT, f), 'wb').write(data)
FILE = {'Ñ': 'esp_n2przecinek'}


def glyph(c):
    if c == 'Ç':                                         # no French text of the game has it: C with the comma as cedilla
        im = Image.new('RGBA', (48, 60))
        im.alpha_composite(glyph('C').crop((0, 0, 48, 48)))
        t = glyph(',')
        t = t.crop(t.getchannel('A').getbbox())
        im.alpha_composite(t, (24 - t.width // 2 - 2, 60 - t.height - 1))
        return im
    g = Image.open(io.BytesIO(glyphs[{',': 'coma'}.get(c, FILE.get(c, c.lower()))])).convert('RGBA')
    im = Image.new('RGBA', (48, 60))
    im.alpha_composite(g, (0, 0))
    return im


rows = []
for name in NAMES:
    line, x = Image.new('RGBA', (48 * len(name), 60)), 0
    for c in name:
        g = glyph(c)
        l, _, r, _ = g.getchannel('A').getbbox()
        line.alpha_composite(g.crop((l, 0, r, 60)), (x, 0))
        x += r - l + 1
    rows.append(line.crop((0, 0, x, 60)))
CW, CH, PAD = 420, 76, 8                                 # one cell; the longest name fills its width
SHEET = (CW * 13 // 10, CH * len(rows) * 13 // 10)
sheet = Image.new('RGBA', (CW * 2, CH * 2 * len(rows)))
for i, line in enumerate(rows):
    s = min((CW - 2 * PAD) / line.width, 1)
    line = line.resize((round(line.width * s * 2), round(60 * s * 2)), Image.LANCZOS)
    cell = Image.new('RGBA', (CW * 2, CH * 2))
    cell.alpha_composite(line, ((CW * 2 - line.width) // 2, (CH * 2 - line.height) // 2))
    edge = cell.getchannel('A').filter(ImageFilter.MaxFilter(13)).filter(ImageFilter.GaussianBlur(1.2))
    ink = Image.new('RGBA', cell.size, (20, 8, 0, 255))
    ink.putalpha(edge)
    ink.alpha_composite(cell)
    sheet.paste(ink, (0, CH * 2 * i))
save(sheet.resize(SHEET, Image.LANCZOS), 'names.webp', 72)
for f in sorted(os.listdir(OUT)):
    print(f.ljust(12), os.path.getsize(os.path.join(OUT, f)))
