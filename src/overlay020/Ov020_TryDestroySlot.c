#include "game/ov020_effect_steps.h"
#include "game/ov020_leave_field.h"

int Ov020_TryDestroySlot(Ov020Effect *effect, int player, int slot) {
    int mask;

    if (func_ov020_021c023c(effect, player, slot, 1) != 0) {
        mask = 1 << (slot + player * 16);
        return (Ov020_DestroySlots(effect, mask) & mask) != 0;
    }
    return 0;
}
