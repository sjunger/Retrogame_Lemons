/* Gelände: Bitmasken für Kollision, daraus wird das Bild berechnet */
#include "game.h"

u16 m_solid[PLAYH][20], m_hard[PLAYH][20], m_peel[PLAYH][20], m_grate[PLAYH][20], m_hill[PLAYH][20];
s16 g_waterline;

s16 solid(s16 x, s16 y)
{
    if (x < 0 || x >= SCRW) return 1;
    if (y < 0 || y >= PLAYH) return 0;
    return (m_solid[y][x >> 4] & (0x8000 >> (x & 15))) != 0;
}
s16 hard(s16 x, s16 y)
{
    if (x < 0 || x >= SCRW) return 1;
    if (y < 0 || y >= PLAYH) return 0;
    return (m_hard[y][x >> 4] & (0x8000 >> (x & 15))) != 0;
}
s16 deadly(s16 x, s16 y)
{
    if (y >= g_waterline + 5) return 1;
    if (x < 0 || x >= SCRW || y < 0 || y >= PLAYH) return 0;
    return (m_grate[y][x >> 4] & (0x8000 >> (x & 15))) != 0;
}

static void span(u16 m[PLAYH][20], s16 y, s16 x0, s16 x1, s16 set)
{
    s16 w, w1;
    u16 a, b, *p;
    if (y < 0 || y >= PLAYH) return;
    if (x0 < 0) x0 = 0;
    if (x1 >= SCRW) x1 = SCRW - 1;
    if (x0 > x1) return;
    p = m[y];
    w = x0 >> 4; w1 = x1 >> 4;
    a = 0xffffu >> (x0 & 15);
    b = 0xffffu << (15 - (x1 & 15));
    for (; w <= w1; w++) {
        u16 k = a;
        if (w == w1) k &= b;
        if (set) p[w] |= k; else p[w] &= ~k;
        a = 0xffff;
    }
}

static void fill(s16 op, s16 x0, s16 x1, s16 y)
{
    span(m_solid, y, x0, x1, op != OP_CLEAR);
    span(m_hard, y, x0, x1, op == OP_HARD || op == OP_GRATE);
    span(m_grate, y, x0, x1, op == OP_GRATE);
}

void terrain_build(const Level *l)
{
    static const u8 wave[16] = { 0, 1, 3, 6, 10, 14, 17, 19, 20, 19, 17, 14, 10, 6, 3, 1 };
    const s16 *s = l->shape;
    s16 x, y, i;
    u16 *a = &m_solid[0][0], *b = &m_hard[0][0], *c = &m_peel[0][0], *d = &m_grate[0][0], *e = &m_hill[0][0];
    for (i = 0; i < PLAYH * 20; i++) *a++ = *b++ = *c++ = *d++ = *e++ = 0;
    /* Hügel am Horizont */
    for (x = 0; x < SCRW; x++) {
        s16 f = x & 7, k = (x >> 3) & 15, k2 = ((x + 40) >> 4) & 15;
        s16 top = 118 - (wave[k] * (8 - f) + wave[(k + 1) & 15] * f) / 8 - wave[k2];
        u16 bit = 0x8000 >> (x & 15);
        for (y = top; y < PLAYH; y++) m_hill[y][x >> 4] |= bit;
    }
    g_waterline = PLAYH + 20;
    while (*s != OP_END) {
        s16 op = s[0], X = s[1], Y = s[2], W = s[3], H = s[4];
        s += 5;
        if (op == OP_WATER) { g_waterline = Y; continue; }
        for (y = 0; y < H; y++) {
            s16 x0 = X, x1 = X + W - 1;
            if (op == OP_UP) x0 = X + W - 1 - (s16)((s32)(y + 1) * W / H);
            else if (op == OP_DOWN) x1 = X + (s16)((s32)(y + 1) * W / H);
            else if (op == OP_ELLIPSE) {
                s32 v = 2 * y + 1 - H, r = (s32)W * W, t, q = 0;
                t = r - v * v * r / ((s32)H * H);
                while ((q + 1) * (q + 1) <= t) q++;
                x0 = X + (s16)((W - q) >> 1); x1 = X + W - 1 - (s16)((W - q) >> 1);
            }
            fill(op, x0, x1, Y + y);
        }
    }
}

