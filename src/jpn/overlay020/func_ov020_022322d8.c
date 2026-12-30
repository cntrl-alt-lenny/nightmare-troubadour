#include "../game/ov020_events.h"
#include "../game/ov020_slot_stats.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

int func_ov020_022322d8(int turnPlayer) {
    while (data_ov020_0227f9cc.scanIndex < 10) {
        u32 index = data_ov020_0227f9cc.scanIndex;
        int player = turnPlayer ^ (index / 5);
        int slot = index % 5 + 5;
        int id = Ov020_GetSlot(player, slot)->card.id;

        if (Ov020_IsCardActiveAt(player, slot, 0x17f8) != 0) {
            func_ov020_021de258((((unsigned int)player << 31) & 0x80000000) | 0xa000000
                            | (((player ^ turnPlayer) << 24) & 0x1000000) | 0x200000
                            | ((slot << 16) & 0x1f0000) | (id & 0xffff),
                    (u16)(Ov020_GetSlot(player, slot)->card.player
                            + (Ov020_GetSlot(player, slot)->card.index << 1)),
                    0);
            data_ov020_0227f9cc.scanIndex++;
            return 0;
        }
        data_ov020_0227f9cc.scanIndex++;
    }
    return 1;
}
