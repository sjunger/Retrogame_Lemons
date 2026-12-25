/* Zeichnen: Figuren, Schrift, Wiederherstellen des Hintergrunds */
#include "game.h"

typedef struct { u8 w, n, y, h; } Dirty;
#define MAXD 160
static Dirty dirty[BUFS][MAXD];
static s16 ndirty[BUFS];
s16 cur_buf;
static u16 *back;

static void add(s16 b, s16 w0, s16 w1, s16 y0, s16 y1)
{
    Dirty *d;
    if (w0 < 0) w0 = 0;
    if (w1 > 19) w1 = 19;
    if (y0 < 0) y0 = 0;
    if (y1 >= SCRH) y1 = SCRH - 1;
    if (w0 > w1 || y0 > y1) return;
    if (ndirty[b] >= MAXD) {        /* Liste voll: ganzes Bild */
        d = dirty[b]; ndirty[b] = MAXD;
        d->w = 0; d->n = 20; d->y = 0; d->h = SCRH;
        return;
    }
    d = &dirty[b][ndirty[b]++];
    d->w = w0; d->n = w1 - w0 + 1; d->y = y0; d->h = y1 - y0 + 1;
}
void mark(s16 w0, s16 w1, s16 y0, s16 y1)
{
    s16 b;
    for (b = 0; b < BUFS; b++) add(b, w0, w1, y0, y1);
}
void mark_all(void)
{
    s16 b;
    for (b = 0; b < BUFS; b++) { ndirty[b] = 0; add(b, 0, 19, 0, SCRH - 1); }
}

static void restore(const Dirty *d)
{
    u32 off = (u32)d->y * ROWW;
    s16 h = d->h, n = d->n, i, p;
    if (n == 20) {                  /* volle Breite: am Stück kopieren */
        const u32 *s = (const u32 *)(plat_bg + off);
        u32 *t = (u32 *)(back + off);
        while (h--) for (i = 0; i < 10; i++) { *t++ = *s++; *t++ = *s++; *t++ = *s++; *t++ = *s++; }
        return;
    }
    off += d->w * WSTEP;
    while (h--) {
#ifdef AMIGA_BUILD
        for (p = 0; p < 4; p++) {
            const u16 *s = plat_bg + off + p * PSTEP;
            u16 *t = back + off + p * PSTEP;
            for (i = n; i > 0; i--) *t++ = *s++;
        }
#else
        const u32 *s = (const u32 *)(plat_bg + off);
        u32 *t = (u32 *)(back + off);
        (void)p;
        for (i = n; i > 0; i--) { *t++ = *s++; *t++ = *s++; }
#endif
        off += ROWW;
    }
}

void frame_begin(void)
{
    s16 i;
    const Dirty *d = dirty[cur_buf];
    back = plat_buf[cur_buf];
    if (ndirty[cur_buf] >= MAXD) restore(d);
    else for (i = ndirty[cur_buf]; i > 0; i--) restore(d++);
    ndirty[cur_buf] = 0;
}
void frame_end(s16 vbls)
{
    plat_show(cur_buf, vbls);
    if (++cur_buf >= BUFS) cur_buf = 0;
}

void sprite_on(u16 *dst, const u16 *img, s16 x, s16 y, s16 h)
{
    s16 w = x >> 4, s = 16 - (x & 15), p;
    s16 L = w >= 0 && w < 20, R = w >= -1 && w < 19 && s != 16;
    u16 *d;
    if (!L && !R) return;
    if (y < 0) { img -= y * 5; h += y; y = 0; }
    if (y + h > SCRH) h = SCRH - y;
    d = dst + (s32)y * ROWW + w * WSTEP;
    for (; h > 0; h--, d += ROWW, img += 5) {
        u32 m;
        u16 ml, mr, *q = d;
        if (!img[0]) continue;
        m = (u32)img[0] << s;
        ml = ~(u16)(m >> 16); mr = ~(u16)m;
        for (p = 1; p < 5; p++, q += PSTEP) {
            u32 v = (u32)img[p] << s;
            if (L) q[0] = (q[0] & ml) | (u16)(v >> 16);
            if (R) q[WSTEP] = (q[WSTEP] & mr) | (u16)v;
        }
    }
}
/* Figur mit Ankerspalte 7 in den unsichtbaren Puffer */
void sprite(const u16 *img, s16 x, s16 y, s16 h)
{
    x -= 7;
    sprite_on(back, img, x, y, h);
    add(cur_buf, x >> 4, (x + 15) >> 4, y, y + h - 1);
}

void rect(s16 x, s16 y, s16 w, s16 h, s16 col)
{
    s16 x1 = x + w - 1, w0, w1, i, p;
    u16 a, b;
    if (x < 0) x = 0;
    if (x1 >= SCRW) x1 = SCRW - 1;
    if (y < 0) { h += y; y = 0; }
    if (y + h > SCRH) h = SCRH - y;
    if (x > x1 || h <= 0) return;
    w0 = x >> 4; w1 = x1 >> 4;
    a = 0xffffu >> (x & 15); b = 0xffffu << (15 - (x1 & 15));
    mark(w0, w1, y, y + h - 1);
    for (; h > 0; h--, y++)
        for (i = w0; i <= w1; i++) {
            u16 k = 0xffff, *d = plat_bg + (s32)y * ROWW + i * WSTEP;
            if (i == w0) k &= a;
            if (i == w1) k &= b;
            for (p = 0; p < 4; p++, d += PSTEP)
                if (col >> p & 1) *d |= k; else *d &= ~k;
        }
}

void text(s16 cx, s16 y, const char *s, s16 col)
{
    s16 start = cx, i, p;
    for (; *s && cx < 40; s++, cx++) {
        const u8 *f = font[(*s - 32) & 63];
        u16 *d = plat_bg + (s32)y * ROWW + (cx >> 1) * WSTEP;
        for (i = 0; i < 8; i++, d += ROWW) {
            u16 k = cx & 1 ? f[i] : f[i] << 8, *q = d;
            for (p = 0; p < 4; p++, q += PSTEP)
                if (col >> p & 1) *q |= k; else *q &= ~k;
        }
    }
    if (cx > start) mark(start >> 1, (cx - 1) >> 1, y, y + 7);
}
void text_mid(s16 y, const char *s, s16 col)
{
    s16 n = 0;
    while (s[n]) n++;
    text((40 - n) >> 1, y, s, col);
}
void big_char(s16 x, s16 y, s16 sc, char ch, s16 col)
{
    s16 i, j;
    for (j = 0; j < 7; j++)
        for (i = 0; i < 5; i++)
            if (font[(ch - 32) & 63][j] >> (6 - i) & 1) rect(x + i * sc, y + j * sc, sc, sc, col);
}
