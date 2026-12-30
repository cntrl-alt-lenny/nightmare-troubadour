/* Move cards between the hand, decks, graveyard and removed cards. */
#ifndef GAME_OV020_PILES_H_
#define GAME_OV020_PILES_H_

#include "game/types.h"
#include "ov020_card_word.h"
#include "ov020_effect.h"

int func_ov020_021d2604(int player, Ov020CardWord *card);
int Ov020_DeleteRemovedCardAt(u32 player, u32 index);
void Ov020_DestroyDeckCard(int player, int index, int opposing);
void Ov020_DestroyExtraDeckCard(int player, int index, int opposing);
void Ov020_DiscardHandCard(int player, int handIndex, int opposing);
int Ov020_QueueEffectDraw(int player, int count);
void Ov020_MoveDeckTopToHand(int player);
void Ov020_MoveGraveCopyToEnd(int player, int copy);
void Ov020_MoveRemovedCopyToEnd(int player, u16 copy);
int Ov020_PlaceDeckCardByName(int player, int cardId, int slot);
int Ov020_RemoveGraveCardAt(int player, int graveIndex);
/* Fusion Monsters return to the Fusion Deck instead of the hand. */
int Ov020_ReturnGraveCardToHandOrExtra(Ov020Effect *effect, int player, Ov020CardWord *card);
void Ov020_ReverseDeck(int player);
void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);
void func_ov020_021d2ce0(int player, Ov020CardWord *card, int flags);
int Ov020_ShuffleClosedHand(int player);
void Ov020_ShuffleDeck(int player);
void Ov020_SwapDeckAndGrave(int player);
int Ov020_TakeDeckCardAt(int player, unsigned int index, int *out);

void func_ov020_021d9cb0(int player, u16 cardId, int all, int opposing);

#endif /* GAME_OV020_PILES_H_ */
