#include "../game/ov020_slot_stats.h"

typedef unsigned int u32;

extern void func_ov020_021d1d50(int player, int slot, int amount);

void func_ov020_0222794c(int player) {
    int slot;

    for (slot = 0; slot <= 4; slot++) {
        if (Ov020_IsCardActiveAt(player, slot, 0x144d) != 0) {
            func_ov020_021d1d50(player, slot, 1);
        }
    }
}
