/* Die Level; ab 11 mit knappen Vorräten. Spielfläche 320x168. Fallgrenze 60, Schale 48 lang, Ranke bis 56 hoch. */
#include "game.h"

#define R OP_EARTH,
#define H OP_HARD,
#define C OP_CLEAR,
#define E OP_ELLIPSE,
#define U OP_UP,
#define D OP_DOWN,
#define G OP_GRATE,
#define W(y) OP_WATER, 0, y, 0, 0,

/*                 Farben: Himmel Hügel Erde3 Laub2 Stein2 gelb2 weiß schwarz rot Wasser2 */
const u16 palettes[3][16] = {
 { 0x013, 0x135, 0x421, 0x853, 0xb75, 0x283, 0x6c3, 0x556, 0x99b, 0xfe2, 0xda0, 0xfff, 0x112, 0xe43, 0x26c, 0x59f }, /* Obstgarten */
 { 0x102, 0x325, 0x313, 0x735, 0xa58, 0x276, 0x5cb, 0x555, 0x99a, 0xfe2, 0xda0, 0xfff, 0x112, 0xe43, 0x74a, 0xb7e }, /* Marmeladenkeller */
 { 0x023, 0x145, 0x234, 0x578, 0x8bc, 0x9ac, 0xdef, 0x446, 0x88a, 0xfe2, 0xda0, 0xfff, 0x112, 0xe43, 0x06a, 0x3ad }, /* Eisfach */
};

static const s16 lv1[] = {
 H 0,0,8,168, H 312,0,8,168,
 R 8,62,212,14, H 220,30,8,46, E 60,68,60,20, E 150,66,50,18,
 R 8,112,304,56, U 230,100,40,12, R 270,100,42,12, OP_END };
static const s16 lv2[] = {
 W(154) H 0,0,8,168, H 312,0,8,168,
 R 8,44,102,16, E 20,50,70,26,
 R 8,140,82,28, R 188,140,124,28, E 182,142,30,20, OP_END };
static const s16 lv3[] = {
 W(150) H 0,0,8,168, H 312,0,8,168,
 R 8,100,82,68, E 40,92,40,20, R 130,100,60,68, R 230,100,82,68, OP_END };
static const s16 lv4[] = {
 H 0,0,8,168, H 312,0,8,168,
 R 8,130,304,38, R 100,60,24,70, E 92,52,40,24, R 180,74,44,56, E 176,64,52,24, OP_END };
static const s16 lv5[] = {
 W(158) H 0,0,8,168, H 312,0,8,168,
 R 8,144,140,24, R 148,98,70,70, R 218,54,94,114, E 150,96,40,10, OP_END };
static const s16 lv6[] = {
 W(154)
 R 80,66,160,14, E 100,72,120,14,
 R 100,116,120,16, H 100,132,120,8, H 100,96,8,20, H 212,96,8,20, OP_END };
static const s16 lv7[] = {
 W(152) H 0,0,8,168, H 312,0,8,168,
 R 8,134,102,34, R 110,88,52,80, E 106,86,40,12, R 206,88,106,80, U 250,76,30,12, R 280,76,32,12, OP_END };
static const s16 lv8[] = {
 H 0,0,8,168, H 312,0,8,168,
 R 8,40,130,14, H 8,54,130,4, R 90,0,20,40, R 138,40,8,18,
 R 8,140,304,28, G 146,136,76,4, R 252,70,20,70, E 246,62,32,18, OP_END };
static const s16 lv9[] = {
 W(158) H 0,0,8,168, H 312,0,8,168,
 R 8,56,200,12, H 8,68,70,6, H 110,68,98,6, E 130,48,40,16,
 R 8,112,230,12, H 60,124,178,6, R 238,86,74,44, H 238,130,74,6,
 R 8,146,50,22, OP_END };
static const s16 lv10[] = {
 W(156) H 0,0,8,168, H 312,0,8,168,
 R 8,46,92,12, R 60,0,16,46, H 8,58,70,5,
 R 8,102,96,14, H 8,116,96,6, R 148,102,56,66, R 204,58,108,110, E 226,48,30,20, OP_END };
/* 11: Stein unter der Erde, nur je ein Fenster zum Ätzen, dazu zwei Lücken */
static const s16 lv11[] = {
 W(158) H 0,0,8,168, H 312,0,8,168,
 R 8,34,304,8, H 8,42,222,4, H 262,42,50,4, R 230,42,32,4,
 R 8,90,122,8, R 166,90,146,8, H 8,98,48,4, H 88,98,42,4, R 56,98,32,4, H 166,98,146,4,
 R 8,146,118,22, R 170,146,142,22, OP_END };
/* 12: rechts Wasser, links Lücke und Stufe */
static const s16 lv12[] = {
 W(152) H 0,0,8,168,
 R 8,62,52,106, R 60,110,50,58, R 148,110,86,58, OP_END };
