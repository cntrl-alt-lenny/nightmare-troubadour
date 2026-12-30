#include "../game/ov020_core.h"
#include "../game/ov020_player.h"

extern int func_ov020_021bf788(int player, int slot, int mode);
extern void func_ov020_02245e28(int player, int slot, Ov020CardStats *stats);

int func_ov020_02245d58(int player, int skipSlot) {
    Ov020CardStats stats;
    int slot;
    int best = -1;

    for (slot = 0; slot <= 4; slot++) {
        if (slot == skipSlot) {
            continue;
        }
        if (Ov020_GetSlot(player, slot)->card.id == 0) {
            continue;
        }
        if (func_ov020_021bf788(player, slot, 1) == 0) {
            continue;
        }
        func_ov020_02245e28(player, slot, &stats);
        if (stats.attack > best) {
            best = stats.attack;
        }
    }
    return best;
}
