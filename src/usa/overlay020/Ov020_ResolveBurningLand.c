#include "game/ov020_areas.h"
#include "../game/ov020_player.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_leave_field.h"

/* Requests destruction of both Field Spells, unless negated or the source is no longer the same
 * copy. */
int Ov020_ResolveBurningLand(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy !=
            Ov020_GetSlot(effect->player, effect->slot)->card.index * 2 +
                    Ov020_GetSlot(effect->player, effect->slot)->card.player) {
        return 0;
    }
    Ov020_DestroySlots(effect,
            (1 << FIELD_SLOT) | (1 << (FIELD_SLOT + 16)));
    return 0;
}
