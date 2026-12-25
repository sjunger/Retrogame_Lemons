/* Erzeugt von tools/gen.py - nicht von Hand ändern */
#ifndef DATA_H
#define DATA_H
#include "types.h"
/* 255 = halten, 254 = Pause */
typedef struct { u8 speed; u8 len; const u8 *trk[3]; } Song;
/* [ = Ä, ] = Ö, _ = Ü */
extern const u8 font[64][8];
enum {F_WALK0,F_WALK1,F_WALK2,F_WALK3,F_FALL0,F_FALL1,F_CLIMB0,F_CLIMB1,F_ACID0,F_ACID1,F_PEEL0,F_PEEL1,F_TURN0,F_TURN1,F_SPLAT0,F_SPLAT1,F_SPLAT2,F_ROOT,F_COUNT};
/* Zeile = Maske + 4 Ebenen */
extern const u16 lemon_gfx[2][F_COUNT][60];
#define LEAF_H 7
extern const u16 gfx_leaf[35];
#define SPRAY0_H 7
extern const u16 gfx_spray0[35];
#define SPRAY1_H 7
extern const u16 gfx_spray1[35];
#define VINE_H 8
extern const u16 gfx_vine[40];
#define VTOP_H 4
extern const u16 gfx_vtop[20];
#define JUGL_H 22
extern const u16 gfx_jugl[110];
#define JUGR_H 22
extern const u16 gfx_jugr[110];
#define CRATEL_H 12
extern const u16 gfx_cratel[60];
#define CRATER_H 12
extern const u16 gfx_crater[60];
extern const u16 gfx_icon[9][60];
extern const u16 tile_earth[16][4];
extern const u16 tile_hard[16][4];
extern const u16 tile_grate[16][4];
#define NOTES 49
extern const u16 per_st[NOTES], per_ami[NOTES];
extern const Song song_title;
extern const Song song_game;
#endif
