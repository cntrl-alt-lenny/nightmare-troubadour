#include "game/ov020_duel.h"

int Ov020_RemoveExtraDeckCardByWord(int player, Ov020CardWord *value) {
    unsigned int index = 0;
    player &= 1;
    if (index < gOv020_Duel.players[player].extraCount) {
        do {
            if (Ov020_CardWordsEqual(&gOv020_Duel.players[player].extra[index], value)) {
                --gOv020_Duel.players[player].extraCount;
                if (index < gOv020_Duel.players[player].extraCount) {
                    do {
                        Ov020_CopyCardWord(&gOv020_Duel.players[player].extra[index],
                                &gOv020_Duel.players[player].extra[index + 1]);
                        ++index;
                    } while (index < gOv020_Duel.players[player].extraCount);
                }
                return 1;
            }
            ++index;
        } while (index < gOv020_Duel.players[player].extraCount);
    }
    return 0;
}
