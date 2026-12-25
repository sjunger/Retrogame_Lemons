"""Erzeugt die Workbench-Icons: icon.py DISK.info PROGRAMM.info [vorschau.ppm]
Jedes Icon enthält zwei Fassungen: das klassische Bild mit 4 Farben (ab Workbench 1.x)
und ein farbiges Bild (IFF FORM ICON, ab AmigaOS 3.5 und AROS)."""
import struct, sys

# Farben: 0 durchsichtig, 1 Umriss, 2 gelb, 3 orange, 4 weiß, 5 grün, 6 rot, 7 blaugrau, 8 dunkel, 9 hell
PAL = [(170,170,170),(17,17,34),(255,238,34),(221,170,0),(255,255,255),(102,204,51),(238,68,51),(68,85,136),(34,34,68),(204,204,221)]
# klassisch: 0 Hintergrund, 1 weiß, 2 schwarz, 3 orange (Farben der Workbench 1.3)
WB = [0, 2, 3, 3, 1, 2, 3, 2, 2, 1]

def lemon(x, y, wink):
    """Zitrone in Einheiten: Mitte 0/0, Körper etwa 15 breit und 11 hoch (halbe Achsen)"""
    def body(x, y, g=0):
        return (x/(14+g))**2 + (y/(11+g))**2 <= 1 or (abs(y) <= 3.2+g-(abs(x)-13)*.55 and 10 < abs(x) <= 18+g)
    lx, ly = x-5, y+14.5                        # Blatt, schräg am Stiel
    a, b = lx*.94+ly*-.34, lx*.34+ly*.94
    if (a/7.5)**2 + (b/3.2)**2 <= 1: return 1 if (a/6.3)**2 + (b/2)**2 > 1 or abs(b) < .45 and a > -5 else 5
    if abs(x+1.5) < 1.3 and -15 < y < -10: return 1
    if not body(x, y, 1.3): return 0
    if not body(x, y): return 1
    for ex in (-4.5, 4.5):                      # Augen
        if wink and ex > 0:
            if abs(x-ex) < 2.8 and abs(y+1.5) < .8: return 1
        elif ((x-ex)/2.8)**2 + ((y+2)/3.6)**2 <= 1: return 1 if abs(x-ex-.6) < 1.3 and abs(y+1.4) < 1.8 else 4
    d = (x/6)**2 + ((y-3)/4)**2                 # Mund
    if y > 3 and d <= 1: return 6 if wink and d < .6 else 1 if wink or d > .5 else 2
    if ((x+8)/2)**2 + ((y+5.5)/1.8)**2 <= 1: return 4
    return 3 if ((x+2)/14)**2 + ((y+2.5)/11)**2 > 1 else 2

def disk(x, y, wink):
    """3,5-Zoll-Diskette 44x44 Einheiten mit Zitrone auf dem Etikett"""
    if max(abs(x), abs(y)) > 22 or x-y > 40: return 0
    if max(abs(x), abs(y)) > 21 or x-y > 38.6: return 1
    if y < -10:
        if -11 < x < 11: return 1 if abs(x) > 10 or y > -11 else 8 if 3 < x < 8 and y > -19 else 9
        return 7
    if abs(x) < 19 and y > -7:
        if abs(x) > 18 or y < -6: return 1
        c = lemon(x*1.12, (y-9)*1.12+1.5, wink)
        return c or 4
    return 7

def render(f, w, h, sx, sy, wink):
    return [[f((i+.5-w/2)*sx, (j+.5-h/2)*sy, wink) for i in range(w)] for j in range(h)]

def planar(im):
    w = len(im[0]); ww = (w+15)//16*16; o = b''
    for p in range(2):
        for r in im:
            v = 0
            for i in range(ww): v = v << 1 | (WB[r[i]] >> p & 1 if i < w else 0)
            o += v.to_bytes(ww//8, 'big')
    return struct.pack('>5hIBBI', 0, 0, w, len(im), 2, 1, 3, 0, 0) + o

def cstr(s): return struct.pack('>I', len(s)+1) + s.encode() + b'\0'
def chunk(n, d): return n + struct.pack('>I', len(d)) + d + b'\0'*(len(d) & 1)

def info(kind, classic, colour, tool, stack):
    w, h = len(classic[0][0]), len(classic[0]); NOPOS = 0x80000000
    o = struct.pack('>HH', 0xe310, 1)
    o += struct.pack('>I4h3HIIIiIHI', 0, 0, 0, w, h+1, 6, 3, 1, 1, 1, 0, 0, 0, 0, 0)     # Gadget mit zweitem Bild
    o += struct.pack('>BBIIIIIII', kind, 0, 1 if tool else 0, 0, NOPOS, NOPOS, 1 if kind == 1 else 0, 0, stack)
    if kind == 1:                                       # Fenster der Diskette
        o += struct.pack('>4hBBIIIIIII4hH', 60, 40, 340, 110, 255, 255, 0, 0x0240027f, 0, 0, 0, 0, 0, 94, 65, -1, -1, 1)
        o += struct.pack('>II', 0, 0)
    for im in classic: o += planar(im)
    if tool: o += cstr(tool)
    cw, ch = len(colour[0][0]), len(colour[0])
    f = chunk(b'FACE', struct.pack('>BBBBH', cw-1, ch-1, 1, 0x11, len(PAL)*3-1))        # ohne Rahmen
    for im in colour:
        d = bytes(c for r in im for c in r); pal = bytes(v for c in PAL for v in c)
        f += chunk(b'IMAG', struct.pack('>BBBBBBHH', 0, len(PAL)-1, 3, 0, 0, 8, len(d)-1, len(pal)-1) + d + pal)
    return o + chunk(b'FORM', b'ICON' + f)

if __name__ == '__main__':
    out = []
    for f, kind, tool, cw, ch, nx, ny, name in ((disk, 1, 'SYS:System/DiskCopy', 46, 23, 46, 46, 1), (lemon, 3, '', 46, 20, 44, 40, 2)):
        ux, uy = (1, 2) if f is disk else (.88, 1.76)
        g = f if f is disk else (lambda x, y, k: lemon(x, y-3.5, k))
        cl = [render(g, cw, ch, ux, uy, k) for k in (0, 1)]
        co = [render(g, nx, ny, 1 if f is disk else .92, 1 if f is disk else .92, k) for k in (0, 1)]
        open(sys.argv[name], 'wb').write(info(kind, cl, co, tool, 8192 if kind == 3 else 0)); out += [(cl, 1), (co, 0)]
    if len(sys.argv) > 3:                               # Vorschau: klassisch in Farben von 1.3 und 2.0, dann farbig
        T = [[(0,85,170),(255,255,255),(0,0,34),(255,136,0)], [(170,170,170),(0,0,0),(255,255,255),(102,136,187)]]
        W, H = 320, 200; px = [[(120,120,120)]*W for _ in range(H)]; oy = 2
        for (cl, _), (co, _) in (out[:2], out[2:]):
            ox = 4
            for ims, tab in ((cl, T[0]), (cl, T[1]), (co, None)):
                for im in ims:
                    for j, r in enumerate(im):
                        for i, c in enumerate(r):
                            v = PAL[c] if tab is None else tab[WB[c]]
                            for k in range(1 if tab is None else 2): px[oy+(j if tab is None else 2*j+k)][ox+i] = v
                    ox += 52
            oy += 56
        open(sys.argv[3], 'wb').write(b'P6 320 200 255\n' + bytes(v for r in px for p in r for v in p))
