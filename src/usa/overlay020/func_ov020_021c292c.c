#include "../game/ov020_player.h"

int func_ov020_021c292c(int player, int slot) {
    if (Ov020_GetSlot(player, slot)->faceUp != 0 &&
        !((Ov020_GetSlot(player, slot)->flags >> 1) & 1)) {
        return 1;
    }
    return 0;
}
