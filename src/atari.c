/* Atari ST/STE: Bild, Maus, Tastatur, YM2149 */
#include <mint/osbind.h>
#include "plat.h"
#include "data.h"

#define REG8(a) (*(volatile u8 *)(a))
#define REG16(a) (*(volatile u16 *)(a))
#define REG32(a) (*(volatile u32 *)(a))
#define PAL ((volatile u16 *)0xffff8240)

u16 *plat_buf[BUFS], *plat_bg;
volatile s16 mouse_x = 160, mouse_y = 100;
volatile u8 mouse_l, mouse_r, plat_key;
volatile u16 plat_vbls;

static u8 pool[(BUFS + 1) * 32000 + 256 * (BUFS + 1)];
static u16 *volatile pending, *front, *old_scr;
static u16 save[2][16 * 8];
static s16 save_y[2], save_w[2], slot;
static u16 last_show;

/* ---- Mauszeiger: Fadenkreuz, im VBL auf das sichtbare Bild gemalt ---- */
static const u16 cur_mask[15] = { 0x0380,0x0380,0x0380,0x0380,0x0100,0x0000,0xf01e,0xf83e,0xf01e,0x0000,0x0100,0x0380,0x0380,0x0380,0x0380 };
static const u16 cur_core[15] = { 0x0100,0x0100,0x0100,0x0000,0x0000,0x0000,0x0000,0xe00e,0x0000,0x0000,0x0000,0x0000,0x0100,0x0100,0x0100 };

static void cursor_restore(u16 *scr, s16 k)
{
    u16 *d = scr + (s32)save_y[k] * ROWW + save_w[k] * 4, *s = save[k];
    s16 i, j;
    for (i = 0; i < 15 && save_y[k] + i < SCRH; i++, d += ROWW, s += 8)
        for (j = 0; j < 8; j++) d[j] = s[j];
}
static void cursor_draw(u16 *scr, s16 k)
{
    s16 x = mouse_x - 7, y = mouse_y - 7, i, j, sh, off = 0;
    u16 *d, *s = save[k];
    s16 w;
    if (y < 0) { off = -y; y = 0; }
    w = x >> 4; sh = 16 - (x & 15);
    if (w < 0) { w = 0; sh = 16 - x; }                 /* links angeschnitten */
    else if (w > 18) { sh -= (w - 18) * 16; w = 18; }  /* rechts angeschnitten */
    save_y[k] = y; save_w[k] = w;
    d = scr + (s32)y * ROWW + w * 4;
    for (i = 0; y + i < SCRH && i < 15; i++, d += ROWW, s += 8) {
        u32 m = 0, c = 0;
        for (j = 0; j < 8; j++) s[j] = d[j];
        if (i + off < 15) {
            m = cur_mask[i + off]; c = cur_core[i + off];
            if (sh >= 0) { m <<= sh; c <<= sh; } else { m >>= -sh; c >>= -sh; }
        }
        for (j = 0; j < 2; j++) {
            u16 mm = j ? (u16)m : (u16)(m >> 16), cc = j ? (u16)c : (u16)(c >> 16);
            u16 e = mm & ~cc;                          /* Rand 12, Kern 11 */
            d[j * 4 + 0] = (d[j * 4 + 0] & ~mm) | cc;
            d[j * 4 + 1] = (d[j * 4 + 1] & ~mm) | cc;
            d[j * 4 + 2] = (d[j * 4 + 2] & ~mm) | e;
            d[j * 4 + 3] = d[j * 4 + 3] | mm;
        }
    }
}

/* ---- YM2149 ---- */
static u8 mixer = 0x38, fx_on;
static void ym(u8 r, u8 v) { REG8(0xffff8800) = r; REG8(0xffff8802) = v; }
static void ym_mixer(void)
{
    u8 keep;
    REG8(0xffff8800) = 7; keep = REG8(0xffff8800) & 0xc0;
    REG8(0xffff8802) = keep | mixer;
}
void plat_voice(s16 ch, s16 note, s16 vol)
{
    u16 p = per_st[note];
    if (ch == 2 && fx_on) return;       /* Kanal C gehört gerade dem Geräusch */
    ym(ch * 2, p); ym(ch * 2 + 1, p >> 8); ym(8 + ch, vol);
}
void plat_sfx(s16 note, s16 vol, s16 noise)
{
    u16 p = per_st[note];
    fx_on = vol != 0;
    mixer = noise && vol ? 0x1c : 0x38;
    if (noise) ym(6, 31 - (note >> 1));
    ym(4, p); ym(5, p >> 8); ym(10, vol);
    ym_mixer();
}

static void vbl(void)
{
    plat_vbls++;
    if (old_scr) { cursor_restore(old_scr, slot ^ 1); old_scr = 0; }
    if (pending) {
        u32 a = (u32)pending;
        REG8(0xffff8201) = a >> 16; REG8(0xffff8203) = a >> 8;
        old_scr = front; front = pending; pending = 0; slot ^= 1;
    } else cursor_restore(front, slot);
    cursor_draw(front, slot);
    sound_vbl();
}

