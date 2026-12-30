/* Ov020_CanActivateWithFiveListableCards: helper(bit0, self->f0, 0); bool tail.
 *
 * Variant V5, size 0x2c. Bool-from-helper
 * recipe + arg variant.
 */

#include "../game/ov020_effect.h"
#include "../game/ov020_activation.h"
#include "../game/ov020_list_actions.h"

int Ov020_CanActivateWithFiveListableCards(Ov020Effect *self, Ov020Effect *unused1) {
    return Ov020_CountListableCards(self->player, self->id, 0) >= 5;
}
