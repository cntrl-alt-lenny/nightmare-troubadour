#include "game/ov020_areas.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_leave_field.h"

/* Requests removal of one slot's card from play. Returns 1 if the slot changed. */
int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags) {
    int bit = slot + (player << 4);
    u32 mask = 1u << bit;
    return (Ov020_MoveSlotsByEffect(effect, mask, REMOVED, flags) & mask) ? 1 : 0;
}
