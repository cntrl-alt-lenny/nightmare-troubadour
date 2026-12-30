#include "../game/ov020_core.h"
#include "../game/ov020_player.h"

extern void func_ov020_0224623c(int player, int slot, Ov020CardStats *stats);
extern void func_ov020_022460b0(int player, int slot, Ov020CardStats *stats);

int func_ov020_0224307c(int viewer, int player, int skipSlot, int useAttack, int useDefence) {
    Ov020CardStats stats;
    int value;
    int slot;
    int best;

    best = -1;
    for (slot = 0; slot < 5; slot++) {
        if (slot != skipSlot && Ov020_GetSlot(player, slot)->card.id != 0) {
            value = 0;
            if (viewer == player) {
                func_ov020_0224623c(player, slot, &stats);
            } else {
                func_ov020_022460b0(player, slot, &stats);
            }
            if (useAttack != 0) {
                value = stats.attack;
                if (value < 0) {
                    value = 0;
                }
            }
            if (useDefence != 0) {
                if (value <= stats.defense) {
                    value = stats.defense;
                }
            }
            if (value > best) {
                best = value;
            }
        }
    }
    return best;
}
