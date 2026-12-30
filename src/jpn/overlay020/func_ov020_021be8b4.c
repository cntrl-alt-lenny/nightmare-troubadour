#include "../game/ov020_player.h"

void func_ov020_021be8b4(int player, int slot) {
    int bit;

    Ov020_GetSlot(player, slot)->flags |= 0x100000;
    bit = ((Ov020_GetSlot(player, slot)->flags >> 21) & 1) ? 22 : 21;
    Ov020_GetSlot(player, slot)->flags |= 1 << bit;
}
