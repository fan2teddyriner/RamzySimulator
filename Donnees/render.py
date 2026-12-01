#!/usr/bin/env python3
"""Rend en PNG les captures produites par le banc de test Linux (commandes de dessin -> image).
Usage : python3 render.py /tmp/shots [sortie] [échelle]   (échelle 1.6 -> 1920x1120 ; police : Inter, proche de Segoe UI)"""
import sys, os
from PIL import Image, ImageDraw, ImageFont
src = sys.argv[1] if len(sys.argv) > 1 else "/tmp/shots"
out = sys.argv[2] if len(sys.argv) > 2 else src
S = float(sys.argv[3]) if len(sys.argv) > 3 else 1.6
SS = 2  # supersampling pour des bords lisses
K = S * SS
R = "/usr/share/fonts/opentype/inter/Inter-Regular.otf"; B = "/usr/share/fonts/opentype/inter/Inter-SemiBold.otf"
cache = {}
def font(sz, b):
    k = (sz, b)
    if k not in cache: cache[k] = ImageFont.truetype(B if b else R, max(6, int(sz * K * 0.97)))
    return cache[k]
def rgb(h): h = int(h, 16); return (h >> 16 & 255, h >> 8 & 255, h & 255)
def sc(v): return int(round(v * K))
W, H = 1200, 700
for fn in sorted(os.listdir(src)):
    if not fn.endswith(".cmd"): continue
    im = Image.new("RGBA", (sc(W), sc(H)), (16, 20, 26, 255)); d = ImageDraw.Draw(im)
    for line in open(os.path.join(src, fn), encoding="utf-8"):
        line = line.rstrip("\n")
        if not line: continue
        c0 = line[0]
        if c0 == "T":
            a = line.split(" ", 6); x, y, c, sz, b = int(a[1]), int(a[2]), a[3], int(a[4]), int(a[5])
            d.text((sc(x), sc(y)), a[6] if len(a) > 6 else "", font=font(sz, b), fill=rgb(c) + (255,), anchor="la")
            continue
        a = line.split()
        if c0 == "R":
            x, y, w, h = map(int, a[1:5])
            if w > 0 and h > 0: d.rectangle([sc(x), sc(y), sc(x + w) - 1, sc(y + h) - 1], fill=rgb(a[5]) + (255,))
        elif c0 == "Q":
            x, y, w, h, r = map(int, a[1:6]); al = int(a[7])
            if w <= 0 or h <= 0: continue
            if al >= 255: d.rounded_rectangle([sc(x), sc(y), sc(x + w) - 1, sc(y + h) - 1], radius=sc(r), fill=rgb(a[6]) + (255,))
            else:
                ov = Image.new("RGBA", im.size, (0, 0, 0, 0)); od = ImageDraw.Draw(ov)
                od.rounded_rectangle([sc(x), sc(y), sc(x + w) - 1, sc(y + h) - 1], radius=sc(r), fill=rgb(a[6]) + (al,))
                im = Image.alpha_composite(im, ov); d = ImageDraw.Draw(im)
        elif c0 == "G":
            x, y, w, h, r = map(int, a[1:6]); c1, c2 = rgb(a[6]), rgb(a[7])
            if w <= 0 or h <= 0: continue
            gw, gh = sc(w), sc(h); g = Image.new("RGBA", (gw, gh))
            gd = ImageDraw.Draw(g)
            for yy in range(gh):
                t = yy / max(1, gh - 1); gd.line([(0, yy), (gw, yy)], fill=tuple(int(c1[i] + (c2[i] - c1[i]) * t) for i in range(3)) + (255,))
            m = Image.new("L", (gw, gh), 0); ImageDraw.Draw(m).rounded_rectangle([0, 0, gw - 1, gh - 1], radius=sc(r), fill=255)
            im.paste(g, (sc(x), sc(y)), m); d = ImageDraw.Draw(im)
        elif c0 == "F":
            x, y, w, h, r = map(int, a[1:6])
            d.rounded_rectangle([sc(x), sc(y), sc(x + w) - 1, sc(y + h) - 1], radius=sc(r), outline=rgb(a[6]) + (255,), width=max(1, int(S * SS * 0.7)))
        elif c0 == "L": d.line([sc(int(a[1])), sc(int(a[2])), sc(int(a[3])), sc(int(a[4]))], fill=rgb(a[5]) + (255,), width=max(1, int(K * 0.6)))
        elif c0 == "W": d.line([sc(int(a[1])), sc(int(a[2])), sc(int(a[3])), sc(int(a[4]))], fill=rgb(a[5]) + (255,), width=max(1, sc(int(a[6]))))
        elif c0 == "P":
            x1,y1,x2,y2,x3,y3 = map(int,a[1:7])
            d.polygon([(sc(x1),sc(y1)),(sc(x2),sc(y2)),(sc(x3),sc(y3))], fill=rgb(a[7])+(255,))
        elif c0 == "E": x, y, w, h = map(int, a[1:5]); d.ellipse([sc(x), sc(y), sc(x + w), sc(y + h)], fill=rgb(a[5]) + (255,))
        elif c0 == "I":
            sid, x, y, w, h = map(int, a[1:6]); fp = os.path.join(src, "spr_%d.bin" % sid)
            if w > 0 and h > 0 and os.path.exists(fp):
                raw = open(fp, "rb").read(); sw, sh = int.from_bytes(raw[0:4], "little"), int.from_bytes(raw[4:8], "little")
                sp = Image.frombuffer("RGBA", (sw, sh), raw[8:], "raw", "BGRA", 0, 1)   # pré-multiplié : on dé-multiplie
                px = sp.load()
                for yy in range(sh):
                    for xx in range(sw):
                        b_, g_, r_, a_ = px[xx, yy]
                        if a_: px[xx, yy] = (min(255, b_ * 255 // a_), min(255, g_ * 255 // a_), min(255, r_ * 255 // a_), a_)
                sp = sp.resize((max(1, sc(w)), max(1, sc(h))), Image.LANCZOS)
                im.alpha_composite(sp, (sc(x), sc(y))) if sc(x) >= 0 and sc(y) >= 0 else None; d = ImageDraw.Draw(im)
        elif c0 == "D":
            x, y, w, h, al = map(int, a[1:6])
            ov = Image.new("RGBA", im.size, (0, 0, 0, 0)); ImageDraw.Draw(ov).rectangle([sc(x), sc(y), sc(x + w) - 1, sc(y + h) - 1], fill=(0, 0, 0, al))
            im = Image.alpha_composite(im, ov); d = ImageDraw.Draw(im)
    im = im.convert("RGB").resize((int(W * S), int(H * S)), Image.LANCZOS)
    im.save(os.path.join(out, fn[:-4] + ".png"))
