#!/usr/bin/env python3
# LibreSprite - generate the "Midnight" skin from the "default" skin.
# Copyright (C) 2026 LibreSprite contributors
# Licensed under GPL-2.0.
#
# Transforms the default skin into a deeper black variant:
#  * sheet.png / palette.png pixels are darkened with a factor that
#    preserves hue and alpha.
#  * skin.xml colors are darkened with the same factor.
#
# Usage: python3 scripts/make_midnight_skin.py

import os
import re
import shutil

from PIL import Image

SRC = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "data", "skins", "default")
DST = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "data", "skins", "midnight")

# Darkening factor applied to every RGB channel (alpha preserved).
FACTOR = 0.65


def darken_rgba(px):
    r, g, b, a = px
    return (int(r * FACTOR), int(g * FACTOR), int(b * FACTOR), a)


def darken_image(path):
    img = Image.open(path).convert("RGBA")
    img.putdata([darken_rgba(px) for px in img.getdata()])
    img.save(path)


def darken_xml(path):
    with open(path, encoding="utf-8") as f:
        xml = f.read()

    def repl(m):
        hexval = m.group(1)
        r = int(hexval[1:3], 16)
        g = int(hexval[3:5], 16)
        b = int(hexval[5:7], 16)
        return "#%02x%02x%02x" % (int(r * FACTOR), int(g * FACTOR), int(b * FACTOR))

    xml = re.sub(r"(#([0-9a-fA-F]{6}))", repl, xml)
    with open(path, "w", encoding="utf-8") as f:
        f.write(xml)


def main():
    if os.path.exists(DST):
        shutil.rmtree(DST)
    shutil.copytree(SRC, DST, ignore=shutil.ignore_patterns("README.md"))

    for name in ("sheet.png", "palette.png"):
        darken_image(os.path.join(DST, name))
        print("darkened", name)

    darken_xml(os.path.join(DST, "skin.xml"))
    print("darkened skin.xml")
    print("Midnight skin generated at", os.path.abspath(DST))


if __name__ == "__main__":
    main()
