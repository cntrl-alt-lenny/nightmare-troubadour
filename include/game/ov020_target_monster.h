/* Test monster slots for targeting, battle and tribute effects. */
#ifndef GAME_OV020_TARGET_MONSTER_H_
#define GAME_OV020_TARGET_MONSTER_H_

#include "ov020_effect.h"

int Ov020_FitsSlotDestroyAllMonsters(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotDestroyOpposingMonsters(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotFaceUpMonsterForMassDestruction(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotOpposingFaceUpMonsterTarget(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotOwnAffectedMonster(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotOwnFaceUpMonsterTarget(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotOwnTokenOrSendableMonster(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotRevealOpposingMonster(Ov020Effect *effect, int player, int slot);

#endif /* GAME_OV020_TARGET_MONSTER_H_ */
