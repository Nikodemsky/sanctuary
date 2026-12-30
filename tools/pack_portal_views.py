#!/usr/bin/env python3
"""Pictures for the "Personalized portals" option: folders of PNG frames -> Missiles/PortalView/*.PVW

    python tools/pack_portal_views.py <personalized-portals folder> [output folder]

Default output: assets/TH_ns_assets/Missiles/PortalView (then run tools/pack_assets.py). Needs numpy and Pillow.

Input: one folder per picture and flame colour, <name>_zolty (yellow) and <name>_niebieski (blue), each with
klatki/ (full colours) and klatki_paleta/ (the same in game colours, palette indices 128-254 and black):
otwieranie_01..16.png (opening) and petla_01..16.png (loop), 96x128, no half transparent pixels.

Names: 27_Infested_Cellar -> D27 (the number of the level, enums.h DUN_27_...), Katedra_35 -> B1_1 (biome 1, the
picture made in the first of its four palettes, see ViewPalettes in src/PortalView.cpp), tristram -> TOWN,
ravenholm -> D44. Then _Y or _B.

PVW: "PVW1", x, y, w, h (the part of the 96x128 frame that is stored), 256 x (red, green, blue, game palette index),
then 32 frames (16 opening, 16 loop) of w*h pixels one after another, each pixel = an entry of that palette, 0 =
transparent. The pixels are packed against the previous frame: byte n < 128 = n + 1 pixels as in the previous frame,
otherwise n - 127 new pixels follow. Every entry has one game colour, so the 8-bit look is exactly klatki_paleta.
Entry 255 is not used.
"""
import os, re, sys
import numpy as np
from PIL import Image

BIOMES = {'Katedra': (1, (35, 132, 236)), 'Katakumby': (2, (36, 135, 240)), 'Jaskinie': (3, (11, 41, 74)),
          'Pieklo': (4, (108, 405, 720)), 'Krypta': (5, (37, 139, 248)), 'Otchlan': (6, (19, 74, 132))}
TOWN_PAL = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'portal_views_palette.png')  # indices 128-254


def out_name(name):
    base, colour = name.rsplit('_', 1)
    c = {'zolty': 'Y', 'niebieski': 'B'}.get(colour.lower())
    if not c: return None
    if base.lower().startswith('tristram'): return 'TOWN_' + c
    if base.lower().startswith('ravenholm'): return 'D44_' + c
    m = re.match(r'(\d+)_', base)
    if m: return 'D%d_%s' % (int(m.group(1)), c)
    m = re.match(r'([A-Za-z]+)_(\w+)$', base)
    if m and m.group(1).capitalize() in BIOMES:
        n, pals = BIOMES[m.group(1).capitalize()]
        return 'B%d_%d_%s' % (n, 4 if m.group(2).lower() == 'oryginalna' else pals.index(int(m.group(2))) + 1, c)
    return None


def quantize(rgb, game, limit=254):
    """rgb Nx3, game N -> (entries, index of each pixel); an entry never mixes two game colours"""
    key = (game.astype(np.int64) << 24) | (rgb[:, 0].astype(np.int64) << 16) | (rgb[:, 1].astype(np.int64) << 8) | rgb[:, 2]
    uniq, inv, count = np.unique(key, return_inverse=True, return_counts=True)
    inv = inv.reshape(-1)
    c = np.stack([(uniq >> 16) & 255, (uniq >> 8) & 255, uniq & 255], 1).astype(np.float64)
    g = uniq >> 24
    def cost(ix):
        w = count[ix]; m = (c[ix] * w[:, None]).sum(0) / w.sum()
        return ((c[ix] - m) ** 2 * w[:, None]).sum(0)
    boxes = [np.flatnonzero(g == v) for v in np.unique(g)]
    assert len(boxes) <= limit
    costs = [cost(b) for b in boxes]
    while len(boxes) < limit:
        k = max(range(len(boxes)), key=lambda i: costs[i].sum())
        if costs[k].sum() == 0: break
        b = boxes[k]; axis = int(costs[k].argmax()); v = c[b, axis]
        m = (v * count[b]).sum() / count[b].sum()
        lo, hi = b[v <= m], b[v > m]
        boxes[k] = lo; costs[k] = cost(lo); boxes.append(hi); costs.append(cost(hi))
    entry = np.zeros(len(uniq), np.int64); pal = np.zeros((256, 4), np.uint8)
    for i, b in enumerate(boxes, 1):
        entry[b] = i
        pal[i, :3] = np.rint((c[b] * count[b][:, None]).sum(0) / count[b].sum()); pal[i, 3] = g[b[0]]
    return pal, entry[inv]


