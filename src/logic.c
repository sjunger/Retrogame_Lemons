/* Spielregeln. Ein Tick = ein Schritt aller Zitronen. */
#include "game.h"

#define FALL_MAX 60     /* tiefer Fall = Matsch */
#define STEP_UP 6
#define STEP_DOWN 4
#define HEAD 8
#define PEEL_LEN 48
#define VINE_MAX 56
#define TICKS_PER_SEC 17

Lemon lem[MAXLEM];
const Level *lev;
s16 g_spawned, g_saved, g_lost, g_alive, g_ticks, g_secs;
u8 g_left[SKILLS];
static s16 spawn_in;
static u8 special[MAXLEM];      /* Nummern der Wender und Ranken */
static s16 nspecial;

void logic_start(const Level *l)
{
    s16 i;
    lev = l;
    for (i = 0; i < MAXLEM; i++) lem[i].st = ST_WAIT;
    for (i = 0; i < SKILLS; i++) g_left[i] = l->skill[i];
    g_spawned = g_saved = g_lost = g_alive = 0;
    g_ticks = 0; g_secs = l->secs; spawn_in = 25;
    terrain_build(l);
}

static void lose(Lemon *l, s16 splat)
{
    g_lost++; g_alive--;
    l->st = splat ? ST_SPLAT : ST_GONE; l->t = 0;
    sfx(FX_SPLAT);
}
static void start_fall(Lemon *l) { l->st = ST_FALL; l->fall = 0; l->t = 0; }
static void start_walk(Lemon *l) { l->st = ST_WALK; l->t = 0; }

static void walk(Lemon *l)
{
    s16 nx, y = l->y, i, d;
    for (i = 0; i < nspecial; i++) {
        Lemon *o = &lem[special[i]];
        s16 dx = o->x - l->x, dy = o->y - y;
        if (l->dir < 0) dx = -dx;
        if (o->st == ST_TURN) {
            if (dx > 0 && dx <= 6 && dy > -8 && dy < 8) { l->dir = -l->dir; return; }
        } else if (o->ready && dx >= -1 && dx <= 1 && dy >= -3 && dy <= 3 && (l->dir > 0 ? o->landr : o->landl)) {
            l->x = o->x; l->st = ST_CLIMB; l->t = 0;
            l->fall = o->y - o->aux;                       /* Zielhöhe */
            l->aux = l->dir > 0 ? o->landr : o->landl;     /* Absprungweite */
            return;
        }
    }
    if (!solid(l->x, y) && !solid(l->x, y + 1)) { start_fall(l); return; }
    nx = l->x + l->dir;
    if (solid(nx, y - 1)) {
        for (d = 1; d <= STEP_UP; d++) if (!solid(nx, y - 1 - d)) break;
        if (d > STEP_UP || solid(nx, y - d - HEAD)) goto wall;
        l->x = nx; l->y = y - d;
        return;
    }
    if (solid(nx, y - HEAD)) goto wall;
    for (d = 0; d <= STEP_DOWN; d++) if (solid(nx, y + d)) { l->x = nx; l->y = y + d; return; }
    if (l->prep & PR_PEEL) { l->prep &= ~PR_PEEL; l->st = ST_PEEL; l->t = 0; l->aux = 0; return; }
    l->x = nx;
    start_fall(l);
    return;
wall:
    if (l->prep & PR_SPRAY) {
        l->prep &= ~PR_SPRAY;
        if (!hard(nx, y - 1) && !hard(nx, y - HEAD)) { l->st = ST_SPRAY; l->t = 0; return; }
    }
    l->dir = -l->dir;
}

static void fall(Lemon *l)
{
    s16 i;
    for (i = 0; i < 3; i++) {
        if (solid(l->x, l->y)) {
            if (l->fall > FALL_MAX) lose(l, 1); else start_walk(l);
            return;
        }
        l->y++; l->fall++;
    }
    if (l->fall > 9 && (l->prep & PR_LEAF)) { l->st = ST_GLIDE; l->t = 0; }
}

static void glide(Lemon *l)
{
    if (solid(l->x, l->y)) { start_walk(l); return; }
    l->y++;
    if (solid(l->x + l->dir, l->y - 2) || solid(l->x + l->dir, l->y - HEAD)) l->dir = -l->dir;
    else l->x += l->dir;
}

static void peel(Lemon *l)
{
    s16 a = l->x + l->dir, b = a + l->dir;
    if (l->t & 1) return;
    if (l->aux >= PEEL_LEN || solid(a, l->y - 1) || solid(a, l->y)) { start_walk(l); return; }
    terrain_peel(l->dir > 0 ? a : b, l->dir > 0 ? b : a, l->y);
    l->x = b; l->aux += 2;
}

static void acid(Lemon *l)
{
    s16 x, any = 0;
    if (l->t & 1) return;
    for (x = l->x - 4; x <= l->x + 4; x++) {
        if (hard(x, l->y)) { start_walk(l); return; }
        any |= solid(x, l->y);
    }
    if (!any) { start_fall(l); return; }
    terrain_clear(l->x - 4, l->x + 4, l->y, l->y);
    l->y++;
    if (l->y >= PLAYH) lose(l, 0);
}

static void spray(Lemon *l)
{
    s16 d = l->dir, k, any = 0, a, b;
    if (!(l->t & 7)) sfx(FX_SPRAY);
    if (l->t & 1) return;
    if (!solid(l->x, l->y)) { start_fall(l); return; }
    for (k = 1; k <= 6; k++) any |= solid(l->x + d * k, l->y - 2) | solid(l->x + d * k, l->y - HEAD);
    if (!any) { start_walk(l); return; }
    for (k = 1; k < 11; k++) if (hard(l->x + d * 4, l->y - k)) { l->dir = -d; start_walk(l); return; }
    a = l->x + d; b = l->x + d * 4;
    terrain_clear(d > 0 ? a : b, d > 0 ? b : a, l->y - 11, l->y - 1);
    l->x += d;
}

