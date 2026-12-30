#include "../game/ov020_command.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_duel_link.h"
#include "../game/ov020_turn_view.h"

int func_ov020_021b9014(void) {
    int remoteTurn;

    if (gOv020_CommandQueue.active == 0) {
        if (data_ov020_0227f9cc.linked != 0
            && data_ov020_0227f9cc.turnPlayer == (gOv020_DuelInfo.localPlayer ^ 1)) {
            remoteTurn = 1;
        } else {
            remoteTurn = 0;
        }
        if (remoteTurn + data_ov020_0227d8b0.reply.balance > 0) {
            return 1;
        }
    }
    return 0;
}
