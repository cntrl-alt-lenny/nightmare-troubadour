/* Move cards between the hand, decks, graveyard and removed cards. */
#ifndef GAME_OV020_PILES_H_
#define GAME_OV020_PILES_H_

#include "ov020_card_word.h"
#include "ov020_effect.h"

void Ov020_DestroyDeckCard(int player, int index, int opposing);
void Ov020_DestroyExtraDeckCard(int player, int index, int opposing);
int Ov020_QueueEffectDraw(int player, int count);
/* Fusion Monsters return to the Fusion Deck instead of the hand. */
void Ov020_ReverseDeck(int player);
void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);
void Ov020_SwapDeckAndGrave(int player);

#endif /* GAME_OV020_PILES_H_ */
