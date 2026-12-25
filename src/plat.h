/* Schnittstelle zwischen Spiel und Rechner (amiga.c, atari.c, host.c) */
#ifndef PLAT_H
#define PLAT_H
#include "types.h"

/* Bildspeicher: 320x200, 4 Ebenen, 160 Bytes je Zeile auf beiden Rechnern.
   Nur die Reihenfolge der Worte unterscheidet sich. Angaben in Worten. */
#define ROWW 80
#ifdef AMIGA_BUILD
#define WSTEP 1   /* Amiga: Ebenen zeilenweise verschachtelt */
#define PSTEP 20
#else
#define WSTEP 4   /* Atari ST: Ebenen wortweise verschachtelt */
#define PSTEP 1
#endif
#define SCRW 320
#define SCRH 200
#define PLAYH 168
#define BUFS 3

enum { K_NONE, K_1, K_2, K_3, K_4, K_5, K_6, K_PAUSE, K_FAST, K_ESC, K_OK, K_LEFT, K_RIGHT, K_MUSIC, K_LANG };

extern u16 *plat_buf[BUFS];         /* drei Bildpuffer */
extern u16 *plat_bg;                /* Hintergrund ohne Figuren */
extern volatile s16 mouse_x, mouse_y;
extern volatile u8 mouse_l, mouse_r; /* Klicks seit dem letzten Abholen */
extern volatile u8 plat_key;        /* letzte Taste, vom Spiel auf 0 gesetzt */
extern volatile u16 plat_vbls;

void plat_show(s16 buf, s16 vbls);  /* zeigt Puffer, frühestens vbls Bilder nach dem letzten */
void plat_palette(const u16 *pal, s16 theme);  /* 16 Farben 0xRGB */
void plat_color(s16 i, u16 rgb);
void plat_poll(void);
void plat_voice(s16 ch, s16 note, s16 vol);   /* ch 0-2, vol 0-15 */
void plat_sfx(s16 note, s16 vol, s16 noise);

#ifdef AUTOPLAY
void plat_log(const char *s);         /* Testausgabe */
#endif
void sound_vbl(void);               /* ruft die Plattform 50-mal je Sekunde */
void game_main(void);
#endif
