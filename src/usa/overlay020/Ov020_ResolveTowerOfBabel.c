#include "../game/ov020_slot_effects.h"
#include "../game/ov020_costs.h"
#include "../game/ov020_leave_field.h"

/* Destroys itself and damages the player that the card's effect value names. */
int Ov020_ResolveTowerOfBabel(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int side = Ov020_GetSlotEffectValue(effect->player, effect->slot, effect->id);

    Ov020_DestroySlotBySourceId(effect->player, effect->slot, 0, 0);
    if (side >= 0) {
        Ov020_DealEffectDamage(effect, side, 3000);
    }
    return 0;
}
