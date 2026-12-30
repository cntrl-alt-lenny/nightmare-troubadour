#include "../game/ov020_player.h"

extern int func_ov020_021bac78(int player, int slot, int sourceId);

int func_ov020_021ba8e4(int player, int sourceId) {
    int slot;
    int count = 0;

    for (slot = 0; slot < 5; slot++) {
        if (Ov020_GetSlot(player, slot)->card.id != 0
                && Ov020_GetSlot(player, slot)->faceUp != 0
                && func_ov020_021bac78(player, slot, sourceId) != 0) {
            count++;
        }
    }
    return count;
}
