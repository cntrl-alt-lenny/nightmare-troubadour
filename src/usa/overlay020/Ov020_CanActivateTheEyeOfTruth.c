#include "../game/ov020_effect.h"
#include "../game/ov020_card_search.h"

/* Ov020_CanActivateTheEyeOfTruth: helper(1-bit0); bool tail.
 *
 * Variant V2, size 0x28. Bool-from-helper
 * recipe + arg variant.
 */

int Ov020_CanActivateTheEyeOfTruth(Ov020Effect *self, Ov020Effect *unusedContext) {
    return Ov020_FindSpellInHand(1 - self->player) >= 0;
}
