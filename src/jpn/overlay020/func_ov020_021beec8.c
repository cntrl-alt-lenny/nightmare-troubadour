#include "../game/ov020_slot_stats.h"
#include "../game/ov020_player.h"

extern int func_ov020_021c0b98(int cardId);

int func_ov020_021beec8(int player) {
    int slot;

    for (slot = 0; slot < 5; slot++) {
        if (Ov020_GetSlot(player, slot)->card.id != 0) {
            if (func_ov020_021c0b98(0x10f4) == 0 || Ov020_IsCardActiveAt(player, slot, 0x13cd) == 0) {
                return 1;
            }
        }
    }
    return 0;
}
