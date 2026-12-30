#include "game/ov020_areas.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_leave_field.h"

/* Requests destruction of the masked slots. Returns the mask of changed slots. */
int Ov020_DestroySlots(Ov020Effect *effect, int mask) {
    return Ov020_MoveSlotsByEffect(effect, mask, GRAVE, 2);
}
