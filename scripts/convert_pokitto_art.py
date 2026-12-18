#!/usr/bin/env python3
"""Makes the first art/*.png from the Pokitto originals (original/src/images/).

    python3 scripts/convert_pokitto_art.py            (from anywhere)
    python3 scripts/convert_pokitto_art.py --force    (redo every PNG)
    python3 scripts/convert_pokitto_art.py Rocket Mine (redo just these)

This is a one-off: it is the starting point for hand editing. A PNG already
in art/ is left alone unless it is named or --force is given, so edits are
never lost by running it again. scripts/make_art.py turns art/ into the
game's sprites.

The Pokitto drew on 220 x 176; CHGame has 128 x 128. The game keeps its
Pokitto coordinates and draws them through one scale, 149/256 (about 0.58,
so the Pokitto's 220 columns fill the 128), the same across and down, so
nothing is squashed (src/platform/CHGamePlatform.h). The play pieces, the
title lettering and the lives are scaled by that here: each new pixel takes
the colour that covers most of it, the black outline counting for less so a
small sprite keeps its colours, and clear if half or more of it is clear.

The high score lettering (Char_*) and the sound icons are copied at their own
size: they are drawn on the screen's pixels, and would not survive the scale.
The two HUD bars are drawn afresh in the original's style (end stripes,
bevelled black boxes, labels in the same 3 x 5 lettering) to fit 128 across.

The PNGs are indexed in CHGame's palette (make_art.py's PAL), index 15 clear.
"""

import argparse
import re
import sys
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "original" / "src" / "images"
ART = ROOT / "art"

SCALE = 149 / 256           # Pokitto pixels to CHGame pixels (Display::S in the game)

# The Pokitto's palettePicoExt. Its 14 is the clear colour; CHGame's is 15, so
# the two change places on the way out (and 15, the Pokitto's dark brown, is 14).
POKITTO_CLEAR = 14
PICO = [(0, 0, 0), (29, 43, 83), (126, 37, 83), (0, 135, 81), (171, 82, 54), (95, 87, 79), (194, 195, 199),
        (255, 241, 232), (255, 0, 77), (255, 163, 0), (255, 236, 39), (0, 228, 54), (41, 173, 255),
        (131, 118, 156), (255, 119, 168), (64, 31, 19)]
CLEAR = 15


def to_ch(c):
    return 15 if c == 14 else (14 if c == 15 else c)


CH_PAL = [PICO[to_ch(i)] for i in range(16)]
CH_PAL[CLEAR] = (255, 0, 255)  # clear: shown as magenta, and marked transparent in the PNG

# Scaled by SCALE (the play pieces and the lettering drawn at Pokitto places).
SCALED = [
    "PlayerShip", "PlayerFlame_00", "PlayerFlame_01", "PlayerFlame_02", "PlayerFlame_03",
    "Bullet", "Bomb", "Muzzle_00", "Muzzle_01", "Muzzle_02",
    "EnemyBullet", "Rocket", "Flame_00", "Flame_01", "Flame_02", "Flame_03",
    "FuelDepot", "FuelDepot_Sml", "GroundPod", "Mine", "FuelCan",
    "SurfaceToAir_00", "SurfaceToAir_01", "SurfaceToAir_02",
    "City_00", "City_01", "City_02",
    "Eighter_00", "Eighter_01", "Eighter_02", "Eighter_03",
    "Title_A", "Title_B", "Title_C", "Title_E", "Title_G", "Title_H", "Title_I", "Title_L",
    "Title_M", "Title_N", "Title_O", "Title_P", "Title_R", "Title_S", "Title_T", "Title_V",
    "Title_Left", "Title_Mid", "Title_Right",
    "Live", "Live_Grey",
]

# Copied at their own size (drawn on the screen's pixels).
NATIVE = ["Char_" + c for c in "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"] + \
         ["Char_Underscore", "Char_Dot", "Char_Space", "HS_Highlight",
          "Sound_Both", "Sound_Music", "Sound_SFX", "Sound_None"]

MADE = ["HUD_Top", "HUD_Bottom"]

# Small pieces whose outline would swallow them at this scale: there the
# outline counts for nothing at all.
NO_OUTLINE = {"Bullet", "EnemyBullet", "Flame_00", "Flame_01", "Flame_02", "Flame_03",
              "PlayerFlame_00", "PlayerFlame_01", "PlayerFlame_02", "PlayerFlame_03",
              "Muzzle_00", "Muzzle_01", "Muzzle_02", "Bomb"}


# --- the Pokitto images ------------------------------------------------------

