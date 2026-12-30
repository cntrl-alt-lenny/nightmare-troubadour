#include "game/ov020_areas.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_leave_field.h"

/* Requests a move of one slot's card to the hand. Returns 1 if the slot changed. */
int Ov020_ReturnSlotToHand(Ov020Effect *effect, int player, int slot) {
    int bit = slot + (player << 4);
    u32 mask = 1u << bit;
    return (Ov020_MoveSlotsByEffect(effect, mask, HAND, 0) & mask) ? 1 : 0;
}
