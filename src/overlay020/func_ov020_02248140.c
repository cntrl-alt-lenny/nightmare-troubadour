#include "game/ov020_player.h"

extern int func_ov020_021c1980(int player, int slot, int mode);
extern void func_ov020_02248210(int player, int slot, int *stats);

int func_ov020_02248140(int player, int skipSlot) {
    int stats[7];
    int slot;
    int best = -1;

    for (slot = 0; slot <= 4; slot++) {
        if (slot == skipSlot) {
            continue;
        }
        if (Ov020_GetSlot(player, slot)->card.id == 0) {
            continue;
        }
        if (func_ov020_021c1980(player, slot, 1) == 0) {
            continue;
        }
        func_ov020_02248210(player, slot, stats);
        if (stats[4] > best) {
            best = stats[4];
        }
    }
    return best;
}
