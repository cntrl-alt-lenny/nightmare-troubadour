#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

int func_ov020_021f0e5c(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->player != data_ov020_0227f9cc.turnPlayer) {
        return 0;
    }
    if (data_ov020_0227f9cc.phase != 1) {
        return 0;
    }
    return Ov020_GetSlot(effect->player, effect->slot)->faceUp != 0;
}
