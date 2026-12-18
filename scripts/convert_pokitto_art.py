#!/usr/bin/env python3
"""Makes the first art/*.png from the Pokitto originals (original/images/).

    python3 scripts/convert_pokitto_art.py            (from the sketch folder)
    python3 scripts/convert_pokitto_art.py --force    (redo every PNG)
    python3 scripts/convert_pokitto_art.py Body Title (redo just these)

This is a one-off: it is the starting point for hand editing. A PNG already
in art/ is left alone unless it is named or --force is given, so edits are
never lost by running it again. scripts/make_art.py turns art/ into the
game's sprites.

The Pokitto drew on 220 x 176; CHGame has 128 x 128. The game keeps its
Pokitto coordinates and draws them through a scale (src/platform/Pokitto.h):
x * 4/7 and y * 5/7. Most art is scaled by the same amount here, each new
pixel taking the colour that covers most of it (or clear, if mostly clear).
The play pieces (tiles, gems, the player, the shadows, the arrow, the puff of
smoke) are not, nor are the end-of-level banner and the spider webs: the board is drawn at the Pokitto's size and the view scrolls
over it, so they are copied as they were. Seven-pixel-high lettering
does not survive that, so the labels and figures are set again in CHGame's
3 x 5 font, in their original colours, and so is the end-of-game story.

The PNGs are indexed in CHGame's palette (make_art.py's PAL), index 15 clear.
"""

import argparse
import re
import sys
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "original" / "images"
ART = ROOT / "art"

SX, SY = (4, 7), (5, 7)     # Pokitto pixels to CHGame pixels

# The Pokitto's palettePico. Its 14 is the clear colour; CHGame's is 15, so
# the two change places on the way out (and 15, the Pokitto's peach, is 14).
POKITTO_CLEAR = 14
PICO = [(0, 0, 0), (29, 43, 83), (126, 37, 83), (0, 135, 81), (171, 82, 54), (95, 87, 79), (194, 195, 199),
        (255, 241, 232), (255, 0, 77), (255, 163, 0), (255, 236, 39), (0, 228, 54), (41, 173, 255),
        (131, 118, 156), (255, 119, 168), (255, 204, 170)]


def to_ch(c):
    return 15 if c == 14 else (14 if c == 15 else c)


CH_PAL = [PICO[to_ch(i)] for i in range(16)]
CH_PAL[15] = (255, 0, 255)  # clear: shown as magenta, and marked transparent in the PNG


# --- the Pokitto images ------------------------------------------------------

