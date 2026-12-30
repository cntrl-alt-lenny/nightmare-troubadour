#include "game/ov020_areas.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_leave_field.h"

/* Requests a move of the masked slots to the Deck. Returns the mask of changed slots. */
int Ov020_ReturnSlotsToDeck(Ov020Effect *effect, int mask) {
    return Ov020_MoveSlotsByEffect(effect, mask, DECK, 0);
}
