#include "../game/ov020_slot_effects.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_activation.h"

int Ov020_CanActivateOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_SlotHasEffect(effect->player, effect->slot, EFFECT_KEY_ONCE_PER_TURN) == 0) {
        return 1;
    }
    return 0;
}
