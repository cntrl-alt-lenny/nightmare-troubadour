/* Test whether a field slot fits a card effect. */
#ifndef GAME_OV020_TARGET_SLOT_H_
#define GAME_OV020_TARGET_SLOT_H_

#include "ov020_effect.h"

int Ov020_FitsSlotDestroyFaceUpTrap(Ov020Effect *unusedEffect, int player, int slot);
int Ov020_FitsSlotDestroyOpposingSpellTrapTarget(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotDestroyOtherCardTarget(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotDestroyOtherFaceUpSpellTrap(Ov020Effect *unusedEffect, int player, int slot);
int Ov020_FitsSlotEquipTarget(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotExchangeControl(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotFaceUpGroupEffect(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotMagicalDimension(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotOpposingAffectedCard(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotOpposingFaceUpGroupEffect(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotOtherAffectedCard(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotOtherSpellTrap(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotOwnFaceUpGroupEffect(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotSpellCounterTarget(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotSpellOrSetDestruction(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotTakeControlFaceUpByRule(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotTargetOpposingSetCard(Ov020Effect *effect, int player, int slot);

#endif /* GAME_OV020_TARGET_SLOT_H_ */
