#include "../game/ov020_chain.h"
#include "../game/ov020_leave_field.h"

/* Tries to destroy the card in one slot. Returns 1 if the slot is in the mask of changed slots. */
int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot) {
    int mask = 1 << (slot + player * 16);
    return (Ov020_DestroySlots(effect, mask) & mask) != 0;
}
