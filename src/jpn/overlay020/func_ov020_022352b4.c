#include "../game/ov020_events.h"
#include "../game/ov020_slot_stats.h"
#include "../game/ov020_player.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_RequestCardPrompt(int player, int id);
extern void func_ov020_021ddd08(u32 packed, int copy);

int func_ov020_022352b4(int player, int card) {
    if (data_ov020_0227f9cc.scanIndex == 0) {
        data_ov020_0227f9cc.scanIndex = 5;
        while (data_ov020_0227f9cc.scanIndex < 10) {
            int slot = data_ov020_0227f9cc.scanIndex;

            if (Ov020_IsCardActiveAt(player, slot, card) != 0) {
                if (Ov020_CheckPackedEffectActivation((((unsigned int)player << 31) & 0x80000000) | 0x4200000
                                    | ((slot << 16) & 0x1f0000) | (card & 0xffff),
                            (u16)(Ov020_GetSlot(player, slot)->card.player
                                    + (Ov020_GetSlot(player, slot)->card.index << 1)),
                            0) != 0) {
                    Ov020_RequestCardPrompt(player, card);
                    return 0;
                }
            }
            data_ov020_0227f9cc.scanIndex++;
        }
    } else if (data_ov020_022803cc.replyValues[0] != 0) {
        int slot = data_ov020_0227f9cc.scanIndex;
        int id = Ov020_GetSlot(player, slot)->card.id;

        func_ov020_021ddd08((((unsigned int)player << 31) & 0x80000000) | 0x4200000
                        | ((slot << 16) & 0x1f0000) | (id & 0xffff),
                (u16)(Ov020_GetSlot(player, slot)->card.player
                        + (Ov020_GetSlot(player, slot)->card.index << 1)));
        data_ov020_0227f9cc.scanIndex = 0;
        return 0;
    }
    return 1;
}
