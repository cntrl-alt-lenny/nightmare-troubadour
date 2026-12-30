#include "../game/ov020_events.h"
#include "../game/ov020_slot_stats.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

int func_ov020_022335f0(int card) {
    while (data_ov020_0227fc6c.scanIndex < 10) {
        u32 index = data_ov020_0227fc6c.scanIndex;
        int player = data_ov020_0227fc6c.turnPlayer ^ (index / 5);
        int slot = index % 5 + 5;
        if (Ov020_IsCardActiveAt(player, slot, card) != 0) {
            func_ov020_021de420((((unsigned int)player << 31) & 0x80000000) | 0xa200000 | ((slot << 16) & 0x1f0000) | (card & 0xffff),
                    (u16)(Ov020_GetSlot(player, slot)->card.index * 2 + Ov020_GetSlot(player, slot)->card.player), 0);
            data_ov020_0227fc6c.scanIndex++;
            return 0;
        }
        data_ov020_0227fc6c.scanIndex++;
    }
    return 1;
}
