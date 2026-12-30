#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"

int func_ov020_0220ca6c(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 4, 1);
    return 0;
}
