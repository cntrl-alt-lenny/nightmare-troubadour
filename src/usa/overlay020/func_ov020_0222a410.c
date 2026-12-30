#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

typedef int (*TargetFilter)(int player, int area, int index);

void func_ov020_0222a410(TargetFilter filter) {
    data_ov020_0227fc6c.selectionKind = 9;
    data_ov020_0227fc6c.filter = filter;
    data_ov020_0227fc6c.actionRunning = 0;
    data_ov020_0227fc6c.selectionDone = 0;
    data_ov020_0227fc6c.selectionPlayer = gOv020_DuelInfo.localPlayer;
}
