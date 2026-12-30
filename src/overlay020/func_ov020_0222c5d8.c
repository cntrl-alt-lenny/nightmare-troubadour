#include "game/ov020_duel_info.h"
#include "game/ov020_turn_view.h"

void func_ov020_0222c5d8(int kind) {
    data_ov020_0228204c.selectionKind = kind;
    data_ov020_0228204c.filter = 0;
    data_ov020_0228204c.actionRunning = 0;
    data_ov020_0228204c.selectionDone = 0;
    data_ov020_0228204c.selectionPlayer = gOv020_DuelInfo.localPlayer;
}