/* 13: Segelflug auf die Insel, Wand, zweiter Flug, Stufe */
static const s16 lv13[] = {
 W(156) H 0,0,8,168, H 312,0,8,168,
 R 8,30,62,12, H 8,42,62,4,
 R 126,110,74,18, R 160,70,16,40, E 154,62,28,16, H 126,128,74,4,
 R 214,146,50,22, R 264,106,48,62, OP_END };
/* 14: nur ein schmaler Fleck zwischen den Reiben ist sicher */
static const s16 lv14[] = {
 W(156) H 0,0,8,168, H 312,0,8,168,
 R 8,40,304,10,
 H 8,99,128,5, H 192,99,120,5, G 8,95,128,4, G 192,95,120,4, R 144,95,40,9,
 H 136,85,8,19, H 184,85,8,19,
 R 8,146,242,22, R 84,104,20,42, OP_END };
/* 15: alles zusammen */
static const s16 lv15[] = {
 W(156) H 0,0,8,168,
 R 8,96,102,72, R 60,40,14,56, E 54,32,26,16, H 60,0,14,40,
 R 150,96,40,72, H 190,60,10,108, R 190,50,102,10,
 R 200,104,32,64, R 256,104,36,64, OP_END };

/* 16: der tiefe Fall braucht ein Netz: die Schale vom unteren Sims aus */
static const s16 lv16[] = {
 H 0,0,8,168, H 312,0,8,168,
 R 8,30,112,8, H 8,38,112,4, H 138,0,8,36,
 R 156,86,156,10, H 156,96,156,4,
 R 8,144,304,24, OP_END };
/* 17: Ranken, die auf Schalen wachsen */
static const s16 lv17[] = {
 W(150) H 0,0,8,168, H 312,0,8,168,
 R 8,120,92,48, R 148,66,88,102, R 190,30,18,36, R 276,24,36,144, OP_END };
/* 18: im Turm liegt eine Kammer auf einer Steinplatte, sie halbiert den Fall.
   Breite 43 und Abstand 30 sind so gewählt, dass die Zitronen einzeln an der Wasserkante ankommen. */
static const s16 lv18[] = {
 W(160) H 0,0,8,168, H 312,0,8,168,
 R 120,40,90,110, C 161,52,43,40, H 156,92,54,5, R 96,150,216,18, G 210,146,102,4,
 R 8,150,44,18, R 8,104,24,46, OP_END };
/* 19: in Schleifen nach oben */
static const s16 lv19[] = {
 H 0,0,8,168, H 312,0,8,168,
 R 8,150,304,18, G 216,146,96,4,
 R 60,100,110,10, R 210,100,102,10,
 R 170,52,80,10, R 40,52,90,10, R 90,16,14,36, OP_END };
/* 20: Netz, Wand, Fenster, Brücke, Ranke. Dünnes Fenster und Abstand 24 sind so gewählt,
   dass die Zitronen (fast) immer einzeln an der Wasserkante ankommen. */
static const s16 lv20[] = {
 W(158) H 0,0,8,168, H 312,0,8,168,
 R 8,30,62,8, H 8,38,62,4, H 90,0,8,34, H 8,72,52,16,
 R 106,86,206,8, H 106,94,124,4, C 230,90,32,4, H 262,94,50,4, R 160,36,16,50,
 R 206,140,106,28, R 8,116,152,52, OP_END };

