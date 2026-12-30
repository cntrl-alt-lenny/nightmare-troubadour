#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

typedef int (*TargetFilter)(int player, int area, int index);

void func_ov020_0222a188(TargetFilter filter) {
    data_ov020_0227f9cc.selectionKind = 9;
    data_ov020_0227f9cc.filter = filter;
    data_ov020_0227f9cc.actionRunning = 0;
    data_ov020_0227f9cc.selectionDone = 0;
    data_ov020_0227f9cc.selectionPlayer = gOv020_DuelInfo.localPlayer;
}
