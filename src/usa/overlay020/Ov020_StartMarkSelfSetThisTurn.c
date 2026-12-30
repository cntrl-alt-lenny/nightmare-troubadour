#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"

int Ov020_StartMarkSelfSetThisTurn(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_QueueAddSlotEffect(effect->player, effect->slot, EFFECT_KEY_SET_SELF, 1, 0);
    return 1;
}
