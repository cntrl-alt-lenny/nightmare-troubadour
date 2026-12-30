#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

void func_ov020_0222a478(int kind) {
    data_ov020_0227fc6c.selectionKind = kind;
    data_ov020_0227fc6c.filter = 0;
    data_ov020_0227fc6c.actionRunning = 0;
    data_ov020_0227fc6c.selectionDone = 0;
    data_ov020_0227fc6c.selectionPlayer = gOv020_DuelInfo.localPlayer;
}
