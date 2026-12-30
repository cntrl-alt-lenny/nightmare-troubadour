#ifndef GAME_OV020_PREDICTION_H_
#define GAME_OV020_PREDICTION_H_

#include "ov020_ai.h"

enum { AI_DIRECT_TARGET = MONSTER_SLOTS, AI_SIMULATE = -1 };
enum { NORMAL_SUMMON_MASK = 0x10, SET_MONSTER_MASK = 0x40 };

/* The prediction copied to AI_STATE.direct and the seven words after it. */
typedef struct {
    int direct;
    int acceptable;
    int attackerSlot;
    int targetSlot;
    int removeAttacker;
    int removeTarget;
    int damageTaken;
    int damageDealt;
} Ov020AttackPrediction;

/* Interior labels for one stat in each 11-word monster entry. */
typedef struct {
    int value;
    int skip[AI_STAT_WORDS - 1];
} Ov020CachedStat;

/* Some lookups start at the workspace base, five words before the stats. */
typedef struct {
    int skip[10];
    int value;
} Ov020WorkspaceAttack;

#define AI_ROW_BYTES (MONSTER_SLOTS * AI_STAT_WORDS * 4)
#define AI_ROW(p) ((char *)&AI_STATE + (p) * AI_ROW_BYTES)
#define AI_CACHED(row, s, stat) \
    (*(int *)((row) + (s) * (AI_STAT_WORDS * 4) + (0x14 + 4 * (stat))))

typedef Ov020Slot Ov020MonsterRow[MONSTER_SLOTS];

int Ov020_AiChooseHandMonsterPosition(int player, int cardId, int faceUp, int defaultPosition);
int Ov020_AiCompareBoards(int player);
int func_ov020_022475bc(int player, int id, int faceUp, int specialSummon);
void func_ov020_022452a8(int player, int *attack, int *defence, int faceUpOnly);
int Ov020_AiHasEquipTargetWithAtLeast1300Attack(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int func_ov020_02247f4c(int player, int attack, int defense);

#endif /* GAME_OV020_PREDICTION_H_ */
