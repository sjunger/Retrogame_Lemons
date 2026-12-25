#ifndef GAME_H
#define GAME_H
#include "plat.h"
#include "data.h"

#define LEVELS 20
#define MAXLEM 24

enum { SK_LEAF, SK_PEEL, SK_VINE, SK_TURN, SK_ACID, SK_SPRAY, SKILLS };
enum { OP_END, OP_EARTH, OP_HARD, OP_CLEAR, OP_ELLIPSE, OP_UP, OP_DOWN, OP_GRATE, OP_WATER };

typedef struct {
    const char *name[2], *hint[2];   /* deutsch, englisch */
    u8 count, need, rate;       /* rate: Ticks zwischen zwei Zitronen */
    u16 secs;
    s16 inx, iny, outx, outy;   /* outy = Bodenhöhe am Krug */
    u8 skill[SKILLS];
    u8 theme;
    const s16 *shape;           /* op,x,y,w,h ... OP_END */
} Level;

enum { ST_WAIT, ST_WALK, ST_FALL, ST_GLIDE, ST_CLIMB, ST_HOP, ST_PEEL, ST_ACID, ST_SPRAY,
       ST_TURN, ST_VINE, ST_SPLAT, ST_EXIT, ST_GONE, ST_BURST };
#define PR_LEAF 1
#define PR_PEEL 2
#define PR_SPRAY 4

typedef struct {
    s16 x, y;                   /* y = Bodenzeile unter den Füßen */
    s16 fall, aux;
    s8 dir;
    u8 st, t, prep;
    u8 landl, landr, ready;     /* Ranke: Absprungweite nach links/rechts */
} Lemon;

extern s16 lang;                /* 0 deutsch, 1 englisch */
#define T(de, en) (lang ? (en) : (de))
extern const Level levels[LEVELS];
extern const u16 palettes[3][16];
extern Lemon lem[MAXLEM];
extern const Level *lev;
extern s16 g_spawned, g_saved, g_lost, g_alive, g_ticks, g_secs, g_waterline;
extern u8 g_left[SKILLS];

/* terrain.c */
extern u16 m_solid[PLAYH][20], m_hard[PLAYH][20], m_peel[PLAYH][20], m_grate[PLAYH][20], m_hill[PLAYH][20];
s16 solid(s16 x, s16 y);
s16 hard(s16 x, s16 y);
s16 deadly(s16 x, s16 y);
void terrain_build(const Level *l);
void terrain_clear(s16 x0, s16 x1, s16 y0, s16 y1);
void terrain_peel(s16 x0, s16 x1, s16 y);
void compose(s16 w0, s16 w1, s16 y0, s16 y1);

/* logic.c */
void logic_start(const Level *l);
void logic_tick(void);
s16 logic_assign(s16 skill, s16 i);   /* 1 = angenommen */
s16 logic_done(void);
s16 logic_leftover(s16 i);            /* 1 = steht am Levelende noch herum */
void logic_burst(s16 i);

/* gfx.c */
void mark(s16 w0, s16 w1, s16 y0, s16 y1);      /* Hintergrund geändert */
void mark_all(void);
void sprite(const u16 *img, s16 x, s16 y, s16 h);
void sprite_on(u16 *dst, const u16 *img, s16 x, s16 y, s16 h);
void rect(s16 x, s16 y, s16 w, s16 h, s16 col); /* in den Hintergrund */
void text(s16 cx, s16 y, const char *s, s16 col);
void text_mid(s16 y, const char *s, s16 col);
void big_char(s16 x, s16 y, s16 sc, char ch, s16 col);
void frame_begin(void);
void frame_end(s16 vbls);
extern s16 cur_buf;

/* sound.c */
enum { FX_CLICK, FX_FALL, FX_SPLAT, FX_SAVE, FX_NO, FX_SPRAY, FX_WIN, FX_LOSE, FX_BURST };
void sfx(s16 n);
void music(const Song *s);
void music_toggle(void);

#ifdef AUTOPLAY
enum { DO_FREE = 10 };          /* Lösungsschritt: den Wender loslassen, sobald eine Zitrone am Ort ist */
typedef struct { s16 skill, x, dir, y0, y1; } Step;
extern const Step *const solutions[LEVELS];
void auto_start(s16 n);
void auto_tick(void);
extern s16 auto_skip;
#endif
#endif