def pack(frames):
    out = bytearray(); prev = np.zeros_like(frames[0])
    for f in frames:
        same = f == prev; i = 0; n = len(f)
        while i < n:
            e = i
            if same[i]:
                while e < n and e - i < 128 and same[e]: e += 1
                out.append(e - i - 1)
            else:
                while e < n and e - i < 128 and not (same[e:e + 2].all()): e += 1   # a single equal pixel stays inside
                out.append(e - i + 127); out += bytes(f[i:e])
            i = e
        prev = f
    return bytes(out)


def unpack(data, size):
    p = 0; prev = np.zeros(size, np.uint8); frames = []
    for _ in range(32):
        f = prev.copy(); i = 0
        while i < size:
            n = data[p]; p += 1
            if n < 128: i += n + 1
            else:
                n -= 127; f[i:i + n] = np.frombuffer(data, np.uint8, n, p); p += n; i += n
        assert i == size
        frames.append(f); prev = f
    assert p == len(data)
    return frames


def convert(folder, lut):
    T, G, A = [], [], []
    for part in ('otwieranie', 'petla'):
        for i in range(1, 17):
            t = np.array(Image.open('%s/klatki/%s_%02d.png' % (folder, part, i)).convert('RGBA'))
            q = np.array(Image.open('%s/klatki_paleta/%s_%02d.png' % (folder, part, i)).convert('RGBA'))
            assert t.shape == q.shape == (128, 96, 4), folder
            a = t[..., 3]
            assert (a == q[..., 3]).all() and ((a == 0) | (a == 255)).all(), folder
            A.append(a > 0); T.append(t[..., :3])
            k = (q[..., 0].astype(int) << 16) | (q[..., 1].astype(int) << 8) | q[..., 2]
            G.append(np.vectorize(lambda v: lut[v], otypes=[np.uint8])(np.where(a > 0, k, 0)))
    T, G, A = np.array(T), np.array(G), np.array(A)
    any_ = A.any(0); ys, xs = np.flatnonzero(any_.any(1)), np.flatnonzero(any_.any(0))
    y0, y1, x0, x1 = ys[0], ys[-1] + 1, xs[0], xs[-1] + 1
    pal, ix = quantize(T[A], G[A])
    P = np.zeros(A.shape, np.uint8); P[A] = ix
    assert (pal[P, 3][A] == G[A]).all()
    err = np.abs(pal[P, :3][A].astype(int) - T[A]).mean()
    crop = P[:, y0:y1, x0:x1].reshape(32, -1); body = pack(crop)
    assert (np.array(unpack(body, crop.shape[1])) == crop).all()
    return b'PVW1' + bytes([x0, y0, x1 - x0, y1 - y0]) + pal.tobytes() + body, err


def job(a):
    src, dst, lut = a
    data, err = convert(src, lut)
    open(dst, 'wb').write(data)
    return os.path.basename(src), os.path.basename(dst), len(data), err


if __name__ == '__main__':
    if len(sys.argv) < 2: sys.exit(__doc__)
    src = sys.argv[1]
    dst = sys.argv[2] if len(sys.argv) > 2 else os.path.join(os.path.dirname(os.path.abspath(__file__)), '../assets/TH_ns_assets/Missiles/PortalView')
    os.makedirs(dst, exist_ok=True)
    lut = {0: 0}
    for i, c in enumerate(np.array(Image.open(TOWN_PAL).convert('RGB')).reshape(-1, 3)):
        lut.setdefault(int(c[0]) << 16 | int(c[1]) << 8 | int(c[2]), 128 + i)
    jobs = []
    for name in sorted(os.listdir(src)):
        o = out_name(name)
        if o: jobs.append((os.path.join(src, name), os.path.join(dst, o + '.PVW'), lut))
        else: print('skipped:', name)
    from concurrent.futures import ProcessPoolExecutor
    total = 0
    with ProcessPoolExecutor() as pool:
        for a, b, n, e in pool.map(job, jobs):
            total += n; print('%-34s %-10s %7d B  mean colour error %.2f' % (a, b, n, e))
    print(len(jobs), 'files', total, 'B')
