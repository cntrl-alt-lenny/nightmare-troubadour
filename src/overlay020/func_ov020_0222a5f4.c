#include "game/ov020_slot_stats.h"
#include "game/ov020_effect_steps.h"
#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

extern int func_ov020_021bce70(int player, int slot, int sourceId);
extern int func_ov020_021c2dfc(int player, int slot);
extern int func_ov020_021c45c8(int player, int cardId);
extern void Ov020_QueueShowActiveCardEffects(int player, int cardId);
extern unsigned int Ov020_DestroySlotsBySourceCardId(int player, int sourceCardId, int mask);

int func_ov020_0222a5f4(void) {
    int pass;
    int player;
    int slot;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0228204c.turnPlayer ^ pass;
        for (slot = 0; slot < 5; slot++) {
            Ov020_GetSlot(player, slot);
            if (Ov020_IsCardActiveAt(player, slot, 0x1343)) {
                int duplicates = 0;
                int targetPlayer;
                int targetSlot;

                for (targetPlayer = 0; targetPlayer < 2; targetPlayer++) {
                    for (targetSlot = 0; targetSlot < 5; targetSlot++) {
                        if (Ov020_GetSlot(targetPlayer, targetSlot)->card.id != 0 &&
                                Ov020_GetSlot(targetPlayer, targetSlot)->faceUp != 0 &&
                                func_ov020_021bce70(targetPlayer, targetSlot, 0x1343) == 0) {
                            if (func_ov020_021c2dfc(targetPlayer, targetSlot)) {
                                duplicates |= 1 << (targetSlot + targetPlayer * 16);
                            } else {
                                Ov020_QueueAddSlotEffect(targetPlayer, targetSlot,
                                        (u8)player | ((u8)slot << 8), 9, 0);
                            }
                        }
                    }
                }
                if (duplicates) {
                    int side = data_ov020_0228204c.turnPlayer ^
                            (func_ov020_021c45c8(data_ov020_0228204c.turnPlayer, 0x1343) == 0);

                    Ov020_QueueShowActiveCardEffects(-1, 0x1343);
                    Ov020_DestroySlotsBySourceCardId(side, 0x1343, duplicates);
                    return 1;
                }
                return 0;
            }
        }
    }
    return 0;
}
