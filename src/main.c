/* Titel, Levelablauf, Leiste und Bedienung */
#include "game.h"

#define TICK_VBLS 3     /* ein Bild alle 3 Bildwechsel */
#define PANEL_Y 168

static s16 level_no, skill_sel, paused, fast;
static char line[48];
s16 lang;
static const char *const skill_names[2][9] = {
  { "BLATT: GLEITET SCHR[G BEI JEDEM FALL", "SCHALE: BR_CKE AN DER N[CHSTEN KANTE",
    "RANKE: DIENT ANDEREN ALS LEITER", "WENDER: ANDERE KEHREN UM",
    "S[URE: [TZT SICH NACH UNTEN", "SPRITZER: DURCH DIE N[CHSTE WAND",
    "PAUSE", "SCHNELLVORLAUF", "LEVEL BEENDEN" },
  { "LEAF: GLIDES AT A SLANT ON EVERY FALL", "PEEL: A BRIDGE AT THE NEXT EDGE",
    "VINE: A LADDER FOR THE OTHERS", "TURNER: SENDS THE OTHERS BACK",
    "ACID: EATS STRAIGHT DOWN", "SQUIRTER: THROUGH THE NEXT WALL",
    "PAUSE", "FAST FORWARD", "END LEVEL" } };

static char *put_s(char *p, const char *s) { while (*s) *p++ = *s++; return p; }
static char *put_n(char *p, s16 n, s16 digits)
{
    s16 i;
    for (i = digits - 1; i >= 0; i--) { p[i] = '0' + n % 10; n /= 10; }
    return p + digits;
}

static void clear_screen(void) { rect(0, 0, SCRW, SCRH, 0); }

static s16 take_click(void) { s16 c = mouse_l; mouse_l = 0; return c != 0; }
static s16 take_key(void) { s16 k = plat_key; plat_key = 0; if (k == K_MUSIC) music_toggle(); return k; }

static void water_cycle(s16 t, const u16 *pal)
{
    if (t & 7) return;
    if (t & 8) { plat_color(14, pal[14]); plat_color(15, pal[15]); }
    else { plat_color(14, pal[14]); plat_color(15, (pal[14] & 0xeee) / 2 + (pal[15] & 0xeee) / 2); }
}

/* ------------------------------------------------------------ Titel */
static void ellipse(s16 x, s16 y, s16 w, s16 h, s16 col)
{
    s16 i;
    for (i = 0; i < h; i++) {
        s32 v = 2 * i + 1 - h, r = (s32)w * w, t = r - v * v * r / ((s32)h * h), q = 0;
        while ((q + 1) * (q + 1) <= t) q++;
        if (q) rect(x + ((w - q) >> 1), y + i, q, 1, col);
    }
}
static void logo(s16 y)
{
    static const char s[] = "LEM NS";
    s16 i, x = 30;
    for (i = 0; i < 6; i++, x += 44) {
        if (s[i] == ' ') {              /* das O ist eine Zitrone */
            ellipse(x - 3, y + 3, 42, 46, 10);
            ellipse(x - 2, y, 40, 45, 9);
            rect(x + 14, y - 5, 8, 6, 9); rect(x + 14, y + 44, 8, 5, 10);
            ellipse(x + 5, y + 7, 9, 13, 11);
            ellipse(x + 19, y - 13, 22, 10, 6); rect(x + 21, y - 9, 15, 1, 5);
        } else {
            big_char(x + 2, y + 3, 7, s[i], 5);
            big_char(x, y, 7, s[i], 6);
        }
    }
}
static void show_level_no(void)
{
    char *p = put_s(line, "<  LEVEL ");
    p = put_n(p, level_no + 1, 2); p = put_s(p, "  >"); *p = 0;
    rect(0, 96, SCRW, 24, 0);
    text_mid(96, line, 9);
    text_mid(108, levels[level_no].name[lang], 11);
}