def load_all():
    """name -> rows of CHGame colour indices, from every header in original/src/images."""
    images = {}
    for f in sorted(SRC.rglob("*.h")):
        if f.parent.name == "scenery":      # unused drafts (one is a second, smaller PlayerShip)
            continue
        m = re.search(r"uint8_t\s+(\w+)\[\]\s*=\s*\{(.*?)\}", f.read_text(errors="ignore"), re.S)
        if not m:
            continue
        n = [int(x, 0) for x in re.findall(r"0x[0-9a-fA-F]+|\d+", m.group(2))]
        w, h, d = n[0], n[1], n[2:]
        bpr = (w + 1) // 2
        if len(d) != bpr * h:
            continue
        images[m.group(1)] = [[to_ch((d[y * bpr + x // 2] >> 4) if x % 2 == 0 else (d[y * bpr + x // 2] & 15))
                               for x in range(w)] for y in range(h)]
    return images


# --- scaling -------------------------------------------------------------------

def scale(px, outline_weight=0.55):
    """Each new pixel takes the colour covering most of its area (clear if half or more is clear);
    black (the outline) counts for outline_weight of its area against the colours."""
    h, w = len(px), len(px[0])
    tw, th = max(1, round(w * SCALE)), max(1, round(h * SCALE))
    out = []
    for ty in range(th):
        y0, y1 = ty * h / th, (ty + 1) * h / th
        row = []
        for tx in range(tw):
            x0, x1 = tx * w / tw, (tx + 1) * w / tw
            area = {}
            for sy in range(int(y0), min(h, int(y1 + 0.999))):
                oy = min(y1, sy + 1) - max(y0, sy)
                if oy <= 0:
                    continue
                for sx in range(int(x0), min(w, int(x1 + 0.999))):
                    ox = min(x1, sx + 1) - max(x0, sx)
                    if ox > 0:
                        c = px[sy][sx]
                        area[c] = area.get(c, 0) + ox * oy
            total = sum(area.values())
            if area.get(CLEAR, 0) >= total / 2:
                row.append(CLEAR)
                continue
            area.pop(CLEAR, None)
            row.append(max(area, key=lambda c: area[c] * (outline_weight if c == 0 else 1)))
        out.append(row)
    return out


# --- the HUD bars, drawn afresh ----------------------------------------------------

# The 3 x 5 lettering (CHGame's text35, which the Pokitto HUD's labels match):
# column-major, bit 0 the top row.
FONT = {"F": (0x1F, 0x05, 0x01), "U": (0x1F, 0x10, 0x1F), "E": (0x1F, 0x15, 0x11), "L": (0x1F, 0x10, 0x10),
        "S": (0x17, 0x15, 0x1D), "T": (0x01, 0x1F, 0x01), "A": (0x1F, 0x05, 0x1F), "G": (0x1F, 0x11, 0x1D)}


def text(px, x, y, s, c):
    for ch in s:
        for i, bits in enumerate(FONT[ch]):
            for r in range(5):
                if bits >> r & 1:
                    px[y + r][x + i] = c
        x += 4


def stripes(px, x0, x1, y0, y1):
    """The ends of the bars: light lines, two of every three rows (the original's 6, 7, 5)."""
    for y in range(y0, y1):
        for x in range(x0, x1):
            px[y][x] = (6, 7, 5)[(y - y0) % 3]


def box(px, x, y, w, h):
    """A black box, lit along the top and left (6), its bottom and right edges white (7)."""
    for yy in range(y, y + h):
        for xx in range(x, x + w):
            px[yy][xx] = 0
    for xx in range(x + 1, x + w - 1):
        px[y][xx] = 6
        px[y + h - 1][xx] = 7
    for yy in range(y + 1, y + h - 1):
        px[yy][x] = 6
        px[yy][x + w - 1] = 7


def hud_top():
    """128 x 10: FUEL [fuel bar] [lives] [score], a black line under it. Where the game draws
    into these boxes is Layout:: in src/utils/Enums.h."""
    px = [[5] * 128 for _ in range(10)]
    stripes(px, 0, 4, 0, 9)
    stripes(px, 124, 128, 0, 9)
    text(px, 5, 2, "FUEL", 7)
    box(px, 21, 0, 48, 9)       # fuel: 15 bars of 2, 3 apart, from x 23
    box(px, 70, 0, 23, 9)       # lives: three ships from x 72, 7 apart
    box(px, 94, 0, 30, 9)       # score: six digits from x 97
    px[9] = [0] * 128
    return px


def hud_bottom():
    """128 x 10: a black line, then STAGE [stage] [progress bar]."""
    px = [[5] * 128 for _ in range(10)]
    px[0] = [0] * 128
    stripes(px, 0, 4, 1, 10)
    stripes(px, 124, 128, 1, 10)
    text(px, 5, 3, "STAGE", 7)
    box(px, 25, 1, 17, 9)       # stage: three digits from x 28
    box(px, 43, 1, 81, 9)       # progress: 31 bars of 2, from x 45
    return px


# --- out -----------------------------------------------------------------------

def save(name, px):
    im = Image.new("P", (len(px[0]), len(px)))
    flat = []
    for c in CH_PAL:
        flat += c
    im.putpalette(flat + [0] * (768 - len(flat)))
    im.putdata([c for row in px for c in row])
    im.info["transparency"] = CLEAR
    im.save(ART / f"{name}.png", transparency=CLEAR)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", nargs="*", help="only these (default: those not yet in art/)")
    ap.add_argument("--force", action="store_true", help="redo every PNG, even ones already in art/")
    a = ap.parse_args()

    images = load_all()
    ART.mkdir(exist_ok=True)
    wanted = set(a.names)
    made = 0
    for name in SCALED + NATIVE + MADE:
        if wanted and name not in wanted:
            continue
        if not wanted and not a.force and (ART / f"{name}.png").exists():
            continue
        if name == "HUD_Top":
            px = hud_top()
        elif name == "HUD_Bottom":
            px = hud_bottom()
        elif name not in images:
            sys.exit(f"{name} is not in {SRC.relative_to(ROOT)}")
        elif name in SCALED:
            px = scale(images[name], 0 if name in NO_OUTLINE else 0.55)
        else:
            px = images[name]
        save(name, px)
        made += 1
    print(f"{made} PNGs written to {ART.relative_to(ROOT)}/")


if __name__ == "__main__":
    main()
