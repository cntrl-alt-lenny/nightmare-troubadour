#include "game/ov020_duel.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_effect.h"
#include "game/ov020_turn_view.h"

extern int func_0202a97c(int id);
extern int func_ov020_021f035c(int player, int slot);
extern int func_ov020_021beeb8(int id, int event);

int Ov020_IsActivationTimingAllowed(Ov020Effect *effect, Ov020Effect *previous) {
    int side = effect->player ^ effect->swapPlayer;

    if (previous) {
        int speed = func_0202a97c(effect->id);

        if (speed < func_0202a97c(previous->id)) {
            return 0;
        }
        if (func_0202a97c(effect->id) < 2) {
            return 0;
        }
        if (func_ov020_021f035c(effect->player, effect->slot)) {
            return 0;
        }
    } else if (func_0202a97c(effect->id) < 2) {
        if (effect->event > 5) {
            int summoned = 0;

            if (effect->slot <= 4) {
                if (effect->event == 6 || (int)effect->event == 7 || effect->event == 8) {
                    summoned = 1;
                }
            }
            if (summoned == 0) {
                if (side == gOv020_DuelInfo.localPlayer) {
                    data_ov020_0228204c.actionBlockReason = 22;
                }
                return 0;
            }
        }
        switch (effect->id) {
        case 0x1147:
        case 0x11ea:
        case 0x131e:
        case 0x1367:
            break;
        default:
            if (!(data_ov020_0228204c.turnPlayer == side &&
                    (data_ov020_0228204c.phase == 2 || data_ov020_0228204c.phase == 4))) {
                if (side == gOv020_DuelInfo.localPlayer) {
                    data_ov020_0228204c.actionBlockReason = 22;
                }
                return 0;
            }
            break;
        }
    }
    if ((gOv020_Duel.flags & 1) && func_ov020_021beeb8(effect->id, effect->event) == 0) {
        if (side == gOv020_DuelInfo.localPlayer) {
            data_ov020_0228204c.actionBlockReason = 21;
        }
        return 0;
    }
    return 1;
}
