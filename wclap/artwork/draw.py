# /// script
# dependencies = ["pillow"]
# ///
"""Draws a record player and a cassette into the backgrounds of ZamPhono and ZamAutoSat, in the place of two pictures of
unknown origin. Run once from the repository's folder: uv run wclap/artwork/draw.py"""
import math
import re

from PIL import Image, ImageDraw

BIG = 8  # drawn this much larger, then made smaller
PHONO = (6, 9, 217, 153)  # left, top, width, height
TAPE = (4, 6, 52, 82)


def record_player(width, height):
    image = Image.new("RGB", (width * BIG, height * BIG), (92, 96, 104))
    draw = ImageDraw.Draw(image)

    def disc(x, y, radius, colour, line=None, thickness=1):
        box = [(x - radius) * BIG, (y - radius) * BIG, (x + radius) * BIG, (y + radius) * BIG]
        draw.ellipse(box, fill=colour, outline=line, width=int(thickness * BIG))

    x, y = height * 0.5 + 4, height * 0.5
    disc(x, y, 70, (150, 154, 160))
    disc(x, y, 66, (22, 22, 24))
    for radius in range(26, 64, 3):
        disc(x, y, radius, None, (44, 44, 48), 0.5)
    disc(x, y, 22, (178, 44, 38))
    disc(x, y, 14, None, (220, 120, 100), 0.7)
    disc(x, y, 2, (220, 220, 220))
    arm = [(184, 30), (184, 84), (166, 108), (128, 112)]
    draw.line([(a * BIG, b * BIG) for a, b in arm], fill=(226, 228, 232), width=4 * BIG, joint="curve")
    draw.line([(135 * BIG, 111.4 * BIG), (121 * BIG, 113 * BIG)], fill=(240, 240, 240), width=8 * BIG)
    disc(184, 30, 14, (60, 62, 68), (130, 134, 140), 1.5)
    disc(184, 30, 6, (200, 202, 206))
    draw.rounded_rectangle([199 * BIG, 88 * BIG, 205 * BIG, 138 * BIG], radius=3 * BIG, fill=(40, 42, 46))
    draw.rounded_rectangle([195 * BIG, 106 * BIG, 209 * BIG, 114 * BIG], radius=2 * BIG, fill=(214, 216, 220))
    return image.resize((width, height), Image.LANCZOS)


def cassette(width, height):  # lying, then turned
    image = Image.new("RGB", (height * BIG, width * BIG), (24, 24, 26))
    draw = ImageDraw.Draw(image)
    w, h = height, width
    draw.rounded_rectangle([5 * BIG, 5 * BIG, (w - 5) * BIG, 38 * BIG], radius=3 * BIG, fill=(236, 234, 226))
    draw.rectangle([5 * BIG, 10 * BIG, (w - 5) * BIG, 12 * BIG], fill=(190, 60, 50))
    draw.rounded_rectangle([18 * BIG, 17 * BIG, (w - 18) * BIG, 33 * BIG], radius=8 * BIG, fill=(40, 40, 44))
    for x in (27, w - 27):
        draw.ellipse([(x - 6) * BIG, 19 * BIG, (x + 6) * BIG, 31 * BIG], fill=(236, 234, 226))
        for k in range(3):
            a = k * math.pi / 3
            p, q = 6 * math.cos(a), 6 * math.sin(a)
            draw.line([(x - p) * BIG, (25 - q) * BIG, (x + p) * BIG, (25 + q) * BIG], fill=(40, 40, 44), width=int(1.2 * BIG))
        draw.ellipse([(x - 3) * BIG, 22 * BIG, (x + 3) * BIG, 28 * BIG], fill=(236, 234, 226))
    draw.polygon([(20 * BIG, (h - 1) * BIG), (23 * BIG, 43 * BIG), ((w - 23) * BIG, 43 * BIG), ((w - 20) * BIG, (h - 1) * BIG)], fill=(120, 120, 124))
    return image.resize((w, h), Image.LANCZOS).rotate(90, expand=True)


def replace(path, array, width, picture, left, top):
    """The arrays hold rows of blue, green and red."""
    text = open(path).read()
    start = text.index("{", text.index(array + "[]")) + 1
    end = text.index("}", start)
    numbers = list(re.finditer(r"\d+", text[start:end]))
    values = [m.group() for m in numbers]
    for y in range(picture.height):
        for x in range(picture.width):
            at = 3 * ((top + y) * width + left + x)
            values[at:at + 3] = [str(c) for c in reversed(picture.getpixel((x, y)))]
    changed = iter(values)
    text = text[:start] + re.sub(r"\d+", lambda _: next(changed), text[start:end]) + text[end:]
    open(path, "w").write(text)


replace("plugins/ZamPhono/ZamPhonoArtwork.cpp", "temp_zamphono_4", 393, record_player(*PHONO[2:]), *PHONO[:2])
replace("plugins/ZamAutoSat/ZamAutoSatArtwork.cpp", "temp1", 212, cassette(*TAPE[2:]), *TAPE[:2])
