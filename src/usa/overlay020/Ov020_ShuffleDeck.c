#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

void Ov020_ShuffleDeck(int player) {
    int i;

    for (i = gOv020_Duel_DeckCount[player & 1].value - 1; i >= 0; i--) {
        int other = Ov020_Random(i + 1);
        Ov020_SwapCardWords(&gOv020_Duel.players[player & 1].deck[i],
                            &gOv020_Duel.players[player & 1].deck[other]);
    }
}
