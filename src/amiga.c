/* Amiga OCS/ECS/AGA ab Kickstart 1.2: Copper, Sprite-Zeiger, Paula, input.device */
#include <exec/types.h>
#include <exec/memory.h>
#include <exec/interrupts.h>
#include <exec/io.h>
#include <devices/input.h>
#include <devices/inputevent.h>
#include <graphics/gfxbase.h>
#include <hardware/custom.h>
#include <hardware/dmabits.h>
#include <hardware/intbits.h>
#include <proto/exec.h>
#include <proto/graphics.h>
#include "plat.h"
#include "data.h"

#define hw (*(volatile struct Custom *)0xdff000)
#define TOP_PAL 0x48
#define TOP_NTSC 0x2c

u16 *plat_buf[BUFS], *plat_bg;
volatile s16 mouse_x = 160, mouse_y = 100;
volatile u8 mouse_l, mouse_r, plat_key;
volatile u16 plat_vbls;

static u16 *cop, *cop_bpl, *cop_col, *cop_sky, *spr;
static s8 *wave;
static s16 top;
static u16 last_show;
struct GfxBase *GfxBase;

/* Zeiger als Hardware-Sprite: Farbe 1 = Weiß, 2 = Rand */
static const u16 cur_mask[15] = { 0x0380,0x0380,0x0380,0x0380,0x0100,0x0000,0xf01e,0xf83e,0xf01e,0x0000,0x0100,0x0380,0x0380,0x0380,0x0380 };
static const u16 cur_core[15] = { 0x0100,0x0100,0x0100,0x0000,0x0000,0x0000,0x0000,0xe00e,0x0000,0x0000,0x0000,0x0000,0x0100,0x0100,0x0100 };

/* ---- Paula: 0-2 Musik, 3 Geräusche. wave: 16 Rechteck, 16 Dreieck, 1024 Rauschen ---- */
static u8 noise_on;
void plat_voice(s16 ch, s16 note, s16 vol)
{
    hw.aud[ch].ac_per = per_ami[note];
    hw.aud[ch].ac_vol = ch == 1 ? vol * 4 : vol * 2;   /* der Bass ist ein leises Dreieck */
}
void plat_sfx(s16 note, s16 vol, s16 noise)
{
    if (noise != noise_on) {
        noise_on = noise;
        hw.aud[3].ac_ptr = (UWORD *)(noise ? wave + 32 : wave);
        hw.aud[3].ac_len = noise ? 512 : 8;
    }
    hw.aud[3].ac_per = noise ? 700 - note * 10 : per_ami[note];
    hw.aud[3].ac_vol = vol * 3;
}

/* ---- Bildwechsel ---- */
ULONG vbl_work(void) __asm__("_vbl_work");
ULONG vbl_work(void)
{
    s16 x = mouse_x - 7 + 0x81 - 1, y = mouse_y - 7 + top;
    plat_vbls++;
    if (y < 0x18) y = 0x18;
    spr[0] = (u16)(y << 8) | ((x >> 1) & 0xff);
    spr[1] = (u16)((y + 15) << 8) | (y > 255 ? 4 : 0) | (y + 15 > 255 ? 2 : 0) | (x & 1);
    sound_vbl();
    return 0;
}
void vbl_server(void) __asm__("_vbl_server");
__asm__("\t.text\n\t.even\n_vbl_server:\n\tjsr _vbl_work\n\tlea 0xdff000,%a0\n\tmoveq #0,%d0\n\trts\n");

/* ---- Eingaben: Handler vor Intuition, verschluckt alles ---- */
static u8 key_of(u8 c)
{
    if (c >= 0x01 && c <= 0x06) return K_1 + c - 0x01;
    if (c >= 0x50 && c <= 0x55) return K_1 + c - 0x50;
    switch (c) {
    case 0x19: return K_PAUSE;
    case 0x23: return K_FAST;
    case 0x45: return K_ESC;
    case 0x40: case 0x44: return K_OK;
    case 0x4f: return K_LEFT;
    case 0x4e: return K_RIGHT;
    case 0x37: return K_MUSIC;
    case 0x28: return K_LANG;
    }
    return 0;
}
void input_work(struct InputEvent *e) __asm__("_input_work");
void input_work(struct InputEvent *e)
{
    for (; e; e = e->ie_NextEvent) {
        if (e->ie_Class == IECLASS_RAWMOUSE) {
            s16 x = mouse_x, y = mouse_y;
            if (e->ie_Qualifier & IEQUALIFIER_RELATIVEMOUSE) { x += e->ie_X; y += e->ie_Y; }
            if (x < 0) x = 0;
            if (x > 319) x = 319;
            if (y < 0) y = 0;
            if (y > 199) y = 199;
            mouse_x = x; mouse_y = y;
            if (e->ie_Code == IECODE_LBUTTON) mouse_l = 1;
            if (e->ie_Code == IECODE_RBUTTON) mouse_r = 1;
        } else if (e->ie_Class == IECLASS_RAWKEY && !(e->ie_Code & 0x80)) {
            u8 k = key_of(e->ie_Code);
            if (k) plat_key = k;
        }
    }
}
void input_handler(void) __asm__("_input_handler");
__asm__("\t.text\n\t.even\n_input_handler:\n\tmove.l %a0,-(%sp)\n\tjsr _input_work\n\taddq.l #4,%sp\n\tmoveq #0,%d0\n\trts\n");
void plat_poll(void) {}

