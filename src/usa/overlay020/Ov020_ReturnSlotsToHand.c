#include "game/ov020_areas.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_leave_field.h"

/* Requests a move of the masked slots to the hand. Returns the mask of changed slots. */
int Ov020_ReturnSlotsToHand(Ov020Effect *effect, int mask) {
    return Ov020_MoveSlotsByEffect(effect, mask, HAND, 0);
}
