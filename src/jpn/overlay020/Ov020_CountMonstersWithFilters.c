#include "../game/ov020_player.h"

int Ov020_CountMonstersWithFilters(int player, int faceUpOnly, int attackOnly) {
    int i;
    int count = 0;

    for (i = 0; i < 5; i++) {
        if (Ov020_GetSlot(player, i)->card.id != 0) {
            int a = 0;
            int b = 0;
            if (faceUpOnly == 0 || Ov020_GetSlot(player, i)->faceUp != 0) {
                a = 1;
            }
            if (attackOnly == 0 || Ov020_GetSlot(player, i)->battlePosition == 0) {
                b = 1;
            }
            if (a != 0 && b != 0) {
                count++;
            }
        }
    }
    return count;
}
