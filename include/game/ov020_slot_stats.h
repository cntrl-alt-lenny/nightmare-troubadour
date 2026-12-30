/* Read the card, position and current attributes of a field slot. */
#ifndef GAME_OV020_SLOT_STATS_H_
#define GAME_OV020_SLOT_STATS_H_

#include "ov020_effect.h"

int Ov020_CanChangeControl(int player, int slot, int cardId);
int Ov020_CardHasAttribute(int cardId, int attribute);
int Ov020_FindFreeMonsterZone(int player);
int Ov020_FindFreeMonsterZoneUncapped(int player);
int Ov020_FindFreeSpellZone(int player);
int func_ov020_021bdef8(int copy);
int func_ov020_0222c638(int player, int area);
int Ov020_GetRawCardIdAt(int player, int area, int index);
int Ov020_GetSlotAttack(int player, int slot);
int func_ov020_021c06bc(int player, int slot, int keptOnly);
int Ov020_GetSlotDefense(int player, int slot);
int func_ov020_021c6c60(int player, int slot);
int Ov020_HasSpellZoneForCard(int player, int cardId);
int Ov020_IsCardActiveAt(int player, int slot, int cardId);
int Ov020_IsCardProhibited(int cardId, int copy);
int Ov020_IsCardVisible(int player, int area, int index);
int Ov020_IsFaceUpEffectMonster(Ov020Effect *unusedEffect, int player, int slot);
int func_ov020_021c2d98(int cardId);
int Ov020_IsOwnOccupiedMonsterSlot(Ov020Effect *self, int player, int idx);
int Ov020_IsSlotProhibited(int player, int slot);
int Ov020_IsTrapMonster(int player, int slot);
int Ov020_IsZoneEmptyAndUsable(int player, int slot);
int Ov020_IsZoneFreeIncludingBattle(int player, int slot);
int Ov020_IsZoneUsable(int player, int slot);

#endif /* GAME_OV020_SLOT_STATS_H_ */
