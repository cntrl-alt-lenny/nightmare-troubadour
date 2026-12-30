#include "game/ov020_duel.h"

int Ov020_RemoveFromHand(int player, Ov020CardWord *value) {
    unsigned int index = 0;
    player &= 1;
    if (index < gOv020_Duel.players[player].handCount) {
        do {
            if (Ov020_CardWordsEqual(&gOv020_Duel.players[player].hand[index], value)) {
                --gOv020_Duel.players[player].handCount;
                if (index < gOv020_Duel.players[player].handCount) {
                    do {
                        Ov020_CopyCardWord(&gOv020_Duel.players[player].hand[index],
                                &gOv020_Duel.players[player].hand[index + 1]);
                        ++index;
                    } while (index < gOv020_Duel.players[player].handCount);
                }
                Ov020_ClearDuelBytes(&gOv020_Duel.players[player].hand[gOv020_Duel.players[player].handCount], 4);
                return 1;
            }
            ++index;
        } while (index < gOv020_Duel.players[player].handCount);
    }
    return 0;
}
