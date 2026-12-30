#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

/* Starts a selection of kind 10, whose test takes a slot. */
void func_ov020_0222a3a8(int (*test)(struct Ov020Effect *effect, int player, int slot)) {
    data_ov020_0227fc6c.selectionKind = 10;
    data_ov020_0227fc6c.slotTest = test;
    data_ov020_0227fc6c.actionRunning = 0;
    data_ov020_0227fc6c.selectionDone = 0;
    data_ov020_0227fc6c.selectionPlayer = gOv020_DuelInfo.localPlayer;
}
