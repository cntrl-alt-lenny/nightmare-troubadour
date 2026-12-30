#include "../game/ov020_player.h"

extern int Card_HasSameName(int first, int second);

int func_ov020_021c0bfc(int player, int slot) {
    int i;
    int j;
    int count;
    int id = Ov020_GetSlot(player, slot)->card.id;

    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    count = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            if (i == player && j == slot) {
                continue;
            }
            /* The original makes this call and does not use its result. */
            Ov020_GetSlot(i, j);
            if (Ov020_GetSlot(i, j)->faceUp != 0 &&
                    Card_HasSameName(Ov020_GetSlot(i, j)->card.id, id) != 0) {
                count++;
            }
        }
    }
    return count;
}
