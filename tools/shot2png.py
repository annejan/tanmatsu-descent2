#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
# SPDX-License-Identifier: GPL-3.0-or-later
"""shot2png.py <shot.raw> <out.png> [swap]: a picture saved by an unattended
run (components/dxx/port/autorun.h, "shot") as a PNG. "swap" for RGB565
with its bytes the other way round. Needs Pillow."""
import sys
from PIL import Image

data = open(sys.argv[1], "rb").read()
head, pixels = data.split(b"\n", 1)
w, h = map(int, head.split())
swap = len(sys.argv) > 3
out = bytearray()
for i in range(0, w * h * 2, 2):
    v = pixels[i] << 8 | pixels[i + 1] if swap else pixels[i + 1] << 8 | pixels[i]
    out += bytes(((v >> 11) * 255 // 31, (v >> 5 & 63) * 255 // 63, (v & 31) * 255 // 31))
Image.frombytes("RGB", (w, h), bytes(out)).save(sys.argv[2])