static s16 landing(Lemon *l, s16 d, s16 y)
{
    s16 k;
    for (k = 2; k <= 10; k++) {
        s16 x = l->x + d * k;
        if (x < 4 || x > SCRW - 5) return 0;
        if (solid(x, y - 1)) return 0;
        if (solid(x, y) && !solid(x, y - HEAD)) return k + 2;
    }
    return 0;
}
static void vine(Lemon *l)
{
    if (l->ready) return;
    l->aux++;
    if (l->aux > 10) {
        l->landl = landing(l, -1, l->y - l->aux);
        l->landr = landing(l, 1, l->y - l->aux);
    }
    if (l->landl || l->landr || l->aux >= VINE_MAX || solid(l->x, l->y - l->aux - 1)) l->ready = 1;
}

void logic_tick(void)
{
    s16 i;
    Lemon *l;
    if (++g_ticks % TICKS_PER_SEC == 0 && g_secs) g_secs--;
    if (g_spawned < lev->count && --spawn_in <= 0) {
        spawn_in = lev->rate;
        l = &lem[g_spawned++];
        l->x = lev->inx; l->y = lev->iny + 14; l->dir = 1; l->prep = 0;
        g_alive++;
        start_fall(l);
        sfx(FX_FALL);
    }
    nspecial = 0;
    for (i = 0; i < g_spawned; i++) if (lem[i].st == ST_TURN || lem[i].st == ST_VINE) special[nspecial++] = i;
    for (i = 0, l = lem; i < g_spawned; i++, l++) {
        s16 dx;
        l->t++;
        switch (l->st) {
        case ST_WALK:
            walk(l);
            dx = l->x - lev->outx;
            if (l->st == ST_WALK && dx >= -2 && dx <= 2 && l->y >= lev->outy - 3 && l->y <= lev->outy + 3) {
                l->st = ST_EXIT; l->t = 0;
            }
            break;
        case ST_FALL: fall(l); break;
        case ST_GLIDE: glide(l); break;
        case ST_CLIMB: if (--l->y <= l->fall) { l->y = l->fall; l->st = ST_HOP; } break;
        case ST_HOP: l->x += l->dir; if (--l->aux <= 0) start_walk(l); break;
        case ST_PEEL: peel(l); break;
        case ST_ACID: acid(l); break;
        case ST_SPRAY: spray(l); break;
        case ST_TURN: if (!solid(l->x, l->y)) start_fall(l); break;
        case ST_VINE: vine(l); break;
        case ST_SPLAT: if (l->t > 14) l->st = ST_GONE; break;
        case ST_EXIT: if (l->t >= 12) { l->st = ST_GONE; g_saved++; g_alive--; sfx(FX_SAVE); } break;
        }
        if (l->st >= ST_WALK && l->st < ST_SPLAT && l->st != ST_VINE) {
            if (l->y >= PLAYH + 12) lose(l, 0);
            else if (deadly(l->x, l->y)) lose(l, l->y < g_waterline);
        }
    }
}

s16 logic_assign(s16 k, s16 i)
{
    Lemon *l = &lem[i];
    s16 p;
    if (l->st < ST_WALK || l->st >= ST_VINE) return 0;
    if (k == SK_TURN && l->st == ST_TURN) { start_walk(l); return 1; }  /* wieder loslassen */
    if (!g_left[k]) return 0;
    switch (k) {
    case SK_LEAF: case SK_PEEL: case SK_SPRAY:
        p = k == SK_LEAF ? PR_LEAF : k == SK_PEEL ? PR_PEEL : PR_SPRAY;
        if ((l->prep & p) || l->st == ST_TURN) return 0;
        l->prep |= p;
        break;
    case SK_TURN:
        if (l->st != ST_WALK) return 0;
        l->st = ST_TURN; l->t = 0;
        break;
    case SK_ACID:
        if ((l->st != ST_WALK && l->st != ST_TURN) || hard(l->x, l->y)) return 0;
        l->st = ST_ACID; l->t = 1;
        break;
    case SK_VINE:
        if (l->st != ST_WALK || !solid(l->x, l->y)) return 0;
        l->st = ST_VINE; l->t = 0; l->aux = 0; l->ready = l->landl = l->landr = 0;
        g_alive--; g_lost++;
        break;
    }
    g_left[k]--;
    return 1;
}

s16 logic_done(void)
{
    s16 i;
    if (!g_secs) return 1;
    if (g_spawned < lev->count) return 0;
    if (!g_alive) {
        for (i = 0; i < g_spawned; i++) if (lem[i].st == ST_SPLAT) return 0;
        return 1;
    }
    if (g_saved < lev->need) return 0;
    for (i = 0; i < g_spawned; i++)
        if (lem[i].st >= ST_WALK && lem[i].st < ST_GONE && lem[i].st != ST_VINE && lem[i].st != ST_TURN) return 0;
    return 1;
}

/* Was am Levelende noch übrig ist, platzt (Ablauf und Bild in main.c) */
s16 logic_leftover(s16 i)
{
    return i < g_spawned && lem[i].st >= ST_WALK && lem[i].st < ST_SPLAT;
}
void logic_burst(s16 i)
{
    Lemon *l = &lem[i];
    if (l->st == ST_VINE) { if (l->aux < 12) l->aux = 12; }   /* zählt schon als verloren */
    else { g_alive--; g_lost++; l->aux = 12; }                /* aux = Höhe, aus der es spritzt */
    l->st = ST_BURST; l->t = 0; l->prep = 0;
    sfx(FX_BURST);
}
