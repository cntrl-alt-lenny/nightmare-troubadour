#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_turn_view.h"

int Ov020_CanActivateInspection(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (data_ov020_0227fc6c.phase != 1) {
        return 0;
    }
    if (effect->player == data_ov020_0227fc6c.turnPlayer) {
        return 0;
    }
    return gOv020_HandCounts[(1 - effect->player) & 1].value != 0;
}
