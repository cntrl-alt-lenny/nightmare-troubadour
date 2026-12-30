#include "../game/ov020_player.h"

extern int Ov020_IsTrapMonster(int player, int slot);

int Ov020_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown,
        int includeFieldZone) {
    int i;
    int count = 0;
    int limit = includeFieldZone ? 11 : 10;

    for (i = 0; i < limit; i++) {
        if (Ov020_GetSlot(player, i)->card.id != 0 &&
                (i >= 5 || Ov020_IsTrapMonster(player, i) != 0)) {
            int accept = 0;

            if (countFaceUp == 0 && countFaceDown == 0) {
                accept = 1;
            }
            if (countFaceUp != 0 && Ov020_GetSlot(player, i)->faceUp != 0) {
                accept = 1;
            }
            if (countFaceDown != 0 && Ov020_GetSlot(player, i)->faceUp == 0) {
                accept = 1;
            }
            if (accept != 0) {
                count++;
            }
        }
    }
    return count;
}
