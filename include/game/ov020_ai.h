#ifndef GAME_OV020_AI_H_
#define GAME_OV020_AI_H_

#include "ov020_ai_state.h"
#include "ov020_core.h"
#include "ov020_chain.h"

/* Each half of a target mask covers one player's field. */
enum { AI_MASK_SHIFT = 16, AI_MAIN_TWO_STEP = 7 };
enum { AI_BEHIND = -2, AI_AHEAD = 2, AI_EVEN = 0, AI_FACING_2000_ATK = -4 };
enum {
    AI_STAT_LEVEL = 4, AI_STAT_ATTACK = 5, AI_STAT_DEFENCE = 6,
    AI_STAT_BASE_ATTACK = 7, AI_STAT_WORDS = 11
};
enum { AI_ATTACK_POSITION = 0, AI_DEFENCE_POSITION = 1, AI_UNDECIDED = -1 };
enum { AI_TARGET_ACTION = 11 };

typedef int (*Ov020AiScore)(int player, int slot);

typedef struct {
    u32 cardId;
    int (*test)(Ov020Effect *effect, Ov020Effect *previous);
} Ov020AiRule;                  /* 8 bytes, checked in table order */

int Ov020_AiAcceptsFieldDuplicate(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_AiCanTributeSlot(int player, int slotPlayer, int slot, int forSummon);
int Ov020_AiChooseRandomFittingTarget(Ov020Effect *effect, int player);
int Ov020_AiHasNoFittingOwnSlot(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_AiIsBehindOrHasPriorityTarget(Ov020Effect *effect);
int Ov020_AiLacksMatchingPlayerEffect(Ov020Effect *effect);
int Ov020_AiRateLifeGain(int player);
int Ov020_AiShouldGainLife(Ov020Effect *effect);
/* A nonzero result tells the computer to skip this activation. */
int Ov020_AiUsesCathedralOfNobles(Ov020Effect *effect, Ov020Effect *previous);

#endif /* GAME_OV020_AI_H_ */
