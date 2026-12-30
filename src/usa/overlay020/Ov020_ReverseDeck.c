#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

void Ov020_ReverseDeck(int player) {
    int i;
    int count = gOv020_Duel_DeckCount[player & 1].value;
    int half = count / 2;

    for (i = 0; i < half; i++) {
        Ov020_SwapCardWords(&gOv020_Duel.players[player & 1].deck[i],
                            &gOv020_Duel.players[player & 1].deck[count - 1 - i]);
    }
}
