#include "../game/ov020_leave_field.h"

int Ov020_TryDestroySlot(Ov020Effect *effect, int player, int slot) {
    int mask;

    if (Ov020_CanEffectDestroySlot(effect, player, slot, 1) != 0) {
        mask = 1 << (slot + player * 16);
        return (Ov020_DestroySlots(effect, mask) & mask) != 0;
    }
    return 0;
}
