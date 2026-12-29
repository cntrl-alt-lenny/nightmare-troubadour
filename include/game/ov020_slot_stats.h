/* Read the card, position and current attributes of a field slot. */
#ifndef GAME_OV020_SLOT_STATS_H_
#define GAME_OV020_SLOT_STATS_H_

#include "ov020_card_word.h"
#include "ov020_effect.h"

int func_ov020_021c05c8(int player, int slot, int cardId);
int Ov020_FindFreeMonsterZone(int player);
int Ov020_FindFreeMonsterZoneUncapped(int player);
int Ov020_FindFreeSpellZone(int player);
int Ov020_GetRawCardIdAt(int player, int area, int index);
int Ov020_GetSlotAttack(int player, int slot);
int Ov020_IsCardProhibited(int cardId, int copy);
int Ov020_IsCardVisible(int player, int area, int index);
int func_ov020_021c2d98(int cardId);
int func_ov020_021bea3c(int player, int slot);
int Ov020_IsZoneFreeIncludingBattle(int player, int slot);
int func_ov020_021c3a58(int player, int slot);

#endif /* GAME_OV020_SLOT_STATS_H_ */
