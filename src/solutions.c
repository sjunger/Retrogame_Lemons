/* Musterlösungen: beweisen, dass jedes Level lösbar ist. Nur für Tests, nicht im Spiel. */
#include "game.h"
#ifdef AUTOPLAY
/* Fähigkeit, x, Richtung (0 = egal), y von, y bis */
static const Step l1[] = { {SK_ACID,180,1,50,70}, {-1,0,0,0,0} };
static const Step l2[] = { {SK_LEAF,60,1,0,50},{SK_LEAF,60,1,0,50},{SK_LEAF,60,1,0,50},{SK_LEAF,60,1,0,50},{SK_LEAF,60,1,0,50},{SK_LEAF,60,1,0,50},{SK_LEAF,60,1,0,50},{SK_LEAF,60,1,0,50},{SK_LEAF,60,1,0,50},{-1,0,0,0,0} };
static const Step l3[] = { {SK_PEEL,60,1,0,167},{SK_PEEL,160,1,0,167},{-1,0,0,0,0} };
static const Step l4[] = { {SK_SPRAY,60,1,0,167},{SK_SPRAY,150,1,0,167},{-1,0,0,0,0} };
static const Step l5[] = { {SK_VINE,143,1,0,167},{SK_VINE,212,1,0,167},{-1,0,0,0,0} };
static const Step l6[] = { {SK_TURN,228,1,0,80},{SK_TURN,92,-1,0,80},{SK_ACID,150,0,0,80},{-1,0,0,0,0} };
static const Step l7[] = { {SK_VINE,104,1,0,167},{SK_PEEL,150,1,0,100},{-1,0,0,0,0} };
static const Step l8[] = { {SK_SPRAY,60,1,0,60},{SK_LEAF,124,1,0,60},{SK_SPRAY,126,1,0,60},{SK_LEAF,126,1,0,60},{SK_LEAF,126,1,0,60},{SK_LEAF,126,1,0,60},{SK_LEAF,126,1,0,60},{SK_LEAF,126,1,0,60},{SK_LEAF,126,1,0,60},{SK_LEAF,126,1,0,60},{SK_LEAF,126,1,0,60},{-1,0,0,0,0} };
static const Step l9[] = { {SK_ACID,94,1,0,60},{SK_VINE,232,1,100,120},{-1,0,0,0,0} };
static const Step l10[] = { {SK_SPRAY,40,1,0,60},{SK_PEEL,102,1,80,110},{SK_VINE,198,1,80,110},{-1,0,0,0,0} };
static const Step l11[] = { {SK_ACID,246,0,0,40},{SK_PEEL,220,-1,80,95},{SK_ACID,72,-1,80,95},{SK_PEEL,60,1,140,150},{-1,0,0,0,0} };
static const Step l12[] = { {SK_TURN,226,1,100,115},{SK_PEEL,200,-1,100,115},{SK_VINE,64,-1,100,115},{-1,0,0,0,0} };
static const Step l13[] = { {SK_SPRAY,40,1,0,40},{SK_LEAF,42,1,0,40},{SK_LEAF,42,1,0,40},{SK_LEAF,42,1,0,40},{SK_LEAF,42,1,0,40},{SK_VINE,259,1,140,150},{SK_LEAF,42,1,0,40},{SK_LEAF,42,1,0,40},{SK_LEAF,42,1,0,40},{SK_LEAF,42,1,0,40},{SK_LEAF,42,1,0,40},{SK_LEAF,42,1,0,40},{-1,0,0,0,0} };
static const Step l14[] = { {SK_ACID,152,1,0,45},{SK_ACID,176,1,90,97},{SK_TURN,240,1,140,150},{SK_SPRAY,200,-1,140,150},{-1,0,0,0,0} };
static const Step l15[] = { {SK_SPRAY,40,1,90,100},{SK_PEEL,90,1,90,100},{SK_VINE,185,1,90,100},{SK_TURN,284,1,45,55},{SK_ACID,272,-1,45,55},{SK_TURN,286,1,100,110},{SK_PEEL,266,-1,100,110},{-1,0,0,0,0} };
static const Step l16[] = { {SK_LEAF,104,1,0,35},{SK_TURN,100,1,0,35},{SK_PEEL,220,-1,80,90},{DO_FREE,40,-1,140,150},{-1,0,0,0,0} };
static const Step l17[] = { {SK_PEEL,60,1,115,125},{SK_VINE,146,1,115,125},{SK_SPRAY,170,1,60,70},{SK_PEEL,220,1,60,70},{SK_VINE,272,1,60,70},{-1,0,0,0,0} };
static const Step l18[] = { {SK_ACID,180,1,35,45},{SK_SPRAY,185,-1,90,94},{SK_PEEL,110,-1,145,152},{SK_VINE,35,-1,145,152},{-1,0,0,0,0} };
static const Step l19[] = { {SK_VINE,54,1,145,152},{SK_PEEL,80,1,95,102},{SK_VINE,256,-1,95,102},{SK_PEEL,200,-1,48,55},{SK_SPRAY,125,-1,48,55},{-1,0,0,0,0} };
static const Step l20[] = { {SK_LEAF,60,1,0,35},{SK_TURN,54,1,0,35},{SK_PEEL,130,-1,80,90},{DO_FREE,70,1,80,90},{SK_SPRAY,140,1,80,90},{SK_ACID,246,1,80,90},{SK_PEEL,215,-1,135,142},{SK_VINE,164,-1,135,142},{-1,0,0,0,0} };
const Step *const solutions[LEVELS] = { l1, l2, l3, l4, l5, l6, l7, l8, l9, l10, l11, l12, l13, l14, l15, l16, l17, l18, l19, l20 };

static const Step *step;
s16 auto_skip = -1;       /* Test: dieser Schritt wird nicht ausgeführt */
static s16 cur_n;
static s16 act(s16 skill, s16 i)
{
    if (skill != DO_FREE) return logic_assign(skill, i);
    for (i = 0; i < g_spawned; i++) if (lem[i].st == ST_TURN) return logic_assign(SK_TURN, i);
    return 0;
}
void auto_start(s16 n) { cur_n = n; step = solutions[n]; }
void auto_tick(void)
{
    s16 i;
#ifdef NOHELP              /* Test: niemand greift ein, alle übrigen platzen */
    return;
#endif
    if (step->skill < 0) return;
    for (i = 0; i < g_spawned; i++) {
        Lemon *l = &lem[i];
        if (l->st == ST_WALK && l->x == step->x && (!step->dir || l->dir == step->dir)
            && l->y >= step->y0 && l->y <= step->y1 && (step - solutions[cur_n] == auto_skip || act(step->skill, i))) { step++; return; }
    }
}
#endif
