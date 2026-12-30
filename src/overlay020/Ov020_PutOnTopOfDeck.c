#include "game/ov020_duel.h"

void Ov020_PutOnTopOfDeck(int player, const Ov020CardWord *card) {
    int i;

    player &= 1;
    for (i = gOv020_Duel.players[player].deckCount; i > 0; i--) {
        Ov020_CopyCardWord(&gOv020_Duel.players[player].deck[i],
                &gOv020_Duel.players[player].deck[i - 1]);
    }
    gOv020_Duel.players[player].deckCount++;
    Ov020_CopyCardWord(gOv020_Duel.players[player].deck, card);
}
