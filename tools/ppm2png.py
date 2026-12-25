import sys, zlib, struct
def png(path, w, h, rgb, s=2):
    raw = b''
    for y in range(h):
        r = rgb[y*w*3:(y+1)*w*3]; r = b''.join(r[i:i+3]*s for i in range(0, len(r), 3)); raw += (b'\0' + r)*s
    ch = lambda t, d: struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t+d))
    open(path, 'wb').write(b'\x89PNG\r\n\x1a\n' + ch(b'IHDR', struct.pack('>IIBBBBB', w*s, h*s, 8, 2, 0, 0, 0)) + ch(b'IDAT', zlib.compress(raw)) + ch(b'IEND', b''))
# mehrere Bilder in zwei Spalten
fs = sys.argv[2:]; W, H = 320, 200; cols = 2 if len(fs) > 1 else 1
ims = [open(f, 'rb').read()[15:] for f in fs]; rows = (len(ims)+cols-1)//cols; o = bytearray(W*cols*H*rows*3)
for k, im in enumerate(ims):
    for y in range(H):
        p = ((k//cols*H+y)*W*cols + (k%cols)*W)*3; o[p:p+W*3] = im[y*W*3:(y+1)*W*3]
png(sys.argv[1], W*cols, H*rows, bytes(o), 2 if cols == 1 else 1)
