#ifndef GAME_OV020_TABLES_H
#define GAME_OV020_TABLES_H

extern const int gOv020_FreeMonsterZoneOrder[5];

/* The ARM callers supply only the player in r0. */
typedef int (*Ov020PlayerStep)(int player);
extern Ov020PlayerStep gOv020_BattleSteps[];

/* Cards checked repeatedly during the Standby and End Phases. */
int Ov020_EndPhaseLastTurn(int player);

#endif
