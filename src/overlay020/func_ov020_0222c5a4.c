#include "game/ov020_field_selection.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_turn_view.h"

void func_ov020_0222c5a4(Ov020AiFilter filter) {
    data_ov020_0228204c.selectionKind = 7;
    data_ov020_0228204c.filter = filter;
    data_ov020_0228204c.actionRunning = 0;
    data_ov020_0228204c.selectionDone = 0;
    data_ov020_0228204c.selectionPlayer = gOv020_DuelInfo.localPlayer;
}
