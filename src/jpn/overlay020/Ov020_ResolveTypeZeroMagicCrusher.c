#include "../game/ov020_field.h"
#include "../game/ov020_costs.h"
#include "../game/ov020_resolve.h"

/* If the start step chose to discard a Spell (discardChoice) and the card is still in its slot,
 * requests 500 damage to the opponent, unless negated. */
int Ov020_ResolveTypeZeroMagicCrusher(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != COPY(Ov020_GetSlot(effect->player, effect->slot)->card)) {
        return 0;
    }
    if (effect->discardChoice != 0) {
        Ov020_DealEffectDamage(effect, 1 - effect->player, 500);
    }
    return 0;
}
