#ifndef GAME_OV020_AI_H_
#define GAME_OV020_AI_H_

#include "../game/ov020_effect.h"

/* Each half of a target mask covers one player's field. */
enum { AI_MASK_SHIFT = 16, AI_MAIN_TWO_STEP = 7 };
enum { AI_ATTACK_POSITION = 0, AI_DEFENCE_POSITION = 1, AI_UNDECIDED = -1 };

typedef int (*Ov020AiScore)(int player, int slot);

int Ov020_AiAcceptsEquipOnStrongMonster(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_AiAcceptsFieldDuplicate(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_AiCanTributeSlot(int player, int slotPlayer, int slot, int forSummon);
int Ov020_AiChooseRandomFittingTarget(Ov020Effect *effect, int player);
int Ov020_AiHasNoFittingOwnSlot(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_AiIsBehindOrHasPriorityTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_AiLacksMatchingPlayerEffect(Ov020Effect *effect, Ov020Effect *unusedPrevious);
int Ov020_AiRateLifeGain(int player);
int Ov020_AiShouldGainLife(Ov020Effect *effect, Ov020Effect *unusedPrevious);
/* A nonzero result tells the computer to skip this activation. */
int Ov020_AiUsesCathedralOfNobles(Ov020Effect *effect, Ov020Effect *previous);
int Ov020_AiUsesControlEquip(Ov020Effect *effect, Ov020Effect *unusedPrevious);

#endif /* GAME_OV020_AI_H_ */
