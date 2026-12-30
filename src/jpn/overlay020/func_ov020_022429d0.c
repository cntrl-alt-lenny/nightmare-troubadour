#include "../game/ov020_core.h"

extern void func_ov020_02245fb4(int player, int slot, Ov020CardStats *stats);
extern void func_ov020_02245e28(int player, int slot, Ov020CardStats *stats);

int func_ov020_022429d0(int viewer, int player) {
    Ov020CardStats stats;
    int slot;
    int sum = 0;

    for (slot = 0; slot < 5; slot++) {
        if (viewer == player) {
            func_ov020_02245fb4(player, slot, &stats);
        } else {
            func_ov020_02245e28(player, slot, &stats);
        }
        sum += stats.attack;
    }
    return sum;
}
