#include "game/ov020_effect.h"
#include "game/ov020_target_slot.h"

/* After returning the chosen monster to hand, the resolver sets the flag in targets[1]
 * to switch the filter to Spells and Traps. */

int Ov020_FitsSlotAWingbeatOfGiantDragon(Ov020Effect *self, int a, int b) {
    if (self->targets[1]) {
        return func_ov020_021e5578(self, a, b);
    } else {
        return Ov020_FitsSlotOwnFaceUpGroupEffect(self, a, b);
    }
}
