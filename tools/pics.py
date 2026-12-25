"""Bilder für die Anleitung: Symbole aus gen.py, Bildschirme aus dem Mac-Testprogramm"""
import os, subprocess, sys, runpy
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); sys.path.insert(0, 'tools')
os.makedirs('build/pics', exist_ok=True)
import zlib, struct
def png(path, w, h, rgba):
    raw = b''.join(b'\0' + rgba[y*w*4:(y+1)*w*4] for y in range(h))
    ch = lambda t, d: struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t+d))
    open(path, 'wb').write(b'\x89PNG\r\n\x1a\n' + ch(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0)) + ch(b'IDAT', zlib.compress(raw)) + ch(b'IEND', b''))
g = runpy.run_path('tools/gen.py')
pal = [0x013,0x135,0x421,0x853,0xb75,0x283,0x6c3,0x556,0x99b,0xfe2,0xda0,0xfff,0x112,0xe43,0x26c,0x59f]
def art(name, rows, s=12):
    o = bytearray()
    for r in rows:
        line = b''
        for ch in (r + '.'*16)[:16]:
            c = pal[int(ch, 16)] if ch != '.' else 0
            line += bytes([(c >> 8)*17, (c >> 4 & 15)*17, (c & 15)*17, 0 if ch == '.' else 255])*s
        o += line*s
    png('build/pics/%s.png' % name, 16*s, len(rows)*s, bytes(o))
for i, t in enumerate(g['icons']): art('icon%d' % i, t.split())
art('lemon', g['S']['walk0']); art('wave', g['S']['fall0'])
jobs = []
for l in ('de', 'en'):
    env = dict(os.environ); env.pop('EN', None)
    if l == 'en': env['EN'] = '1'
    for n, a in (('title', ['titel']), ('play', ['bild', '7', '420']), ('brief', ['bild', '3', '-20'])):
        jobs.append((l+n, subprocess.Popen(['build/host'] + a + ['build/%s%s.ppm' % (l, n)], env=env)))
for n, p in jobs:
    p.wait(); subprocess.check_call([sys.executable, 'tools/ppm2png.py', 'build/pics/%s.png' % n, 'build/%s.ppm' % n])
