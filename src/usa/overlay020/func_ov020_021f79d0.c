#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int func_ov020_021f79d0(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return effect->copy == Ov020_GetSlot(effect->player, effect->slot)->card.index * 2
                         + Ov020_GetSlot(effect->player, effect->slot)->card.player;
}