void terrain_clear(s16 x0, s16 x1, s16 y0, s16 y1)
{
    s16 y;
    for (y = y0; y <= y1; y++) {
        s16 x;
        if (y < 0 || y >= PLAYH) continue;
        for (x = x0; x <= x1; x++)
            if (x >= 0 && x < SCRW && !hard(x, y)) {
                u16 k = ~(0x8000 >> (x & 15));
                m_solid[y][x >> 4] &= k; m_peel[y][x >> 4] &= k;
            }
    }
    compose((x0 >> 4) - (x0 & 15 ? 0 : 1), (x1 + 1) >> 4, y0 - 1, y1 + 5);
}

void terrain_peel(s16 x0, s16 x1, s16 y)
{
    s16 i;
    for (i = 0; i < 2; i++) {
        span(m_solid, y + i, x0, x1, 1);
        span(m_peel, y + i, x0, x1, 1);
    }
    compose((x0 - 1) >> 4, (x1 + 1) >> 4, y - 1, y + 6);
}

/* Farbe c überall dort setzen, wo m gesetzt ist */
#define PUT(m, c) do { u16 k_ = (m); \
    if ((c) & 1) p0 |= k_; else p0 &= ~k_; \
    if ((c) & 2) p1 |= k_; else p1 &= ~k_; \
    if ((c) & 4) p2 |= k_; else p2 &= ~k_; \
    if ((c) & 8) p3 |= k_; else p3 &= ~k_; } while (0)

void compose(s16 w0, s16 w1, s16 y0, s16 y1)
{
    static const u16 tuft[4] = { 0xffff, 0xdb6d, 0x4924, 0x0820 };
    s16 y, w;
    if (w0 < 0) w0 = 0;
    if (w1 > 19) w1 = 19;
    if (y0 < 0) y0 = 0;
    if (y1 >= PLAYH) y1 = PLAYH - 1;
    if (w0 > w1 || y0 > y1) return;
    for (y = y0; y <= y1; y++) {
        const u16 *S = m_solid[y];
        const u16 *up = y > 0 ? S - 20 : 0, *dn = y < PLAYH - 1 ? S + 20 : 0;
        const u16 *te = tile_earth[y & 15], *th = tile_hard[y & 15], *tg = tile_grate[y & 15];
        u16 *d = plat_bg + y * ROWW + w0 * WSTEP;
        for (w = w0; w <= w1; w++, d += WSTEP) {
            u16 p0, p1, p2, p3, s = S[w], hi = m_hill[y][w];
            if (!s) {
                p0 = hi; p1 = p2 = p3 = 0;
                if (y >= g_waterline) {
                    u16 k = y == g_waterline ? 0x7e7e : y == g_waterline + 1 ? 0x8181 : (y & 3) == 0 ? 0x0f00 >> (y & 7) : 0;
                    p0 = k; p1 = p2 = p3 = 0xffff;
                }
            } else {
                u16 h = m_hard[y][w], e = s & ~h, a = up ? up[w] : 0xffff, b = dn ? dn[w] : 0xffff, g, r;
                p0 = (te[0] & e) | (th[0] & h);
                p1 = (te[1] & e) | (th[1] & h);
                p2 = (te[2] & e) | (th[2] & h);
                p3 = (te[3] & e) | (th[3] & h);
                PUT(s & ~b, 2);
                r = (s >> 1) | (w ? S[w - 1] << 15 : 0x8000);
                PUT(e & ~r, 4);
                if (e) {            /* Gras auf Erde */
                    s16 n;
                    const u16 *q = S + w - 20;
                    PUT(e & ~a, 6);
                    g = a;
                    for (n = 1; n < 5; n++) {
                        q -= 20;
                        if (y - n - 1 < 0) break;
                        PUT(e & g & ~*q & tuft[n - 1], n < 3 ? 5 : 6);
                        g &= *q;
                    }
                }
                PUT(h & ~a, 11);
                g = m_grate[y][w];
                if (g) {
                    p0 = (p0 & ~g) | (tg[0] & g); p1 = (p1 & ~g) | (tg[1] & g);
                    p2 = (p2 & ~g) | (tg[2] & g); p3 = (p3 & ~g) | (tg[3] & g);
                }
                g = m_peel[y][w];
                if (g) { PUT(g, 10); PUT(g & ~a, 9); }
                g = ~s;
                if (y >= g_waterline) PUT(g, 14); else PUT(g, 0);
                if (y < g_waterline) p0 |= hi & g;
            }
            d[0] = p0; d[PSTEP] = p1; d[2 * PSTEP] = p2; d[3 * PSTEP] = p3;
        }
    }
    mark(w0, w1, y0, y1);
}