def load_all():
    """name -> rows of Pokitto colour indices, from every header in original/images."""
    images = {}
    for f in sorted(SRC.rglob("*.h")):
        m = re.search(r"uint8_t\s+(\w+)\[\]\s*=\s*\{(.*?)\}", f.read_text(errors="ignore"), re.S)
        if not m:
            continue
        n = [int(x, 0) for x in re.findall(r"0x[0-9a-fA-F]+|\d+", m.group(2))]
        w, h, d = n[0], n[1], n[2:]
        bpr = (w + 1) // 2
        if len(d) != bpr * h:
            continue
        images[m.group(1)] = [[(d[y * bpr + x // 2] >> 4) if x % 2 == 0 else (d[y * bpr + x // 2] & 15)
                               for x in range(w)] for y in range(h)]
    return images


# --- scaling -------------------------------------------------------------------

def scale(px, tw=None, th=None):
    """Each new pixel takes the colour covering most of its area (clear if half or more is clear)."""
    h, w = len(px), len(px[0])
    tw = tw or max(1, round(w * SX[0] / SX[1]))
    th = th or max(1, round(h * SY[0] / SY[1]))
    out = []
    for ty in range(th):
        y0, y1 = ty * h / th, (ty + 1) * h / th
        row = []
        for tx in range(tw):
            x0, x1 = tx * w / tw, (tx + 1) * w / tw
            weight = {}
            for sy in range(int(y0), min(h, int(y1 + 0.9999))):
                oy = min(y1, sy + 1) - max(y0, sy)
                if oy <= 0:
                    continue
                for sx in range(int(x0), min(w, int(x1 + 0.9999))):
                    ox = min(x1, sx + 1) - max(x0, sx)
                    if ox > 0:
                        weight[px[sy][sx]] = weight.get(px[sy][sx], 0) + ox * oy
            total = sum(weight.values())
            if weight.get(POKITTO_CLEAR, 0) >= total / 2:
                row.append(POKITTO_CLEAR)
            else:
                weight.pop(POKITTO_CLEAR, None)
                row.append(max(weight, key=weight.get))
        out.append(row)
    return out


# --- lettering in CHGame's 3 x 5 font (the library's FONT35, '!' to 'z') -------

FONT35 = [
    (0x00, 0x17, 0x00), (0x03, 0x00, 0x03), (0x1F, 0x0A, 0x1F), (0x12, 0x1F, 0x09), (0x19, 0x04, 0x13), (0x0A, 0x15, 0x1A), (0x00, 0x03, 0x00), (0x00, 0x0E, 0x11),
    (0x11, 0x0E, 0x00), (0x0A, 0x04, 0x0A), (0x04, 0x0E, 0x04), (0x20, 0x10, 0x00), (0x04, 0x04, 0x04), (0x00, 0x10, 0x00), (0x18, 0x06, 0x01), (0x1F, 0x11, 0x1F),
    (0x12, 0x1F, 0x10), (0x1D, 0x15, 0x17), (0x11, 0x15, 0x1F), (0x07, 0x04, 0x1F), (0x17, 0x15, 0x1D), (0x1F, 0x15, 0x1D), (0x01, 0x01, 0x1F), (0x1F, 0x15, 0x1F),
    (0x17, 0x15, 0x1F), (0x0A, 0x00, 0x00), (0x20, 0x1A, 0x00), (0x04, 0x0A, 0x11), (0x0A, 0x0A, 0x0A), (0x11, 0x0A, 0x04), (0x02, 0x29, 0x06), (0x00, 0x00, 0x00),
    (0x1F, 0x05, 0x1F), (0x1F, 0x15, 0x1B), (0x1F, 0x11, 0x11), (0x1F, 0x11, 0x0E), (0x1F, 0x15, 0x11), (0x1F, 0x05, 0x01), (0x1F, 0x11, 0x1D), (0x1F, 0x04, 0x1F),
    (0x00, 0x1F, 0x00), (0x10, 0x10, 0x1F), (0x1F, 0x04, 0x1B), (0x1F, 0x10, 0x10), (0x1F, 0x06, 0x1F), (0x1F, 0x01, 0x1F), (0x1F, 0x11, 0x1F), (0x1F, 0x05, 0x07),
    (0x1F, 0x31, 0x1F), (0x1F, 0x05, 0x1B), (0x17, 0x15, 0x1D), (0x01, 0x1F, 0x01), (0x1F, 0x10, 0x1F), (0x0F, 0x10, 0x0F), (0x1F, 0x0C, 0x1F), (0x1B, 0x04, 0x1B),
    (0x07, 0x1C, 0x07), (0x19, 0x15, 0x13), (0x00, 0x00, 0x00), (0x00, 0x00, 0x00), (0x00, 0x00, 0x00), (0x00, 0x00, 0x00), (0x10, 0x10, 0x10), (0x00, 0x00, 0x00),
    (0x0C, 0x12, 0x1E), (0x1F, 0x12, 0x0C), (0x1E, 0x12, 0x12), (0x0C, 0x12, 0x1F), (0x0C, 0x1A, 0x14), (0x04, 0x1F, 0x05), (0x2E, 0x2A, 0x1E), (0x1F, 0x02, 0x1C),
    (0x00, 0x1D, 0x00), (0x20, 0x1D, 0x00), (0x1F, 0x04, 0x1A), (0x01, 0x1F, 0x00), (0x1E, 0x04, 0x1E), (0x1E, 0x02, 0x1E), (0x1E, 0x12, 0x1E), (0x3E, 0x12, 0x0C),
    (0x0C, 0x12, 0x3E), (0x1E, 0x02, 0x06), (0x14, 0x12, 0x0A), (0x02, 0x0F, 0x12), (0x1E, 0x10, 0x1E), (0x0E, 0x10, 0x0E), (0x1E, 0x08, 0x1E), (0x1A, 0x04, 0x1A),
    (0x2E, 0x28, 0x1E), (0x1A, 0x12, 0x16),
]


def text_width(s):
    return max(0, 4 * len(s) - 1)


def lettering(lines, fg, bg=POKITTO_CLEAR, pad=0, line_h=7, centre=False):
    """Text in the 3 x 5 font (7 rows a line, with descenders), on bg with pad pixels around."""
    if isinstance(lines, str):
        lines = [lines]
    descends = any(ch in "gjpqy,;" for ch in lines[-1])
    w = max(text_width(s) for s in lines) + 2 * pad
    h = (len(lines) - 1) * line_h + (7 if descends else 5) + 2 * pad
    px = [[bg] * w for _ in range(h)]
    for i, s in enumerate(lines):
        x = pad + ((w - 2 * pad - text_width(s)) // 2 if centre else 0)
        y = pad + i * line_h
        for ch in s:
            if "!" <= ch <= "z":
                for col, bits in enumerate(FONT35[ord(ch) - ord("!")]):
                    for r in range(7):
                        if bits >> r & 1 and 0 <= y + r < h:
                            px[y + r][x + col] = fg
            x += 4
    return px


# --- what each picture is ------------------------------------------------------

STORY = [
    "Finally reaching the last",
    "part of the Dark Trails,",
    "Zakarel is able to escape",
    "and reach the surface by",
    "casting his escape spell",
    "using all the sacred gems.",
]


def recipes():
    """name -> a function of the Pokitto images giving the new pixels."""
    r = {}

    def scaled(src=None, tw=None, th=None):
        return lambda im, n: scale(im[src or n], tw, th)

    for n in ["Background_Top", "Background_Bottom", "Body", "Arm_Left", "Arm_Right", "Divider",
              "EyesClosed", "Eyes", "LevelSelect", "Pointer", "Instructions", "Title",
              "Star_Filled", "Star_Hollow", "Star_Filled_Disabled", "Star_Hollow_Disabled"]:
        r[n] = scaled()
    r["GameOverText_Mask"] = scaled(tw=12)          # drawn every 20 Pokitto px (11.4): 12 wide leaves no gaps
    for prefix, count in (("Fire_", 12),):
        first = 1 if prefix == "Fire_" else 0
        for i in range(first, first + count):
            r[f"{prefix}{i:02}"] = scaled()

    def native():
        return lambda im, n: [list(row) for row in im[n]]

    # The play pieces keep their Pokitto size: the board is drawn 1:1 and the
    # view scrolls over it (Game::updateCamera). So do the small arrows, which
    # at 4/7 would be a pixel or two.
    for prefix, count in (("Explosion_", 7), ("Player_", 4), ("Player_Falling_", 2), ("Other_", 8),
                          ("Gem_", 4), ("Tile_Falling_", 6)):
        for i in range(count):
            r[f"{prefix}{i:02}"] = native()
    for n in ("00", "01", "02", "03", "04", "05", "06_00", "06_01", "06_02", "10"):
        r[f"Tile_{n}"] = native()
    for n in ("Arrow", "Arrow_Left", "Arrow_Right"):
        r[n] = native()

    # Also as drawn: the end-of-level banner and the HUD's spider webs.
    for n in ("Congratulations", "Web_00", "Web_01", "Web_02", "Web_03"):
        r[n] = native()
    # The end-of-level stars (the Level Select keeps the small ones).
    r["Star_Result_Filled"] = lambda im, n: [list(row) for row in im["Star_Filled"]]
    r["Star_Result_Hollow"] = lambda im, n: [list(row) for row in im["Star_Hollow_Disabled"]]
    for i in range(5):                              # the title menu's selector
        r[f"Skull_Title_{i:02}"] = native()
    for n in ("Both", "Music", "None", "SFX"):       # the title's sound setting
        for c in ("Grey", "White"):
            r[f"Sound_{n}_{c}"] = native()

    # Lettering, in the original colours.
    def text(s, fg, bg=POKITTO_CLEAR, pad=0):
        return lambda im, n: lettering(s, fg, bg, pad)

    r["Level"] = text("Level", 6, 0, 1)
    r["Level_Disabled"] = text("Level", 5, 0, 1)
    r["HUD_Level"] = text("Level", 4)
    r["HUD_Moves"] = text("Moves", 4)
    r["Title_New"] = text("New Game", 8, 0, 1)
    r["Title_Continue"] = text("Continue", 8, 0, 1)
    for i in range(10):
        r[f"Number_{i:02}"] = text(str(i), 6)
        r[f"Number_HUD_{i:02}"] = text(str(i), 4)
        r[f"Number_Disabled_{i:02}"] = text(str(i), 5)
    r["GameOverText"] = lambda im, n: lettering(STORY, 7, 0, 2, 8, centre=True)
    return r


def save_png(px, path):
    im = Image.new("P", (len(px[0]), len(px)))
    flat = []
    for c in CH_PAL:
        flat += c
    im.putpalette(flat)
    im.putdata([to_ch(c) for row in px for c in row])
    im.info["transparency"] = 15
    im.save(path, transparency=15)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", nargs="*", help="only these (they are redone even if they exist)")
    ap.add_argument("--force", action="store_true", help="redo every PNG, even edited ones")
    a = ap.parse_args()

    images = load_all()
    todo = recipes()
    unknown = [n for n in a.names if n not in todo]
    if unknown:
        sys.exit("no recipe for: " + ", ".join(unknown))

    ART.mkdir(exist_ok=True)
    made = kept = 0
    for name, make in todo.items():
        out = ART / f"{name}.png"
        if a.names and name not in a.names:
            continue
        if out.exists() and not a.force and not a.names:
            kept += 1
            continue
        save_png(make(images, name), out)
        made += 1
    print(f"{made} made, {kept} left as they were (art/)")


if __name__ == "__main__":
    main()
