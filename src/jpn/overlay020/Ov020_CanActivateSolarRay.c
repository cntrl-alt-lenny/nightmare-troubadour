#include "../game/ov020_effect.h"
#include "../game/ov020_field_counts.h"

/* Ov020_CanActivateSolarRay: helper(bit0, 1); bool tail.
 *
 * Variant V3, size 0x28. Bool-from-helper
 * recipe + arg variant.
 */

int Ov020_CanActivateSolarRay(Ov020Effect *self, Ov020Effect *unusedContext) {
    return Ov020_CountFaceUpMonstersOfAttribute(self->player, 1) > 0;
}
