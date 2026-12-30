#include "game/ov020_core.h"
#include "game/ov020_turn_view.h"

extern void func_ov020_0224839c(int player, int slot, Ov020CardStats *stats);
extern void func_ov020_02248210(int player, int slot, Ov020CardStats *stats);

void func_ov020_022481d4(int player, int slot, Ov020CardStats *stats) {
    if (data_ov020_0228204c.turnPlayer == player) {
        func_ov020_0224839c(player, slot, stats);
    } else {
        func_ov020_02248210(player, slot, stats);
    }
}
