#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);

int func_ov020_02229130(void) {
    int player;
    int slot;
    int pass;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0228204c.turnPlayer ^ pass;
        for (slot = 0; slot <= 4; slot++) {
            if (Ov020_IsCardActiveAt(player, slot, 0x14fc) != 0) {
                int target = Ov020_GetEquippedSlot(player, slot);

                if (target != 0xffff) {
                    int targetPlayer;
                    int targetSlot;

                    targetSlot = (u8)((u16)target >> 8);
                    targetPlayer = (u8)target;

                    if (Ov020_GetSlot(targetPlayer, targetSlot)->card.id != 0 &&
                            Ov020_GetSlot(targetPlayer, targetSlot)->faceUp == 0) {
                        Ov020_DestroySlotBySourceId(player, slot, 0, 0);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
