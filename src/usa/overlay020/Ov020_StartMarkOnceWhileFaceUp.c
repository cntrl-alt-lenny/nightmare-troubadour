#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"

int Ov020_StartMarkOnceWhileFaceUp(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_QueueAddSlotEffect(effect->player, effect->slot, EFFECT_KEY_ONCE_FACE_UP, 3, 0);
    return 1;
}
