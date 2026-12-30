/* Query effects, links and attachments on field slots and card copies. */
#ifndef GAME_OV020_SLOT_EFFECTS_H_
#define GAME_OV020_SLOT_EFFECTS_H_

#include "game/types.h"

void Ov020_QueueAddPlayerEffect(int player, u16 effectKey, int kindAndParameter, u16 value);
void Ov020_QueueRemoveLinksFromSlotToMonsters(int sourcePlayer, int sourceSlot);
int func_ov020_021baeec(int player, int slot, int sourceId);
int Ov020_FindSlotEffectIndexByValue(int side, int slot, int effectId, int value);
u16 Ov020_GetCaptureSource(int side, int slot);
int Ov020_GetEquippedSlot(int player, int slot);
int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
int Ov020_HasAttachmentFromSlot(int sourcePlayer, int sourceSlot, int player, int targetSlot);
int Ov020_HasPlayerStartedEffect(int id);
void Ov020_RemoveLinksFromSlot(int sourcePlayer, int sourceSlot);
int Ov020_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
int Ov020_SlotHasEffect(int player, int slot, int effectId);
int Ov020_SlotHasEffectKind(int player, int slot, int effectId, int kind);
int Ov020_SlotHasEffectValue(int side, int slot, int effectId, int value);
void Ov020_UnlinkViserDesOnControlChange(int from, int to);

#endif /* GAME_OV020_SLOT_EFFECTS_H_ */
