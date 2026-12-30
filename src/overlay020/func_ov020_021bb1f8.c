#include "game/ov020_command.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_shared.h"

extern Ov020DuelView data_ov020_0228204c;
extern Ov020_0227ff30 data_ov020_0227ff30;

int func_ov020_021bb1f8(void) {
    int remoteTurn;

    if (gOv020_CommandQueue.active == 0) {
        if (data_ov020_0228204c.linked != 0
            && data_ov020_0228204c.turnPlayer == (gOv020_DuelInfo.localPlayer ^ 1)) {
            remoteTurn = 1;
        } else {
            remoteTurn = 0;
        }
        if (remoteTurn + data_ov020_0227ff30.unk300_20 > 0) {
            return 1;
        }
    }
    return 0;
}
