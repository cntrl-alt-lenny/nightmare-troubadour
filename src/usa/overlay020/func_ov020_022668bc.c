#include "../game/ov020_duel_info.h"
#include "../game/save.h"

extern int data_ov020_0227b630[2];

int func_ov020_022668bc(int unused, int player, int x) {
    int column;

    if (gSave.unk4_3) {
        x += 48;
    }
    column = (x - data_ov020_0227b630[0] + 12) / 25;
    if (column <= 0) {
        column = 0;
    }
    if (column > 4) {
        column = 4;
    }
    if (player == (gOv020_DuelInfo.localPlayer ^ 1)) {
        return 9 - column;
    }
    return column + 5;
}
