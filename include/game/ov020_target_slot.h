/* Test whether a field slot fits a card effect. */
#ifndef GAME_OV020_TARGET_SLOT_H_
#define GAME_OV020_TARGET_SLOT_H_

#include "ov020_effect.h"

int Ov020_FitsSlotDestroyOpposingSpellTrapTarget(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotExchangeControl(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotMagicalDimension(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotOpposingAffectedCard(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotOtherAffectedCard(Ov020Effect *effect, int player, int slot);
int Ov020_FitsSlotOtherSpellTrap(Ov020Effect *effect, int player, int slot);

#endif /* GAME_OV020_TARGET_SLOT_H_ */
