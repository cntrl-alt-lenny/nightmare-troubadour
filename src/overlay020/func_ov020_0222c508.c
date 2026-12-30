#include "game/ov020_duel_info.h"
#include "game/ov020_shared.h"
#include "game/ov020_effect.h"

extern Ov020DuelView data_ov020_0228204c;

void func_ov020_0222c508(int (*fits)(Ov020Effect *effect, int player, int slot)) {
    data_ov020_0228204c.unkA10 = 10;
    data_ov020_0228204c.unkA40 = (int)fits;
    data_ov020_0228204c.actionRunning = 0;
    data_ov020_0228204c.selectionDone = 0;
    data_ov020_0228204c.selectionPlayer = gOv020_DuelInfo.localPlayer;
}
