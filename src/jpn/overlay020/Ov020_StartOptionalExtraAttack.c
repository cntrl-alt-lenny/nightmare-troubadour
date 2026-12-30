#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"

extern int Ov020_StartOptionalActivation(Ov020Effect *effect, Ov020Effect *previous);

int Ov020_StartOptionalExtraAttack(Ov020Effect *effect, Ov020Effect *previous) {
    int result = Ov020_StartOptionalActivation(effect, previous);

    if (result == 1) {
        Ov020_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 2, 0);
    }
    return result;
}
