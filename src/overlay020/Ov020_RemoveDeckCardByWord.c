#include "game/ov020_duel.h"

int Ov020_RemoveDeckCardByWord(int player, Ov020CardWord *value) {
    unsigned int index = 0;
    player &= 1;
    if (index < gOv020_Duel.players[player].deckCount) {

        do {
            if (Ov020_CardWordsEqual(&gOv020_Duel.players[player].deck[index], value)) {
                --gOv020_Duel.players[player].deckCount;
                if (index < gOv020_Duel.players[player].deckCount) {
                    do {
                        Ov020_CopyCardWord(&gOv020_Duel.players[player].deck[index],
                                &gOv020_Duel.players[player].deck[index + 1]);
                        ++index;
                    } while (index < gOv020_Duel.players[player].deckCount);
                }
                return 1;
            }
            ++index;
        } while (index < gOv020_Duel.players[player].deckCount);
    }
    return 0;
}