/* ---- Bild ---- */
#define COP(r, v) (*c++ = (r), *c++ = (v))
#define SKYSTEPS 21
static void build_copper(void)
{
    u16 *c = cop;
    s16 i;
    COP(0x1fc, 0); COP(0x106, 0x0c00);          /* AGA: alte Betriebsart */
    COP(0x08e, (top << 8) | 0x81);
    COP(0x090, (((top + SCRH) & 0xff) << 8) | 0xc1);
    COP(0x092, 0x38); COP(0x094, 0xd0);
    COP(0x100, 0x4200); COP(0x102, 0); COP(0x104, 0x24);
    COP(0x108, 120); COP(0x10a, 120);
    for (i = 0; i < 8; i++) {
        u32 a = (u32)(i ? spr + 40 : spr);
        COP(0x120 + i * 4, a >> 16); COP(0x122 + i * 4, a);
    }
    cop_bpl = c;
    for (i = 0; i < 4; i++) { COP(0xe0 + i * 4, 0); COP(0xe2 + i * 4, 0); }
    cop_col = c;
    for (i = 0; i < 16; i++) COP(0x180 + i * 2, 0);
    COP(0x1a2, 0xfff); COP(0x1a4, 0x111); COP(0x1a6, 0xe43);
    cop_sky = c;
    for (i = 0; i < SKYSTEPS; i++) { COP(((top + i * 8) << 8) | 7, 0xfffe); COP(0x180, 0); }
    COP(((top + 183) << 8) | 7, 0xfffe); COP(0x180, 0);  /* unter dem Bild wieder dunkel */
    COP(0xffff, 0xfffe);
}
static void set_bpl(u16 *b)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        u32 a = (u32)(b + i * PSTEP);
        cop_bpl[i * 4 + 1] = a >> 16; cop_bpl[i * 4 + 3] = a;
    }
}
void plat_color(s16 i, u16 c) { cop_col[i * 2 + 1] = c; }
void plat_palette(const u16 *p, s16 theme)
{
    /* Himmelsverlauf: oben dunkel, unten die Zielfarbe */
    static const u8 low[3][3] = { { 2, 5, 11 }, { 8, 3, 8 }, { 2, 8, 10 } };
    s16 i;
    for (i = 0; i < 16; i++) plat_color(i, p[i]);
    for (i = 0; i < SKYSTEPS; i++) {
        s16 r = p[0] >> 8, g = p[0] >> 4 & 15, b = p[0] & 15;
        r += (low[theme][0] - r) * i / (SKYSTEPS + 6);
        g += (low[theme][1] - g) * i / (SKYSTEPS + 6);
        b += (low[theme][2] - b) * i / (SKYSTEPS + 6);
        cop_sky[i * 4 + 3] = r << 8 | g << 4 | b;
    }
    cop_sky[SKYSTEPS * 4 + 3] = p[0];
}
void plat_show(s16 b, s16 n)
{
    while ((u16)(plat_vbls - last_show) < (u16)n) ;
    last_show = plat_vbls;
    set_bpl(plat_buf[b]);
}

#ifdef AUTOPLAY
void plat_log(const char *s)
{
    hw.serper = 372;
    for (; *s; s++) { while (!(hw.serdatr & 0x2000)) ; hw.serdat = 0x100 | *s; }
}
#endif

