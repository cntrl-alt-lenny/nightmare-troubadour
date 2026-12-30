/* Query effects, links and attachments on field slots and card copies. */
#ifndef GAME_OV020_SLOT_EFFECTS_H_
#define GAME_OV020_SLOT_EFFECTS_H_

#include "ov020_card_word.h"
#include "ov020_effect.h"

void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
void Ov020_QueueRemoveLinksFromSlotToMonsters(int sourcePlayer, int sourceSlot);
u16 Ov020_GetCaptureSource(int side, int slot);
int Ov020_GetEquippedSlot(int player, int slot);
int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
int Ov020_HasPlayerStartedEffect(u16 id);
int Ov020_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
int Ov020_SlotHasEffect(int player, int slot, int effectId);
int func_ov020_021bc208(int player, int slot, int effectId, int kind);
int Ov020_SlotHasEffectValue(int side, int slot, int effectId, int value);

#endif /* GAME_OV020_SLOT_EFFECTS_H_ */
