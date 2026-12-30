#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern int func_ov020_0222b4fc(u32 player, u32 slot, u32 copy);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);

int func_ov020_022288b0(void) {
    int player;
    int slot;
    int pass;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0228204c.turnPlayer ^ pass;
        for (slot = 0; slot <= 4; slot++) {
            if (Ov020_IsCardActiveAt(player, slot, 0x16bf) != 0 &&
                    Ov020_GetSlot(player, slot)->battlePosition != 0 &&
                    func_ov020_0222b4fc(player, slot,
                            Ov020_GetSlot(player, slot)->card.player +
                            Ov020_GetSlot(player, slot)->card.index * 2) == 0) {
                if (func_ov020_021e04ec((((unsigned int)player << 31) & 0x80000000) | 0x200000 |
                                                (((u32)slot << 16) & 0x1f0000) | 0x16bf,
                            (u16)(Ov020_GetSlot(player, slot)->card.player +
                                  Ov020_GetSlot(player, slot)->card.index * 2),
                            0) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
