/* Musik und Geräusche, läuft im Bildtakt (50 Hz) */
#include "game.h"

static const Song *volatile cur;
static volatile u8 mute;
static u8 pos, cnt;
static u8 nt[3], vo[3];

typedef struct { u8 note, vol, noise; } Fx;
static const Fx f_click[] = { {36,10,0},{43,6,0},{0,0,0} };
static const Fx f_fall[] = { {34,9,0},{32,9,0},{30,8,0},{28,8,0},{26,7,0},{24,6,0},{0,0,0} };
static const Fx f_splat[] = { {20,14,1},{14,13,1},{10,11,1},{8,8,1},{6,5,1},{0,0,0} };
static const Fx f_save[] = { {31,11,0},{35,11,0},{38,11,0},{43,11,0},{43,8,0},{43,4,0},{0,0,0} };
static const Fx f_no[] = { {12,11,0},{12,11,0},{8,11,0},{8,9,0},{0,0,0} };
static const Fx f_spray[] = { {40,7,1},{44,5,1},{40,3,1},{0,0,0} };
static const Fx f_win[] = { {24,12,0},{24,10,0},{24,8,0},{28,12,0},{28,10,0},{28,8,0},{31,12,0},{31,10,0},{31,8,0},{36,13,0},{36,12,0},{36,11,0},{36,9,0},{36,7,0},{36,4,0},{0,0,0} };
static const Fx f_lose[] = { {22,12,0},{22,10,0},{22,8,0},{20,12,0},{20,10,0},{20,8,0},{17,12,0},{17,11,0},{16,10,0},{16,8,0},{15,6,0},{15,4,0},{0,0,0} };
static const Fx f_burst[] = { {40,14,1},{46,12,1},{34,9,1},{26,6,1},{20,3,1},{0,0,0} };
static const Fx *const fxs[] = { f_click, f_fall, f_splat, f_save, f_no, f_spray, f_win, f_lose, f_burst };
static const Fx *volatile fx;

void sfx(s16 n) { fx = fxs[n]; }
void music(const Song *s) { cur = 0; pos = 0; cnt = 0; vo[0] = vo[1] = vo[2] = 0; cur = s; }
void music_toggle(void) { mute = !mute; }

void sound_vbl(void)
{
    static const u8 top[3] = { 11, 11, 7 }, low[3] = { 5, 4, 0 };
    const Song *s = cur;
    const Fx *f;
    s16 i;
    if (s) {
        if (!cnt) {
            for (i = 0; i < 3; i++) {
                u8 n = s->trk[i][pos];
                if (n == 254) vo[i] = 0;
                else if (n != 255) { nt[i] = n; vo[i] = top[i]; }
            }
            if (++pos >= s->len) pos = 0;
            cnt = s->speed;
        } else if (vo[0] | vo[1] | vo[2])
            for (i = 0; i < 3; i++) if (vo[i] > low[i] && (cnt & 1)) vo[i]--;
        cnt--;
    }
    for (i = 0; i < 3; i++) plat_voice(i, nt[i], mute || !s ? 0 : vo[i]);
    f = fx;
    if (f) {
        plat_sfx(f->note, f->vol, f->noise);
        if (!f->vol) fx = 0; else if (fx == f) fx = f + 1;
    }
}
