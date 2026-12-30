#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);

int func_ov020_02238554(int player, int card) {
    while (data_ov020_0228204c.scanIndex < 5) {
        int slot = data_ov020_0228204c.scanIndex + 5;
        if (Ov020_IsCardActiveAt(player, slot, card) != 0) {
            func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | (0x420u << 16) | ((slot << 16) & 0x1f0000) | (card & 0xffff),
                    (u16)(Ov020_GetSlot(player, slot)->card.index * 2 + Ov020_GetSlot(player, slot)->card.player), 0);
            data_ov020_0228204c.scanIndex++;
            return 0;
        }
        data_ov020_0228204c.scanIndex++;
    }
    return 1;
}
