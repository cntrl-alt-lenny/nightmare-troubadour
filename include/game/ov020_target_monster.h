/* Test monster slots for targeting, battle and tribute effects. */
#ifndef GAME_OV020_TARGET_MONSTER_H_
#define GAME_OV020_TARGET_MONSTER_H_

#include "ov020_effect.h"

int Ov020_FitsSlotCardAttachedToMonster(Ov020Effect *unusedEffect, int player, int slot);
int Ov020_FitsSlotDestroyAllMonsters(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotDestroyDefenceMonster(Ov020Effect *effect, int player, int targetSlot);
int Ov020_FitsSlotDestroyMonsterTarget(Ov020Effect *effect, int player, int targetSlot);
int Ov020_FitsSlotDestroyOpposingMonsters(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotFaceUpMonsterForMassDestruction(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotMonsterTarget(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotOpposingFaceUpMonsterTarget(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotOwnAffectedMonster(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotOwnFaceUpMonsterTarget(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotOwnMonsterByOwnerOrLink(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotOwnTokenOrSendableMonster(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotRevealOpposingMonster(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotSpecialSummonedMonster(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotTributeForSpecialSummon(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotTurnMonsterFaceDown(Ov020Effect *effect, unsigned player, int slot);

#endif /* GAME_OV020_TARGET_MONSTER_H_ */
