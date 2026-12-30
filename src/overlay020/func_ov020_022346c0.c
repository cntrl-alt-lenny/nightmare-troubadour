#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);

int func_ov020_022346c0(int turnPlayer) {
    while (data_ov020_0228204c.scanIndex < 10) {
        u32 index = data_ov020_0228204c.scanIndex;
        int player = turnPlayer ^ (index / 5);
        int slot = index % 5 + 5;
        int id = Ov020_GetSlot(player, slot)->card.id;

        if (Ov020_IsCardActiveAt(player, slot, 0x17f8) != 0) {
            func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | 0xa000000
                            | (((player ^ turnPlayer) << 24) & 0x1000000) | 0x200000
                            | ((slot << 16) & 0x1f0000) | (id & 0xffff),
                    (u16)(Ov020_GetSlot(player, slot)->card.player
                            + (Ov020_GetSlot(player, slot)->card.index << 1)),
                    0);
            data_ov020_0228204c.scanIndex++;
            return 0;
        }
        data_ov020_0228204c.scanIndex++;
    }
    return 1;
}
