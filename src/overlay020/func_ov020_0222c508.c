#include "game/ov020_duel_info.h"
#include "game/ov020_shared.h"

extern Ov020DuelView data_ov020_0228204c;

void func_ov020_0222c508(int value) {
    data_ov020_0228204c.unkA10 = 10;
    data_ov020_0228204c.unkA40 = value;
    data_ov020_0228204c.actionRunning = 0;
    data_ov020_0228204c.selectionDone = 0;
    data_ov020_0228204c.selectionPlayer = gOv020_DuelInfo.localPlayer;
}
