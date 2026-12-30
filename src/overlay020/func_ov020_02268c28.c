#include "game/main_shared.h"
#include "game/ov020_duel_info.h"

extern Main_02096fa8 data_02096fa8;
extern int data_ov020_0227d9c0;

int func_ov020_02268c28(int unused, int player, int x) {
    int column;

    if (data_02096fa8.unk4_3) {
        x += 48;
    }
    column = (x - data_ov020_0227d9c0 + 12) / 25;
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
