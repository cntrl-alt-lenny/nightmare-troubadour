#include "game/ov020_areas.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_leave_field.h"

/* Requests a move of the masked slots to the Graveyard. Returns the mask of changed slots. */
int Ov020_SendSlotsToGrave(Ov020Effect *effect, int mask) {
    return Ov020_MoveSlotsByEffect(effect, mask, GRAVE, 0);
}
