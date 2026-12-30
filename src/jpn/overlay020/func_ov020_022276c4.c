#include "../game/ov020_slot_stats.h"

typedef unsigned int u32;

extern void func_ov020_021d1b88(int player, int slot, int amount);

void func_ov020_022276c4(int player) {
    int slot;

    for (slot = 0; slot <= 4; slot++) {
        if (Ov020_IsCardActiveAt(player, slot, 0x144d) != 0) {
            func_ov020_021d1b88(player, slot, 1);
        }
    }
}
