#include "../game/ov020_chain.h"
#include "../game/ov020_leave_field.h"
#include "../game/ov020_resolve.h"

/* Does nothing while targets[2] is 0. */
int Ov020_ResolveTheDragonsBead(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->targets[2] == 0) {
        return 0;
    }
    previous->effectNegated = 1;
    Ov020_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
    Ov020_DestroySlot(effect, previous->player, previous->slot);
    return 0;
}
