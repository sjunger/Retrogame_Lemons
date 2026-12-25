#!/usr/bin/env python3
"""Schreibt eine 720-KB-Diskette (FAT12, 2 Seiten, 80 Spuren, 9 Sektoren).
mkst.py ZIEL.st PFAD/IM/IMAGE=DATEI ..."""
import sys, struct
SEC, SPC, RES, NF, ROOT, TOT, SPF = 512, 2, 1, 2, 112, 1440, 5
fat = [0xFF9, 0xFFF]; data = bytearray()
def store(b):
    n = max(1, -(-len(b) // (SEC*SPC))); first = len(fat)
    for i in range(n): fat.append(first+i+1 if i < n-1 else 0xFFF)
    data.extend(b.ljust(n*SEC*SPC, b'\0')); return first
def entry(name, attr, cl, size):
    b, _, e = name.upper().partition('.')
    if name == '.': b, e = '.', ''
    if name == '..': b, e = '..', ''
    assert len(b) <= 8 and len(e) <= 3
    return b.ljust(8).encode() + e.ljust(3).encode() + bytes([attr]) + bytes(10) + struct.pack('<HHHI', 0, (2026-1980) << 9 | 12 << 5 | 25, cl, size)
dirs = {'': []}
for a in sys.argv[2:]:
    path, src = a.split('=', 1); d, _, n = path.rpartition('/')
    b = open(src, 'rb').read(); dirs.setdefault(d, []).append(entry(n, 0, store(b), len(b)))
root = []
for d, es in dirs.items():
    if not d: continue
    cl = len(fat); store((entry('.', 16, cl, 0) + entry('..', 16, 0, 0) + b''.join(es)))
    root.append(entry(d, 16, cl, 0))
root += dirs['']
boot = bytearray(SEC)
boot[0:3] = b'\xeb\x3c\x90'; boot[3:8] = b'LEMON'; boot[8:11] = b'\x25\x12\x26'
struct.pack_into('<HBHBHHBHHHH', boot, 11, SEC, SPC, RES, NF, ROOT, TOT, 0xF9, SPF, 9, 2, 0)
if sum(struct.unpack('>256H', boot)) & 0xffff == 0x1234: boot[510] ^= 1     # nicht als startbar markieren
f = bytearray(SPF*SEC)
for i, v in enumerate(fat):
    o = i*3//2
    if i & 1: f[o] |= (v & 15) << 4; f[o+1] = v >> 4
    else: f[o] = v & 255; f[o+1] |= v >> 8
img = bytes(boot) + bytes(f)*NF + b''.join(root).ljust(ROOT*32, b'\0') + bytes(data)
assert len(img) <= TOT*SEC, 'Diskette voll'
open(sys.argv[1], 'wb').write(img.ljust(TOT*SEC, b'\0'))
