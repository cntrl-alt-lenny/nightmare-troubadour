#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

/* Starts a selection of kind 10, whose test takes a slot. */
void func_ov020_0222a120(int (*test)(struct Ov020Effect *effect, int player, int slot)) {
    data_ov020_0227f9cc.selectionKind = 10;
    data_ov020_0227f9cc.slotTest = test;
    data_ov020_0227f9cc.actionRunning = 0;
    data_ov020_0227f9cc.selectionDone = 0;
    data_ov020_0227f9cc.selectionPlayer = gOv020_DuelInfo.localPlayer;
}