static void title_text(void)
{
    rect(0, 80, SCRW, 80, 0); rect(0, 188, SCRW, 8, 0);
    text_mid(80, T("EINE SAFTIGE RETTUNGSAKTION", "A JUICY RESCUE MISSION"), 8);
    show_level_no();
    text_mid(126, T("MAUSKLICK: START", "MOUSE CLICK: START"), 6);
    text_mid(137, T("PFEILTASTEN: LEVEL   M: MUSIK", "ARROW KEYS: LEVEL   M: MUSIC"), 8);
    text_mid(148, T("L: ENGLISH", "L: DEUTSCH"), 9);
    text_mid(188, T("ESC: ENDE", "ESC: QUIT"), 7);
}

static s16 title(void)      /* 0 = beenden */
{
    s16 t = 0, i;
    plat_palette(palettes[0], 0);
    clear_screen();
    logo(24);
    title_text();
    rect(0, 178, SCRW, 2, 6); rect(0, 180, SCRW, 3, 5);
    music(&song_title);
    take_click(); plat_key = 0;
    for (;;) {
        s16 k;
        plat_poll();
        k = take_key();
        if (k == K_ESC) return 0;
        if (k == K_LEFT || k == K_RIGHT) {
            level_no += k == K_LEFT ? LEVELS - 1 : 1;
            if (level_no >= LEVELS) level_no -= LEVELS;
            show_level_no(); sfx(FX_CLICK);
        }
        if (k == K_LANG) { lang = !lang; title_text(); sfx(FX_CLICK); }
        if (take_click()) {
            if (mouse_y >= 146 && mouse_y < 158) { lang = !lang; title_text(); sfx(FX_CLICK); }
            else if (mouse_y >= 92 && mouse_y < 118 && (mouse_x < 140 || mouse_x > 180)) {
                level_no += mouse_x < 140 ? LEVELS - 1 : 1;
                if (level_no >= LEVELS) level_no -= LEVELS;
                show_level_no(); sfx(FX_CLICK);
            } else return 1;
        }
        if (k == K_OK) return 1;
#ifdef AUTOPLAY
        if (t > 60) return 1;
#endif
        frame_begin();
        for (i = 0; i < 9; i++) {
            s16 x = ((t + i * 40) % 360) - 20;
            sprite(lemon_gfx[0][F_WALK0 + (((t >> 1) + i) & 3)], x, 166, 12);
        }
        frame_end(TICK_VBLS);
        if (++t >= 3600) t = 0;
    }
}

/* ------------------------------------------------------------ Tafeln */
static s16 wait_click(void)     /* 0 = ESC */
{
    s16 t = 0;
    take_click(); plat_key = 0;
    for (;;) {
        s16 k;
        plat_poll();
        k = take_key();
        if (k == K_ESC) return 0;
        if (take_click() || k == K_OK) return 1;
        frame_begin();
        for (k = 0; k < 3; k++) sprite(lemon_gfx[k & 1][F_WALK0 + ((t >> 1) & 3)], (k & 1 ? 300 - t % 320 : t % 320) + (k == 2 ? -24 : 0), 176, 12);
        frame_end(TICK_VBLS);
        t++;
#ifdef AUTOPLAY
        if (t > 50) return 1;
#endif
    }
}

static s16 briefing(void)
{
    const Level *l = &levels[level_no];
    char *p;
    plat_palette(palettes[l->theme], l->theme);
    clear_screen();
    p = put_s(line, "LEVEL "); p = put_n(p, level_no + 1, 2); *p = 0;
    text_mid(28, line, 6);
    text_mid(46, l->name[lang], 9);
    p = put_n(line, l->count, 2); p = put_s(p, T(" ZITRONEN", " LEMONS")); *p = 0;
    text_mid(78, line, 11);
    p = put_s(line, T("MINDESTENS ", "AT LEAST ")); p = put_n(p, l->need, 2); p = put_s(p, T(" IN DEN KRUG", " INTO THE JUG")); *p = 0;
    text_mid(92, line, 11);
    p = put_s(line, T("ZEIT ", "TIME ")); p = put_n(p, l->secs / 60, 1); p = put_s(p, ":"); p = put_n(p, l->secs % 60, 2); *p = 0;
    text_mid(106, line, 11);
    text_mid(134, l->hint[lang], 8);
    text_mid(154, T("KLICK ZUM START", "CLICK TO START"), 6);
    rect(0, 188, SCRW, 3, 5);
    return wait_click();
}

