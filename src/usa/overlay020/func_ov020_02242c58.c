#include "../game/ov020_core.h"

extern void func_ov020_0224623c(int player, int slot, Ov020CardStats *stats);
extern void func_ov020_022460b0(int player, int slot, Ov020CardStats *stats);

int func_ov020_02242c58(int viewer, int player) {
    Ov020CardStats stats;
    int slot;
    int sum = 0;

    for (slot = 0; slot < 5; slot++) {
        if (viewer == player) {
            func_ov020_0224623c(player, slot, &stats);
        } else {
            func_ov020_022460b0(player, slot, &stats);
        }
        sum += stats.attack;
    }
    return sum;
}
