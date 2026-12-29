/* Find and count cards in the hand, decks and other areas. */
#ifndef GAME_OV020_CARD_SEARCH_H_
#define GAME_OV020_CARD_SEARCH_H_

#include "ov020_card_word.h"

int Ov020_CountInDeck(int player, int cardId);
int Ov020_CountInGraveByExactId(int side, u32 id);
int Ov020_CountInGraveByAttribute(int player, int attribute);
int Ov020_CountInHand(int player, int cardId);
int Ov020_CountMonstersInGrave(int player);
int Ov020_CountMonstersInHand(int player);
u32 Ov020_FindCard(u32 copy);
/* The ByName functions compare cards with Card_HasSameName. */
int Ov020_FindSpellInHand(int player);
int Ov020_GetPileCount(int player, int area);
int Ov020_HasExodiaInHand(int player);

#endif /* GAME_OV020_CARD_SEARCH_H_ */
