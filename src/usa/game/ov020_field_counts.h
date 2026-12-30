/* Count cards and free zones on the field. */
#ifndef GAME_OV020_FIELD_COUNTS_H_
#define GAME_OV020_FIELD_COUNTS_H_

#include "game/types.h"

int Ov020_CountActiveCards(int id);
int Ov020_CountActiveMonstersIncludingBattle(int cardId);
int Ov020_CountActiveMonstersOfIncludingBattle(int player, int id);
int Ov020_CountFaceUpCards(int cardId);
int Ov020_CountFaceUpCardsOf(int player, int id);
int Ov020_CountFaceUpCardsOfExcept(int player, int cardId, int exceptSlot);
int func_ov020_021baa28(int player, int sourceId);
int Ov020_CountFaceUpMonstersOfAttribute(int player, int attribute);
int func_ov020_021c1ff8(int player, int attribute, int exceptSlot);
int Ov020_CountFaceUpMonstersOfType(int player, int type);
int func_ov020_021c208c(int player, int type, int exceptSlot);
int Ov020_CountFieldCardsIncludingBattle(int player);
int Ov020_CountFreeMonsterZones(int player);
int Ov020_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
int Ov020_CountMonsters(int player);
int Ov020_CountMonstersIncludingBattle(int player);
int Ov020_CountMonstersWithFilters(int side, int faceUpOnly, int attackOnly);
int func_ov020_021c0d40(int player, int slot);
int Ov020_CountSetSpellTraps(int player);
int Ov020_CountSlotMatches(int player, int cardId);
int Ov020_CountSpellsAndTraps(int a);
int Ov020_CountSpellsAndTrapsWithFilters(
        int player, int countFaceUp, int countFaceDown, int includeFieldZone);
int Ov020_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);
int Ov020_FindFaceUpSpellOrTrap(int player, int cardId);
s32 func_ov020_02227e00(s32 player);
int Ov020_HasFaceUpToonWorld(int arg);

#endif /* GAME_OV020_FIELD_COUNTS_H_ */