static s16 result(s16 won)
{
    char *p;
    s16 pct = (s16)((s32)g_saved * 100 / lev->count);
    clear_screen();
    text_mid(40, won ? T("PROST! LEVEL GESCHAFFT!", "CHEERS! LEVEL COMPLETE!") : T("LEIDER NUR FALLOBST...", "JUST WINDFALL, SADLY..."), won ? 9 : 13);
    p = put_s(line, T("GERETTET: ", "RESCUED: ")); p = put_n(p, g_saved, 2); p = put_s(p, T(" VON ", " OF ")); p = put_n(p, lev->count, 2);
    p = put_s(p, " ("); p = put_n(p, pct, pct == 100 ? 3 : 2); p = put_s(p, "%)"); *p = 0;
    text_mid(76, line, 11);
    p = put_s(line, T("N]TIG WAREN ", "NEEDED: ")); p = put_n(p, lev->need, 2); *p = 0;
    text_mid(92, line, 8);
    text_mid(134, won ? T("KLICK: WEITER", "CLICK: CONTINUE") : T("KLICK: NOCH EIN VERSUCH", "CLICK: TRY AGAIN"), 6);
    rect(0, 188, SCRW, 3, 5);
    sfx(won ? FX_WIN : FX_LOSE);
    return wait_click();
}

static void finale(void)
{
    plat_palette(palettes[0], 0);
    clear_screen();
    logo(24);
    text_mid(92, T("ALLE 20 LEVEL GESCHAFFT!", "ALL 20 LEVELS COMPLETE!"), 9);
    text_mid(112, T("DIE LIMONADE IST GERETTET.", "THE LEMONADE IS SAVED."), 11);
    text_mid(124, T("DANKE F_RS SPIELEN!", "THANKS FOR PLAYING!"), 11);
    text_mid(150, T("KLICK: ZUM TITEL", "CLICK: BACK TO TITLE"), 6);
    rect(0, 188, SCRW, 3, 5);
    music(&song_title);
    wait_click();
}

/* ------------------------------------------------------------ Leiste */
static void button(s16 i)
{
    s16 x = i * 32, on = i < SKILLS ? i == skill_sel : i == 6 ? paused : i == 7 ? fast : 0;
    s16 bg = on ? 5 : 2;
    rect(x, PANEL_Y + 9, 31, 23, bg);
    rect(x, PANEL_Y + 9, 31, 1, on ? 11 : 3);
    if (i < SKILLS) {
        char n[3];
        n[2] = 0; put_n(n, g_left[i], 2);
        if (n[0] == '0') { n[0] = n[1]; n[1] = 0; }
        text(i * 4 + 2, PANEL_Y + 17, n, g_left[i] ? 11 : 8);
    }
    sprite_on(plat_bg, gfx_icon[i], x + (i < SKILLS ? 0 : 7), PANEL_Y + 15, 12);
}
static void panel(void)
{
    s16 i;
    rect(0, PANEL_Y, SCRW, 32, 12);
    for (i = 0; i < 9; i++) button(i);
    sprite_on(plat_bg, lemon_gfx[0][F_TURN0], 296, PANEL_Y + 14, 12);
}
static void status(s16 hover)
{
    char *p;
    if (hover >= 0) {
        s16 n;
        p = put_s(line, skill_names[lang][hover]);
        for (n = p - line; n < 40; n++) *p++ = ' ';
    } else {
        p = put_s(line, T("UNTERWEGS ", "OUT ")); p = put_n(p, g_alive, 2);
        p = put_s(p, T("  IM KRUG ", "  IN THE JUG ")); p = put_n(p, g_saved, 2); p = put_s(p, "/"); p = put_n(p, lev->need, 2);
        p = put_s(p, T("  ZEIT ", "  TIME ")); p = put_n(p, g_secs / 60, 1); p = put_s(p, ":"); p = put_n(p, g_secs % 60, 2);
        while (p < line + 40) *p++ = ' ';
    }
    *p = 0;
    rect(0, PANEL_Y, SCRW, 8, 12);
    text(0, PANEL_Y, line, hover >= 0 ? 9 : 11);
}

