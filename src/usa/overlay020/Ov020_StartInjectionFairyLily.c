#include "../game/ov020_effect_steps.h"
#include "../game/ov020_start_effect.h"

int Ov020_StartInjectionFairyLily(Ov020Effect *effect, Ov020Effect *previous) {
    Ov020_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 4, 0);
    return Ov020_StartPayLifePoints(effect, previous);
}
