#include "../game/ov020_effect_steps.h"
#include "../game/ov020_start_effect.h"

int Ov020_StartMarkOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_QueueAddSlotEffect(effect->player, effect->slot, EFFECT_KEY_ONCE_PER_TURN, 2, 0);
    return 1;
}