/* ------------------------------------------------------------ Spiel */
static const s8 dots[3] = { 6, 11, 15 };

#define BURST_LEN 16
static void draw_burst(const Lemon *l)      /* Saft und Kerne fliegen in alle Richtungen */
{
    static const u16 juice[4][15] = {       /* 3x3 gelb, 2x3 orange, 3x3 weiß, 2x3 grün */
        { 0x380,0x380,0,0,0x380, 0x380,0x380,0,0,0x380, 0x380,0x380,0,0,0x380 },
        { 0x180,0,0x180,0,0x180, 0x180,0,0x180,0,0x180, 0x180,0,0x180,0,0x180 },
        { 0x100,0x100,0x100,0,0x100, 0x380,0x380,0x380,0,0x380, 0x100,0x100,0x100,0,0x100 },
        { 0x180,0,0x180,0x180,0, 0x180,0,0x180,0x180,0, 0x180,0,0x180,0x180,0 } };
    static const s8 vx[8] = { -5, 4, -2, 2, -4, 5, -1, 1 }, vy[8] = { 3, 3, 5, 5, 1, 1, 4, 2 };
    s16 k, t = l->t, vine = l->aux > 12;
    if (t < 3) sprite(lemon_gfx[l->dir < 0][F_SPLAT0], l->x, l->y - 12, 12);
    for (k = 0; k < 8; k++) {
        s16 h = vine ? l->aux * (k + 1) >> 3 : 7;      /* bei Ranken über die ganze Länge */
        s16 x = l->x + (vx[k] * t >> 1), y = l->y - h - vy[k] * t + (t * t * 3 >> 3);
        if (x < 0 || x >= SCRW || y < 0 || y > PLAYH - 3) continue;
        sprite(juice[vine && (k & 1) ? 3 : k % 3], x, y, 3);
    }
}

static void draw_lemons(void)
{
    s16 i;
    const Lemon *l;
    /* Ranken zuerst, damit Kletterer davor sind */
    for (i = 0, l = lem; i < g_spawned; i++, l++) if (l->st == ST_VINE) {
        s16 h = l->aux, y = l->y - 9;
        for (; y - 8 > l->y - h; y -= 8) sprite(gfx_vine, l->x, y - 8, 8);
        if (h > 10) sprite(gfx_vtop, l->x, l->y - h, 4);
        sprite(lemon_gfx[0][F_ROOT], l->x, l->y - 12, 12);
    }
    for (i = 0, l = lem; i < g_spawned; i++, l++) {
        s16 f, t = l->t, y = l->y - 12;
        switch (l->st) {
        case ST_WALK: case ST_HOP: f = F_WALK0 + ((t >> 1) & 3); break;
        case ST_FALL: f = F_FALL0 + ((t >> 1) & 1); break;
        case ST_GLIDE: f = F_FALL1; sprite(gfx_leaf, l->x, y - 6, LEAF_H); break;
        case ST_CLIMB: f = F_CLIMB0 + ((t >> 1) & 1); break;
        case ST_PEEL: f = F_PEEL0 + ((t >> 2) & 1); break;
        case ST_ACID: f = F_ACID0 + ((t >> 1) & 1); break;
        case ST_SPRAY: f = F_WALK2; sprite(t & 2 ? gfx_spray0 : gfx_spray1, l->x + (l->dir > 0 ? 6 : -10), y + 1, SPRAY0_H); break;
        case ST_TURN: f = F_TURN0 + ((t >> 3) & 1); break;
        case ST_SPLAT: f = F_SPLAT0 + (t > 9 ? 2 : t > 4); break;
        case ST_EXIT: f = F_FALL0 + (t & 1); y -= t < 6 ? t * 2 : 22 - t * 2; break;
        case ST_BURST: if (t < BURST_LEN) draw_burst(l); continue;
        default: continue;
        }
        if (l->st == ST_EXIT && t > 9) continue;
        sprite(lemon_gfx[l->dir < 0][f], l->x, y, 12);
        if (l->prep && l->st < ST_SPLAT) {      /* vorgemerkte Fähigkeiten: Punkte über dem Kopf */
            static const u16 m[3] = { 0x1800, 0x0300, 0x0060 };
            u16 row[10];
            s16 k, p;
            for (p = 0; p < 10; p++) row[p] = 0;
            for (k = 0; k < 3; k++) if (l->prep >> k & 1)
                for (p = 0; p < 2; p++) {
                    s16 q;
                    row[p * 5] |= m[k];
                    for (q = 0; q < 4; q++) if (dots[k] >> q & 1) row[p * 5 + 1 + q] |= m[k];
                }
            sprite(row, l->x, y - 3, 2);
        }
    }
}

