#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int Ov020_CanActivateInAttackPosition(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return Ov020_GetSlot(effect->player, effect->slot)->battlePosition == 0;
}
