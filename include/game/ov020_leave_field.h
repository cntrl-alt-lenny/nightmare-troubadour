/* Destroy, tribute, return or remove cards on the field. */
#ifndef GAME_OV020_LEAVE_FIELD_H_
#define GAME_OV020_LEAVE_FIELD_H_

#include "game/types.h"
#include "ov020_effect.h"

/* Tokens cannot go to the Graveyard. */
int Ov020_CanSlotGoToGrave(int player, int index);
void Ov020_DestroyMatchingEquips(unsigned player, int slot, int cardId, int destroyNext);
/* Request destruction of the slot's current card, regardless of its copy number. */
int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);
int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
int Ov020_DestroySlots(Ov020Effect *effect, int mask);
unsigned int Ov020_DestroySlotsBySourceCardId(int player, int sourceCardId, int mask);
/* Only disable the slot if it still holds this copy. */
void Ov020_DisableSlotCopyAndShowNegation(int player, int area, int copy);
u32 Ov020_MoveSlotsByEffect(Ov020Effect *effect, u32 mask, int kind, int flags);
int Ov020_RemoveOwnSlotFromPlay(int player, int slot, int flags);
int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);
int Ov020_RemoveSlotsFromPlay(Ov020Effect *effect, int mask, int flags);
int Ov020_ReturnSlotToDeck(Ov020Effect *effect, int player, int slot);
/* Fusion Monsters return to the Extra Deck. */
int Ov020_ReturnSlotToDeckBySourceId(int player, int slot, int opposingEffect, u16 sourceCardId);
int Ov020_ReturnSlotToHand(Ov020Effect *effect, int player, int slot);
int Ov020_ReturnSlotToHandBySourceCardId(int player, int slot, int opposingEffect, u16 sourceCardId);
int Ov020_ReturnSlotsToDeck(Ov020Effect *effect, int mask);
int Ov020_ReturnSlotsToHand(Ov020Effect *effect, int mask);
int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);
int Ov020_SendSlotToGraveBySourceCardId(int player, int slot, int opposingEffect,
    unsigned short sourceCardId);
int Ov020_SendSlotsToGrave(Ov020Effect *effect, int mask);
void Ov020_TributeOwnSlot(int player, int slot);
int Ov020_TryDestroySlot(Ov020Effect *effect, int player, int slot);

#endif /* GAME_OV020_LEAVE_FIELD_H_ */
