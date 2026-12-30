#include "../game/ov020_chain.h"
#include "../game/ov020_leave_field.h"

/* Returns all monsters of the other player to the hand. */
int Ov020_ResolveGuardianSphinx(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_ReturnSlotsToHand(effect, 0x1f << ((1 - effect->player) << 4));
    return 0;
}