/* ---- Maus ---- */
static u8 old_btn;
void mouse_packet(volatile s8 *p) __asm__("mouse_packet");
void mouse_packet(volatile s8 *p)
{
    u8 b = p[0] & 3;
    s16 x = mouse_x + p[1], y = mouse_y + p[2];
    if (((u8)p[0] & 0xfc) != 0xf8) return;
    if (x < 0) x = 0;
    if (x > 319) x = 319;
    if (y < 0) y = 0;
    if (y > 199) y = 199;
    mouse_x = x; mouse_y = y;
    if ((b & 2) && !(old_btn & 2)) mouse_l = 1;
    if ((b & 1) && !(old_btn & 1)) mouse_r = 1;
    old_btn = b;
}
void mouse_vec(void) __asm__("mouse_vec");
__asm__("\t.text\n\t.even\nmouse_vec:\n\tmovem.l %d0-%d2/%a0-%a1,-(%sp)\n\tmove.l %a0,-(%sp)\n\tjsr mouse_packet\n\taddq.l #4,%sp\n\tmovem.l (%sp)+,%d0-%d2/%a0-%a1\n\trts\n");

void plat_poll(void)
{
    while (Bconstat(2)) {
        u8 sc = (u32)Bconin(2) >> 16, k = K_NONE;
        if (sc >= 0x02 && sc <= 0x07) k = K_1 + sc - 0x02;
        else if (sc >= 0x3b && sc <= 0x40) k = K_1 + sc - 0x3b;
        else if (sc == 0x19) k = K_PAUSE;
        else if (sc == 0x21) k = K_FAST;
        else if (sc == 0x01) k = K_ESC;
        else if (sc == 0x39 || sc == 0x1c) k = K_OK;
        else if (sc == 0x4b) k = K_LEFT;
        else if (sc == 0x4d) k = K_RIGHT;
        else if (sc == 0x32) k = K_MUSIC;
        else if (sc == 0x26) k = K_LANG;
        if (k) plat_key = k;
    }
}

/* ---- Bild ---- */
static u16 st_col(u16 c) { return ((c >> 1) & 0x777) | ((c & 0x111) << 3); }  /* STE-Bitfolge */
void plat_color(s16 i, u16 c) { PAL[i] = st_col(c); }
void plat_palette(const u16 *p, s16 theme)
{
    s16 i;
    (void)theme;
    Vsync();
    for (i = 0; i < 16; i++) plat_color(i, p[i]);
}
void plat_show(s16 b, s16 n)
{
    while ((u16)(plat_vbls - last_show) < (u16)n) ;
    while (pending) ;
    last_show = plat_vbls;
    pending = plat_buf[b];
}

#ifdef AUTOPLAY
void plat_log(const char *s) { (void)Cconws(s); }
#endif

int main(void)
{
    s16 i, rez;
    void *old_ssp, *old_log, *old_phys;
    u16 pal[16];
    u8 conterm, sync;
    _KBDVECS *kv;
    void *old_mouse;
    volatile u32 *q;
    s16 nq;

    rez = Getrez();
    if (rez > 1) {
        (void)Cconws("LEMONS braucht einen Farbmonitor.\r\nTaste...");
        (void)Bconin(2);
        return 1;
    }
    for (i = 0; i <= BUFS; i++) {
        u16 *p = (u16 *)((((u32)pool + 255) & ~255ul) + (u32)i * 32000);
        /* 32000 ist durch 256 teilbar: alle Puffer liegen richtig */
        if (i < BUFS) plat_buf[i] = p; else plat_bg = p;
    }
    old_log = (void *)Logbase(); old_phys = (void *)Physbase();
    Setscreen(plat_buf[0], plat_buf[0], 0);
    (void)Cursconf(0, 0);
    Vsync();
    old_ssp = (void *)Super(0L);
    conterm = REG8(0x484); REG8(0x484) = conterm & ~5;     /* kein Tastenklick, kein Glockenton */
    sync = REG8(0xffff820a); REG8(0xffff820a) = sync | 2; /* 50 Hz */
    for (i = 0; i < 16; i++) pal[i] = PAL[i];
    front = plat_buf[2];
    cursor_draw(front, slot);
    pending = plat_buf[1];
    ym_mixer();
    nq = REG16(0x454); q = (volatile u32 *)REG32(0x456);
    for (i = 1; i < nq && q[i]; i++) ;
    if (i == nq) i = nq - 1;
    q[i] = (u32)vbl;
    kv = (_KBDVECS *)Kbdvbase();
    old_mouse = (void *)kv->mousevec;
    kv->mousevec = (void *)mouse_vec;

    game_main();

    kv->mousevec = old_mouse;
    q[i] = 0;
    for (i = 0; i < 3; i++) ym(8 + i, 0);
    REG8(0x484) = conterm;
    Vsync();
    for (i = 0; i < 16; i++) PAL[i] = pal[i];
    REG8(0xffff820a) = sync;
    (void)Super(old_ssp);
    Setscreen(old_log, old_phys, rez);
    return 0;
}
