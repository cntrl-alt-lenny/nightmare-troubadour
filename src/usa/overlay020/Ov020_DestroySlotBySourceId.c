#include "../game/ov020_leave_field.h"

/* Destroys one slot through Ov020_DestroySlotsBySourceCardId and tells whether it went. The destroying
 * card is sourceCardId, on the slot's own side or, with opposing set, on the other one. */
int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId) {
    int bit = 1 << (slot + player * 16);
    return (Ov020_DestroySlotsBySourceCardId(player ^ opposing, sourceCardId, bit) & bit) != 0;
}
