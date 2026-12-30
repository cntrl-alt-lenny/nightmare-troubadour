#include "game/ov020_player.h"

int func_ov020_021f035c(int player, int slot) {
    if (slot >= 5 && slot <= 10 && ((Ov020_GetSlot(player, slot)->flags >> 1) & 1)) {
        return 1;
    }
    return 0;
}