int main(void)
{
    static struct Interrupt vb, ih;
    struct MsgPort *port = 0;
    static struct IOStdReq io;
    struct View *old;
    s16 i, ok = 1;
    u16 seed = 0xace1, dma;

    GfxBase = (struct GfxBase *)OpenLibrary((CONST_STRPTR)"graphics.library", 33);
    if (!GfxBase) return 20;
    for (i = 0; i < BUFS; i++) if (!(plat_buf[i] = AllocMem(32000, MEMF_CHIP | MEMF_CLEAR))) ok = 0;
    if (!(plat_bg = AllocMem(32000, MEMF_CLEAR))) ok = 0;   /* darf schnelles RAM sein */
    if (!(cop = AllocMem(1024, MEMF_CHIP | MEMF_CLEAR))) ok = 0;
    if (!(spr = AllocMem(128, MEMF_CHIP | MEMF_CLEAR))) ok = 0;
    if (!(wave = AllocMem(1056, MEMF_CHIP | MEMF_CLEAR))) ok = 0;
    if (ok) {
        for (i = 0; i < 15; i++) {
            spr[2 + i * 2] = cur_core[i];
            spr[3 + i * 2] = cur_mask[i] & ~cur_core[i];
        }
        for (i = 0; i < 16; i++) {
            wave[i] = i < 6 ? 90 : -54;
            wave[16 + i] = i < 8 ? -112 + i * 32 : 112 - (i - 8) * 32;
        }
        for (i = 0; i < 1024; i++) {
            seed = (seed >> 1) ^ (-(seed & 1) & 0xb400);
            wave[32 + i] = (s8)seed;
        }
        top = GfxBase->DisplayFlags & PAL ? TOP_PAL : TOP_NTSC;
        build_copper();
        set_bpl(plat_buf[0]);

        port = (struct MsgPort *)AllocMem(sizeof(struct MsgPort), MEMF_PUBLIC | MEMF_CLEAR);
        port->mp_Node.ln_Type = NT_MSGPORT; port->mp_SigBit = AllocSignal(-1); port->mp_SigTask = FindTask(0);
        port->mp_MsgList.lh_Head = (struct Node *)&port->mp_MsgList.lh_Tail;
        port->mp_MsgList.lh_TailPred = (struct Node *)&port->mp_MsgList.lh_Head;
        io.io_Message.mn_ReplyPort = port; io.io_Message.mn_Length = sizeof io;
        if (!OpenDevice((CONST_STRPTR)"input.device", 0, (struct IORequest *)&io, 0)) {
            ih.is_Code = (void (*)())input_handler; ih.is_Node.ln_Pri = 100; ih.is_Node.ln_Name = (char *)"Lemons";
            io.io_Command = IND_ADDHANDLER; io.io_Data = &ih;
            DoIO((struct IORequest *)&io);

            old = GfxBase->ActiView;
            LoadView(0); WaitTOF(); WaitTOF();
            dma = hw.dmaconr;
            hw.dmacon = DMAF_SPRITE | DMAF_AUDIO;
            for (i = 0; i < 4; i++) {
                hw.aud[i].ac_ptr = (UWORD *)(i == 1 ? wave + 16 : wave);
                hw.aud[i].ac_len = 8; hw.aud[i].ac_per = 400; hw.aud[i].ac_vol = 0;
            }
            hw.adkcon = 0x00ff;
            hw.cop1lc = (ULONG)cop;
            hw.copjmp1 = 0;
            WaitTOF();
            hw.dmacon = DMAF_SETCLR | DMAF_MASTER | DMAF_RASTER | DMAF_COPPER | DMAF_SPRITE | DMAF_AUDIO;
            vb.is_Node.ln_Type = NT_INTERRUPT; vb.is_Node.ln_Name = (char *)"Lemons";
            vb.is_Code = (void (*)())vbl_server;
            AddIntServer(INTB_VERTB, &vb);

            game_main();

            RemIntServer(INTB_VERTB, &vb);
            for (i = 0; i < 4; i++) hw.aud[i].ac_vol = 0;
            hw.dmacon = DMAF_AUDIO;
            hw.dmacon = DMAF_SETCLR | (dma & (DMAF_SPRITE | DMAF_RASTER | DMAF_COPPER));
            hw.cop1lc = (ULONG)GfxBase->copinit;
            LoadView(old); WaitTOF(); WaitTOF();
            io.io_Command = IND_REMHANDLER; io.io_Data = &ih;
            DoIO((struct IORequest *)&io);
            CloseDevice((struct IORequest *)&io);
        }
        FreeSignal(port->mp_SigBit);
        FreeMem(port, sizeof(struct MsgPort));
    }
    if (wave) FreeMem(wave, 1056);
    if (spr) FreeMem(spr, 128);
    if (cop) FreeMem(cop, 1024);
    if (plat_bg) FreeMem(plat_bg, 32000);
    for (i = 0; i < BUFS; i++) if (plat_buf[i]) FreeMem(plat_buf[i], 32000);
    CloseLibrary((struct Library *)GfxBase);
    return ok ? 0 : 20;
}