static s16 pick(void)       /* Zitrone unter dem Zeiger, -1 = keine */
{
    s16 i, best = -1, bd = 1000, mx = mouse_x, my = mouse_y;
    for (i = 0; i < g_spawned; i++) {
        const Lemon *l = &lem[i];
        s16 dx = l->x - mx, dy = l->y - 6 - my, d;
        if (l->st < ST_WALK || l->st >= ST_VINE) continue;
        /* kein Wender mehr im Vorrat: der Klick kann nur noch einen loslassen */
        if (skill_sel == SK_TURN && !g_left[SK_TURN] && l->st != ST_TURN) continue;
        if (dx < 0) dx = -dx;
        if (dy < 0) dy = -dy;
        if (dx > 8 || dy > 9) continue;
        d = dx + dy + (l->prep ? 6 : 0);
        if (l->st == ST_TURN && skill_sel != SK_TURN && skill_sel != SK_ACID) d += 20;
        if (l->st != ST_WALK && l->st != ST_TURN) d += 8;
        if (d < bd) { bd = d; best = i; }
    }
    return best;
}

static void press(s16 b)
{
    s16 o = skill_sel;
    if (b < SKILLS) { skill_sel = b; button(o); }
    else if (b == 6) paused = !paused;
    else if (b == 7) fast = !fast;
    button(b);
    sfx(FX_CLICK);
}

static void draw_scene(void)
{
    frame_begin();
    sprite(gfx_cratel, lev->inx - 9, lev->iny, CRATEL_H);
    sprite(gfx_crater, lev->inx + 7, lev->iny, CRATER_H);
    draw_lemons();
    sprite(gfx_jugl, lev->outx - 8, lev->outy - JUGL_H, JUGL_H);
    sprite(gfx_jugr, lev->outx + 8, lev->outy - JUGR_H, JUGR_H);
    frame_end(TICK_VBLS);
}

static s16 burst_all(void)  /* übrige Zitronen platzen der Reihe nach; Klick überspringt. Ergebnis: Bilder */
{
    s16 i, n = 0, t, end, gap, next = 0;
    for (i = 0; i < g_spawned; i++) n += logic_leftover(i);
    if (!n) return 0;
    gap = n > 6 ? 2 : 5;
    end = 10 + (n - 1) * gap + BURST_LEN;
    take_click(); plat_key = 0;
    for (t = 0; t < end; t++) {
        plat_poll();
        if (take_click() || take_key() == K_ESC) break;
        for (i = 0; i < g_spawned; i++) if (logic_leftover(i) || lem[i].st == ST_BURST) lem[i].t++;
        if (t >= 10 && (t - 10) % gap == 0) {
            while (next < g_spawned && !logic_leftover(next)) next++;
            if (next < g_spawned) { logic_burst(next); status(-1); }
        }
        water_cycle(t, palettes[lev->theme]);
        draw_scene();
    }
    return t;
}

