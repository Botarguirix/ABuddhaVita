"""Letra propia del port (VT323, licencia OFL) para la carga y los errores, cuando aun no hay datos del juego.
Uso: python tools/make_letra.py <VT323.ttf>  -> runner/letra_fija.h"""
import sys
from PIL import Image, ImageDraw, ImageFont
f = ImageFont.truetype(sys.argv[1], 32); C = [chr(c) for c in list(range(32, 127)) + list(range(161, 256))]
an = max(int(f.getlength(c) + .5) for c in C) + 1; al = sum(f.getmetrics()); W = 512; n = W // an; H = -(-len(C) // n) * al
im = Image.new('L', (W, H)); d = ImageDraw.Draw(im)
for i, c in enumerate(C): d.text((i % n * an, i // n * al), c, 255, font=f)
b = im.point(lambda v: 255 if v > 110 else 0).tobytes(); bits = bytearray((len(b) + 7) // 8)
for i, v in enumerate(b):
    if v: bits[i >> 3] |= 1 << (i & 7)
with open('runner/letra_fija.h', 'w', newline='\n') as o:
    o.write('// Hecho con tools/make_letra.py a partir de VT323 (Peter Hull, licencia OFL 1.1). 1 bit por punto.\n#pragma once\n#include <cstdint>\n')
    o.write(f'static const int LF_W={W},LF_H={H},LF_AN={an},LF_AL={al},LF_N={n};\nstatic const uint8_t LF[]={{' + ','.join(map(str, bits)) + '};\n')
print(W, H, an, al, len(bits))