const Level levels[LEVELS] = {
 { { "FRISCH GEPFL_CKT", "FRESHLY PICKED" },
   { "DIE S[URE FRISST SICH NACH UNTEN.", "ACID EATS ITS WAY DOWN." },
   10, 6, 28, 150, 50, 20, 292, 100, { 0, 0, 0, 0, 3, 0 }, 0, lv1 },
 { { "BLATT IM WIND", "LEAF ON THE WIND" },
   { "EIN BLATT L[SST SCHR[G GLEITEN.", "A LEAF LETS A LEMON GLIDE AT A SLANT." },
   10, 7, 30, 150, 40, 4, 280, 140, { 9, 0, 0, 0, 0, 0 }, 0, lv2 },
 { { "SCHALENWEG", "PEEL STREET" },
   { "SCHALEN WARTEN AUF DIE N[CHSTE KANTE.", "PEELS WAIT FOR THE NEXT EDGE." },
   12, 9, 26, 150, 30, 50, 286, 100, { 0, 3, 0, 0, 0, 0 }, 0, lv3 },
 { { "SAUER MACHT LUSTIG", "SOUR POWER" },
   { "DER SPRITZER WARTET AUF EINE WAND.", "THE SQUIRTER WAITS FOR A WALL." },
   12, 10, 26, 180, 36, 90, 280, 130, { 0, 0, 0, 0, 0, 3 }, 1, lv4 },
 { { "HOCH HINAUS", "ONWARD AND UPWARD" },
   { "PFLANZE EINE RANKE DICHT VOR DIE STUFE.", "PLANT A VINE RIGHT BEFORE THE STEP." },
   12, 8, 26, 180, 30, 100, 286, 54, { 0, 0, 4, 0, 0, 0 }, 0, lv5 },
 { { "HIER GEHT'S NICHT WEITER", "NO WAY THROUGH" },
   { "WENDER SCHICKEN ANDERE ZUR_CK.", "TURNERS SEND THE OTHERS BACK." },
   14, 10, 30, 180, 160, 22, 122, 116, { 0, 0, 0, 3, 2, 0 }, 1, lv6 },
 { { "RANKE TRIFFT SCHALE", "VINE MEETS PEEL" },
   { "ERST KLETTERN, DANN BR_CKEN BAUEN.", "CLIMB FIRST, THEN BUILD A BRIDGE." },
   14, 10, 26, 210, 36, 90, 296, 76, { 0, 2, 2, 1, 0, 0 }, 2, lv7 },
 { { "VORSICHT, REIBE!", "MIND THE GRATER!" },
   { "ZITRONENABRIEB IST KEIN SPIELZIEL.", "LEMON ZEST IS NOT THE GOAL." },
   10, 7, 32, 210, 40, 2, 294, 140, { 9, 0, 0, 0, 0, 3 }, 1, lv8 },
 { { "ETAGENWOHNUNG", "SPLIT-LEVEL LIVING" },
   { "STEIN IST SEHR S[UREFEST.", "STONE IS HIGHLY ACID-PROOF." },
   16, 11, 28, 240, 30, 20, 286, 86, { 0, 0, 2, 2, 2, 1 }, 2, lv9 },
 { { "DIE LETZTE LIMONADE", "THE LAST LEMONADE" },
   { "ALLES, WAS DU GELERNT HAST.", "USE EVERYTHING YOU HAVE LEARNED." },
   20, 13, 26, 300, 30, 6, 292, 58, { 2, 2, 2, 2, 2, 2 }, 2, lv10 },
 { { "ZWEI FENSTER NACH UNTEN", "TWO WINDOWS DOWN" },
   { "NICHT _BERALL IST DER BODEN WEICH.", "THE GROUND IS NOT SOFT EVERYWHERE." },
   12, 10, 34, 180, 40, 6, 288, 146, { 0, 2, 0, 0, 2, 0 }, 0, lv11 },
 { { "EINER F_R ALLE", "ONE FOR ALL" },
   { "ZWEI BLEIBEN ZUR_CK. NUR ZWEI!", "TWO STAY BEHIND. ONLY TWO!" },
   12, 10, 30, 150, 170, 80, 22, 62, { 0, 1, 1, 1, 0, 0 }, 1, lv12 },
 { { "LUFTPOST", "AIR MAIL" },
   { "WER ZUERST FLIEGT, MUSS SPRITZEN.", "FIRST TO FLY, FIRST TO SQUIRT." },
   10, 7, 56, 180, 30, 0, 294, 106, { 10, 0, 1, 0, 0, 1 }, 2, lv13 },
 { { "NADEL]HR", "EYE OF THE NEEDLE" },
   { "ZIELE GENAU ZWISCHEN DIE REIBEN.", "AIM RIGHT BETWEEN THE GRATERS." },
   14, 12, 30, 180, 40, 10, 24, 146, { 0, 0, 0, 1, 2, 1 }, 1, lv14 },
 { { "MEISTERPRESSE", "MASTER SQUEEZER" },
   { "JEDER HANDGRIFF MUSS SITZEN.", "EVERY SINGLE MOVE COUNTS." },
   18, 13, 30, 240, 24, 60, 212, 104, { 0, 2, 1, 2, 1, 1 }, 2, lv15 },
 { { "NETZ MIT GESCHMACK", "A TASTY SAFETY NET" },
   { "WENDER: ZWEITER KLICK L[SST IHN LOS.", "CLICK A TURNER AGAIN TO SET IT FREE." },
   12, 11, 30, 150, 30, 2, 280, 144, { 1, 1, 0, 1, 0, 0 }, 1, lv16 },
 { { "BL_HENDE BR_CKEN", "BRIDGES IN BLOOM" },
   { "RANKEN WACHSEN AUCH AUF SCHALEN.", "VINES WILL GROW ON PEELS, TOO." },
   14, 12, 30, 180, 30, 70, 296, 24, { 0, 2, 2, 0, 0, 1 }, 0, lv17 },
 { { "DER SAURE TURM", "THE SOUR TOWER" },
   { "IM TURM LIEGT EINE KAMMER AUF STEIN.", "THE TOWER HIDES A CHAMBER ON STONE." },
   14, 12, 30, 150, 132, 6, 20, 104, { 0, 1, 1, 0, 1, 1 }, 2, lv18 },
 { { "WENDELTREPPE", "SPIRAL STAIRCASE" },
   { "HIN, HER UND IMMER H]HER.", "BACK, FORTH AND EVER HIGHER." },
   16, 12, 30, 150, 24, 84, 56, 52, { 0, 2, 2, 0, 0, 1 }, 1, lv19 },
 { { "DER LETZTE TROPFEN", "THE LAST DROP" },
   { "VON ALLEM EINS, VON DER SCHALE ZWEI.", "ONE OF EACH, BUT TWO PEELS." },
   20, 18, 24, 240, 24, 2, 30, 116, { 1, 2, 1, 1, 1, 1 }, 0, lv20 },
};
