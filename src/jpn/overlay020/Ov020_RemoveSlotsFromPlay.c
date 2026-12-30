#include "game/ov020_areas.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_leave_field.h"

/* Requests removal of the masked slots from play. Returns the mask of changed slots. */
int Ov020_RemoveSlotsFromPlay(Ov020Effect *effect, int mask, int flags) {
    return Ov020_MoveSlotsByEffect(effect, mask, REMOVED, flags);
}
