/* Ov020_AddToRemoved: add a card to its player's removed cards. */
#include "game/ov020_duel.h"

extern int Card_IsToken(int id);
void Ov020_AddToRemoved(const Ov020CardWord *card, int value)
{
    int player = card->player;
    int count = gOv020_Duel.players[player & 1].removedCount;
    Ov020CardWord *dst = &gOv020_Duel.players[player & 1].removed[count];
    if (card->id == 0) return;
    if (Card_IsToken(card->id) != 0) return;
    Ov020_CopyCardWord(dst, card);
    gOv020_Duel.players[player & 1].removedValues[count] = value;
    gOv020_Duel.players[player & 1].removedCount++;
}
