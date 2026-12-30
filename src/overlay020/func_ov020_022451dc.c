#include "game/ov020_player.h"

extern void func_ov020_0224839c(int player, int slot, int *stats);
extern void func_ov020_02248210(int player, int slot, int *stats);

int func_ov020_022451dc(int viewer, int player, int skipSlot, int useAttack, int useDefence) {
    int stats[6];
    int value;
    int slot;
    int best;

    best = -1;
    for (slot = 0; slot < 5; slot++) {
        if (slot != skipSlot && Ov020_GetSlot(player, slot)->card.id != 0) {
            value = 0;
            if (viewer == player) {
                func_ov020_0224839c(player, slot, stats);
            } else {
                func_ov020_02248210(player, slot, stats);
            }
            if (useAttack != 0) {
                value = stats[4];
                if (value < 0) {
                    value = 0;
                }
            }
            if (useDefence != 0) {
                if (value <= stats[5]) {
                    value = stats[5];
                }
            }
            if (value > best) {
                best = value;
            }
        }
    }
    return best;
}
