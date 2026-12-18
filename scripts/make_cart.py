#!/usr/bin/env python3
"""Makes docs/cart.png, the game's picture in CHGame's visual menu (128 x 128):
a frame of play (scripts/host_test/shots/Game_2.ppm, made by run.sh) without
its HUD, with the title's lettering (from shots/Title.ppm) over its top.

    sh scripts/host_test/run.sh && python3 scripts/make_cart.py

The menu allows 11 colours besides its own four (#FFF4D6, #808080, #000000,
#D62020: the SDK's spec/card.md), so the game's black, white, dark grey and
red become those; if there are still more than 11, the least used become the
nearest of the rest. Run it again after changing the art, or paint
docs/cart.png by hand instead (and stop running this).
"""
from collections import Counter
from pathlib import Path

from PIL import Image

from make_art import PAL

ROOT = Path(__file__).resolve().parent.parent
SHOTS = ROOT / "scripts" / "host_test" / "shots"

TITLE_ROWS = (50, 78)       # the lettering and its underline on the title screen
TITLE_AT = 3                # .. put this far down the picture


def rgb444(c):
    """A palette colour as the screen shows it (RGB444, as the shots are)."""
    return tuple(round(v * 15 / 255) * 17 for v in c)


TO_MENU = {rgb444(PAL[0]): (0, 0, 0), rgb444(PAL[7]): (255, 244, 214), rgb444(PAL[5]): (128, 128, 128),
           rgb444(PAL[8]): (214, 32, 32)}
MENU = set(TO_MENU.values())


def nearest(p, colours):
    return min(colours, key=lambda c: sum((a - b) ** 2 for a, b in zip(p, c)))


def main():
    game = Image.open(SHOTS / "Game_2.ppm").convert("RGB")
    title = Image.open(SHOTS / "Title.ppm").convert("RGB")
    cart = game.copy()

    # No HUD: black above the playfield, the rock carried on below it.
    cart.paste((0, 0, 0), (0, 0, 128, 9))
    for y in range(120, 128):
        cart.paste(game.crop((0, 119, 128, 120)), (0, y))

    # The title's lettering over the top (its black left out, so the cave shows through).
    band = title.crop((0, TITLE_ROWS[0], 128, TITLE_ROWS[1]))
    for y in range(band.height):
        for x in range(128):
            p = band.getpixel((x, y))
            if p != (0, 0, 0):
                cart.putpixel((x, TITLE_AT + y), p)

    cart.putdata([TO_MENU.get(p, p) for p in cart.getdata()])

    # Too many colours: the least used become the nearest of the rest, until 11 are left.
    while True:
        counts = Counter(p for p in cart.getdata() if p not in MENU)
        if len(counts) <= 11:
            break
        rare = min(counts, key=counts.get)
        into = nearest(rare, [c for c in set(cart.getdata()) if c != rare])
        print(f"  merged {rare} ({counts[rare]} px) into {into}")
        cart.putdata([into if p == rare else p for p in cart.getdata()])

    (ROOT / "docs").mkdir(exist_ok=True)
    cart.save(ROOT / "docs" / "cart.png")
    print(f"docs/cart.png: {len(set(cart.getdata()) - MENU)} colours of its own")


if __name__ == "__main__":
    main()