static s16 play(void)       /* 1 geschafft, 0 nicht */
{
    const Level *l = &levels[level_no];
    s16 i, t = 0, quit = 0, hover, old_hover = -2, old_a = -1, old_s = -1, old_t = -1;
#ifdef AUTOPLAY
    u16 v0;
#endif
    paused = fast = 0;
    for (skill_sel = 0; skill_sel < SKILLS - 1 && !l->skill[skill_sel]; skill_sel++) ;
    plat_palette(palettes[l->theme], l->theme);
    logic_start(l);
    compose(0, 19, 0, PLAYH - 1);
    panel();
    mark_all();
    music(&song_game);
    take_click(); plat_key = 0;
#ifdef AUTOPLAY
    auto_start(level_no);
    v0 = plat_vbls;
#endif
    while (!quit) {
        s16 k, runs;
        plat_poll();
        k = take_key();
        if (k >= K_1 && k <= K_6) press(k - K_1);
        else if (k == K_PAUSE) press(6);
        else if (k == K_FAST) press(7);
        else if (k == K_ESC) quit = 1;
        hover = mouse_y >= PANEL_Y + 8 && mouse_x < 288 ? mouse_x >> 5 : -1;
        if (take_click()) {
            if (hover == 8) quit = 1;
            else if (hover >= 0) press(hover);
            else if (mouse_y < PANEL_Y && (i = pick()) >= 0) {
                if (logic_assign(skill_sel, i)) { button(skill_sel); sfx(FX_CLICK); }
                else sfx(FX_NO);
            }
        }
        if (mouse_r) { mouse_r = 0; press(6); }
        if (!paused) {
#ifdef AUTOPLAY
            runs = 1;
#else
            runs = fast ? 4 : 1;
#endif
            while (runs--) {
                logic_tick();
#ifdef AUTOPLAY
                auto_tick();
#endif
                if (logic_done()) { quit = 1; break; }
            }
        }
        if (hover != old_hover || (hover < 0 && (g_alive != old_a || g_saved != old_s || g_secs != old_t))) {
            status(hover);
            old_hover = hover; old_a = g_alive; old_s = g_saved; old_t = g_secs;
        }
        water_cycle(t++, palettes[l->theme]);
        draw_scene();
    }
    music(0);
#ifdef AUTOPLAY
    {
        /* Level, gerettet, Bildwechsel je Bild mal 100 */
        char *p = put_s(line, "TEST LEVEL ");
        p = put_n(p, level_no + 1, 2); p = put_s(p, " GERETTET "); p = put_n(p, g_saved, 2);
        p = put_s(p, g_saved >= l->need ? " OK VBL " : " FEHLER VBL ");
        p = put_n(p, (s16)((u32)(u16)(plat_vbls - v0) * 100 / t), 4); p = put_s(p, "\r\n"); *p = 0;
        plat_log(line);
        v0 = plat_vbls;
        t = burst_all();
        p = put_s(line, "PLATZEN BILDER "); p = put_n(p, t, 3); p = put_s(p, " VBL ");
        p = put_n(p, t ? (s16)((u32)(u16)(plat_vbls - v0) * 100 / t) : 0, 4); p = put_s(p, "\r\n"); *p = 0;
        plat_log(line);
    }
#else
    burst_all();
#endif
    return g_saved >= l->need;
}

void game_main(void)
{
#ifdef STARTLANG
    lang = STARTLANG;
#endif
#ifdef STARTLEVEL
    level_no = STARTLEVEL;
#endif
    while (title()) {
        for (;;) {
            s16 won;
            if (!briefing()) break;
            won = play();
            if (!result(won)) { level_no = won && level_no < LEVELS - 1 ? level_no + 1 : level_no; break; }
            if (won && ++level_no >= LEVELS) { level_no = 0; finale(); break; }
        }
    }
}
