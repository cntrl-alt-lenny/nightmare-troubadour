#include "../game/ov020_events.h"
#include "../game/ov020_slot_stats.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

void func_ov020_02228b8c(int summonPlayer, int summonSlot) {
    int pass;
    int player;
    int slot;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0227f9cc.turnPlayer ^ pass;
        for (slot = 0; slot < 5; slot++) {
            if ((player != summonPlayer || slot != summonSlot)
                    && Ov020_IsCardActiveAt(player, slot, 0x104c) != 0) {
                func_ov020_021de258((((unsigned int)player << 31) & 0x80000000) | 0x200000
                                            | (((u32)slot << 16) & 0x1f0000) | 0x104c,
                        (u16)(Ov020_GetSlot(player, slot)->card.player
                                + (Ov020_GetSlot(player, slot)->card.index << 1)),
                        0);
            }
        }
    }
}
