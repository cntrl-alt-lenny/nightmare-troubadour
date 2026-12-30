#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

void func_ov020_0222a1f0(int kind) {
    data_ov020_0227f9cc.selectionKind = kind;
    data_ov020_0227f9cc.filter = 0;
    data_ov020_0227f9cc.actionRunning = 0;
    data_ov020_0227f9cc.selectionDone = 0;
    data_ov020_0227f9cc.selectionPlayer = gOv020_DuelInfo.localPlayer;
}
