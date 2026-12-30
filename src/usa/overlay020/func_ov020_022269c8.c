#include "../game/ov020_slot_stats.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_GetSlotSpellCounterCount(int player, int slot);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);

int func_ov020_022269c8(void) {
    int player;
    int slot;
    int pass;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0227fc6c.turnPlayer ^ pass;
        for (slot = 5; slot < 10; slot++) {
            if (Ov020_IsCardActiveAt(player, slot, 0x1624) &&
                Ov020_GetSlotSpellCounterCount(player, slot) == 0) {
                Ov020_DestroySlotBySourceId(player, slot, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
