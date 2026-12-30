#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player.h"

extern void func_ov020_021db984(int player, u16 a, int b);
extern int func_ov020_021bb8ac(int player, int slot);
extern void Ov020_QueueIncrementOrResetSlotCounter(int player, int slot, int value);
extern int func_ov020_021c4a50(int player, int slot);
extern int Ov020_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);

void func_ov020_02228e7c(int player, int slot, int skip) {
    int side, targetSlot, source;

    if (((Ov020_GetSlot(player, slot)->flags >> 4) & 1) == 0) {
        return;
    }
    if (func_ov020_021bb8ac(player, slot) >= 4) {
        return;
    }
    Ov020_QueueIncrementOrResetSlotCounter(player, slot, 1);
    if (skip != 0) {
        return;
    }
    if (((Ov020_GetSlot(player, slot)->flags >> 5) & 1) != 0) {
        return;
    }
    func_ov020_021db984(player, Ov020_GetSlot(player, slot)->card.id, slot);
    source = (u8)player | ((u8)slot << 8);
    for (side = 0; side < 2; side++) {
        for (targetSlot = 0; targetSlot < 5; targetSlot++) {
            if (Ov020_GetSlot(side, targetSlot)->card.id != 0 &&
                    Ov020_GetSlot(side, targetSlot)->faceUp != 0 &&
                    func_ov020_021c4a50(side, targetSlot) == 2 &&
                    Ov020_GetSlotLinkKind(side, targetSlot, player, slot) != 0) {
                Ov020_QueueAddSlotEffect(side, targetSlot, source, 7, 0);
            }
        }
    }
}
