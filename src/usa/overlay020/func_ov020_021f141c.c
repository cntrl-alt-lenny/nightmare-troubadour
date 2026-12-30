#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int func_ov020_021f141c(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return Ov020_GetSlot(effect->player, effect->slot)->faceUp != 0;
}
