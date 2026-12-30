#include "../game/ov020_player.h"

void func_ov020_021c7f98(int player, int slot, int bit, int enabled) {
    if (enabled != 0) {
        Ov020_GetSlot(player, slot)->flags |= 1u << bit;
    } else {
        Ov020_GetSlot(player, slot)->flags &= ~(1u << bit);
    }
}
