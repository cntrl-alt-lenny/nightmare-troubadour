/* Find and count cards in the hand, decks and other areas. */
#ifndef GAME_OV020_CARD_SEARCH_H_
#define GAME_OV020_CARD_SEARCH_H_

#include "game/types.h"
#include "ov020_card_word.h"

int Ov020_CountCardsInArea(int player, int area);
int Ov020_CountInDeck(int player, int cardId);
int Ov020_CountInGraveByExactId(int side, u32 id);
int Ov020_CountInGraveByAttribute(int player, int attribute);
int Ov020_CountInGraveByType(int player, int type);
int Ov020_CountInHand(int player, int cardId);
int Ov020_CountMonstersInDeck(int player);
int Ov020_CountMonstersInGrave(int player);
int Ov020_CountMonstersInHand(int player);
int Ov020_CountRemovedMonstersExceptValue80(int player);
u32 Ov020_FindCard(u32 copy);
/* The ByName functions compare cards with Card_HasSameName. */
int Ov020_FindInDeckByName(int player, int id);
int Ov020_FindInExtraDeckByName(int player, int cardId);
int Ov020_FindInGrave(int player, int copy);
int Ov020_FindInHand(int player, u32 copy);
s32 Ov020_FindInRemoved(u32 player, u32 copy);
int Ov020_FindLastInGraveByName(int player, int cardId);
int Ov020_FindSpellInHand(int player);
int Ov020_GetGravePositionByWord(int player, Ov020CardWord *card);
int func_ov020_021c3fbc(int side, int copy);
int Ov020_GetPileCount(int player, int area);
int Ov020_HasExodiaInHand(int player);
int Ov020_IsHandOpen(int a0);
int func_ov020_021c3cac(int player);

#endif /* GAME_OV020_CARD_SEARCH_H_ */
