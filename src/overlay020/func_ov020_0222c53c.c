#include "game/ov020_duel_info.h"
#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

extern Ov020DuelView data_ov020_0228204c;

void func_ov020_0222c53c(TargetFilter filter) {
    data_ov020_0228204c.unkA10 = 8;
    data_ov020_0228204c.unkA40 = (int)filter;
    data_ov020_0228204c.actionRunning = 0;
    data_ov020_0228204c.selectionDone = 0;
    data_ov020_0228204c.selectionPlayer = gOv020_DuelInfo.localPlayer;
}
