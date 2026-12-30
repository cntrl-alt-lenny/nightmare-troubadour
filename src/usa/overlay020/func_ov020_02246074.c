#include "../game/ov020_core.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_0224623c(int player, int slot, Ov020CardStats *stats);
extern void func_ov020_022460b0(int player, int slot, Ov020CardStats *stats);

void func_ov020_02246074(int player, int slot, Ov020CardStats *stats) {
    if (data_ov020_0227fc6c.turnPlayer == player) {
        func_ov020_0224623c(player, slot, stats);
    } else {
        func_ov020_022460b0(player, slot, stats);
    }
}
