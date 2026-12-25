/* Testprogramm für den Mac: prüft die Level und schreibt Bilder.
   host pruefen | host bild LEVEL TICKS DATEI | host titel DATEI */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/game.h"
u16 *plat_buf[BUFS], *plat_bg;
volatile s16 mouse_x = 160, mouse_y = 80;
volatile u8 mouse_l, mouse_r, plat_key;
volatile u16 plat_vbls;
static u16 pal[16];
static int shown, stop_after = -1; static const char *out;
static void ppm(u16 *b)
{
    FILE *f = fopen(out, "wb");
    fprintf(f, "P6 320 200 255\n");
    for (int y = 0; y < 200; y++) for (int x = 0; x < 320; x++) {
        int c = 0;
        for (int p = 0; p < 4; p++) c |= (b[y * ROWW + (x >> 4) * WSTEP + p * PSTEP] >> (15 - (x & 15)) & 1) << p;
        fputc((pal[c] >> 8) * 17, f); fputc((pal[c] >> 4 & 15) * 17, f); fputc((pal[c] & 15) * 17, f);
    }
    fclose(f);
}
void plat_show(s16 b, s16 v) { (void)v; if (++shown == stop_after) { ppm(plat_buf[b]); exit(0); } }
void plat_palette(const u16 *p, s16 t) { (void)t; memcpy(pal, p, 32); }
void plat_color(s16 i, u16 c) { pal[i] = c; }
void plat_poll(void) {}
void plat_log(const char *s) { (void)s; }
void plat_voice(s16 a, s16 b, s16 c) { (void)a; (void)b; (void)c; }
void plat_sfx(s16 a, s16 b, s16 c) { (void)a; (void)b; (void)c; }
int host_level, host_lang;
static int run(int n, int use, int verbose)
{
    logic_start(&levels[n]); auto_start(n);
    for (int t = 0; t < 8000 && !logic_done(); t++) {
        u8 o[MAXLEM]; for (int i = 0; i < MAXLEM; i++) o[i] = lem[i].st;
        logic_tick(); if (use) auto_tick();
        if (verbose) for (int i = 0; i < g_spawned; i++) if (o[i] != lem[i].st) printf("t%d z%d %d->%d x%d y%d dir%d\n", t, i, o[i], lem[i].st, lem[i].x, lem[i].y, lem[i].dir);
        for (int i = 0; i < g_spawned; i++) if (lem[i].st > 0 && lem[i].st < ST_GONE && (lem[i].x < 0 || lem[i].x >= 320 || lem[i].y > 185)) { printf("AUSSERHALB\n"); return -1; }
    }
    return g_saved;
}
int main(int c, char **v)
{
    for (int i = 0; i < BUFS; i++) plat_buf[i] = calloc(32000, 1);
    plat_bg = calloc(32000, 1);
    if (c > 1 && !strcmp(v[1], "pruefen")) {
        int bad = 0;
        for (int n = 0; n < LEVELS; n++) for (int k = 0; k < 2; k++)
            if (strlen(levels[n].name[k]) > 40 || strlen(levels[n].hint[k]) > 40) { printf("Text zu lang: Level %d\n", n + 1); bad = 1; }
        for (int n = 0; n < LEVELS; n++) {
            int idle = run(n, 0, 0), s = run(n, 1, 0), ok = s >= levels[n].need && idle < levels[n].need;
            printf("Level %2d: ohne Hilfe %2d, mit Loesung %2d von %2d (noetig %2d), Restzeit %3d s  %s\n", n + 1, idle, s, levels[n].count, levels[n].need, g_secs, ok ? "OK" : "FEHLER");
            bad |= !ok;
            if (n >= 10) for (int k = 0; solutions[n][k].skill >= 0; k++) {   /* schwere Level: kein Schritt entbehrlich */
                if (solutions[n][k].skill == SK_LEAF) continue;             /* ein Blatt rettet nur seinen Träger */
                auto_skip = k; s = run(n, 1, 0); auto_skip = -1;
                if (s >= levels[n].need) { printf("  Schritt %d entbehrlich (%d gerettet)\n", k + 1, s); bad = 1; }
            }
        }
        return bad;
    }
    if (c > 2 && !strcmp(v[1], "lauf")) { printf("%d gerettet\n", run(atoi(v[2]) - 1, 1, 1)); return 0; }
    host_lang = getenv("EN") != 0;
    if (c > 4) { /* bild: Titel 62 + Tafel 51 Bilder überspringen */
        host_level = atoi(v[2]) - 1; stop_after = 62 + 51 + atoi(v[3]); out = v[4];
    } else { stop_after = 20; out = v[2]; }
    game_main();
    return 1;
}
