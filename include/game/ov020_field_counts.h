/* Count cards and free zones on the field. */
#ifndef GAME_OV020_FIELD_COUNTS_H_
#define GAME_OV020_FIELD_COUNTS_H_

#include "types.h"

int Ov020_CountActiveCards(int id);
int Ov020_CountActiveMonstersIncludingBattle(int cardId);
int func_ov020_021c4610(int player, int id);
int Ov020_CountFaceUpCards(int cardId);
int Ov020_CountFaceUpCardsOf(int player, int id);
int Ov020_CountFaceUpCardsOfExcept(int player, int cardId, int exceptSlot);
int Ov020_CountFaceUpMonstersOfAttribute(int player, int attribute);
int func_ov020_021c40b4(int player, int attribute, int exceptSlot);
int Ov020_CountFaceUpMonstersOfType(int player, int type);
int func_ov020_021c4148(int player, int type, int exceptSlot);
int func_ov020_021c3eac(int player);
int Ov020_CountFreeMonsterZones(int player);
int Ov020_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
int Ov020_CountMonsters(int player);
int Ov020_CountMonstersWithFilters(int side, int faceUpOnly, int attackOnly);
int Ov020_CountSlotMatches(int player, int cardId);
int Ov020_CountSpellsAndTraps(int a);
int Ov020_CountSpellsAndTrapsWithFilters(
        int player, int countFaceUp, int countFaceDown, int includeFieldZone);
int Ov020_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);
int func_ov020_021c4ac8(int player, int cardId);
int Ov020_HasFaceUpToonWorld(int arg);

#endif /* GAME_OV020_FIELD_COUNTS_H_ */
