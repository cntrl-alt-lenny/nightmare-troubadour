#include "../game/ov020_core.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_02245fb4(int player, int slot, Ov020CardStats *stats);
extern void func_ov020_02245e28(int player, int slot, Ov020CardStats *stats);

void func_ov020_02245dec(int player, int slot, Ov020CardStats *stats) {
    if (data_ov020_0227f9cc.turnPlayer == player) {
        func_ov020_02245fb4(player, slot, stats);
    } else {
        func_ov020_02245e28(player, slot, stats);
    }
}
