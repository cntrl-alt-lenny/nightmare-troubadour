#include "../game/ov020_duel.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_021b8644(int player);

int func_ov020_021b8574(void) {
    int localResult, otherResult;

    if (data_ov020_0227fc6c.linked != 0) {
        if (data_ov020_0227fc6c.turnPlayer == (gOv020_DuelInfo.localPlayer ^ 1)) {
            return 0;
        }
    }
    localResult = func_ov020_021b8644(gOv020_DuelInfo.localPlayer);
    otherResult = func_ov020_021b8644(gOv020_DuelInfo.localPlayer ^ 1);
    if (localResult != 0 || otherResult != 0 || gOv020_Duel.over != 0) {
        if (localResult > otherResult) {
            data_ov020_0227fc6c.winner = 1;
        } else if (localResult < otherResult) {
            data_ov020_0227fc6c.winner = 2;
        } else {
            data_ov020_0227fc6c.winner = 3;
        }
        gOv020_Duel.over = 1;
        return 1;
    }
    return 0;
}
