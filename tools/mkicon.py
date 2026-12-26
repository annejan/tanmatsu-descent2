#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
# SPDX-License-Identifier: CC0-1.0
"""Draws the app's icons: a mine tunnel seen from inside, as wire rings, with
the numeral II. Drawn from nothing: no game artwork.

    tools/mkicon.py            # writes metadata/icon16.png, icon32.png, icon64.png
"""
import math
import os

from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "metadata")
BIG = 512  # drawn large, then scaled down
BACK = (10, 12, 28)
WIRE = (60, 190, 255)
GLOW = (255, 120, 30)
SIDES = 8


def ring(cx, cy, r, turn):
    return [
        (cx + r * math.cos(turn + 2 * math.pi * i / SIDES), cy + r * math.sin(turn + 2 * math.pi * i / SIDES))
        for i in range(SIDES)
    ]


def draw(size):
    im = Image.new("RGB", (BIG, BIG), BACK)
    d = ImageDraw.Draw(im)
    cx, cy = BIG * 0.5, BIG * 0.5
    turn = math.pi / SIDES
    # Fewer rings in the small icons, so that the lines stay apart.
    radii = {16: [236, 120], 32: [240, 150, 80], 64: [244, 176, 120, 76, 44]}[size]
    width = {16: 40, 32: 22, 64: 12}[size]
    rings = [ring(cx, cy, r, turn) for r in radii]
    for a, b in zip(rings, rings[1:]):
        for p, q in zip(a, b):
            d.line([p, q], fill=WIRE, width=width)
    for points in rings:
        d.line(points + [points[0]], fill=WIRE, width=width, joint="curve")
    # The numeral, in the tunnel's far end.
    h = {16: 250, 32: 210, 64: 170}[size]
    w = {16: 60, 32: 46, 64: 34}[size]
    gap = {16: 44, 32: 34, 64: 26}[size]
    bar = {16: 0, 32: 26, 64: 20}[size]
    for x in (cx - gap - w, cx + gap):
        d.rectangle([x, cy - h / 2, x + w, cy + h / 2], fill=GLOW, outline=BACK, width=6)
    if bar:
        for y in (cy - h / 2, cy + h / 2 - bar):
            d.rectangle([cx - gap - w - 20, y, cx + gap + w + 20, y + bar], fill=GLOW)
    return im.resize((size, size), Image.LANCZOS)


for size in (16, 32, 64):
    draw(size).save(os.path.join(OUT, "icon%d.png" % size), optimize=True)
