#include "../game/ov020_player.h"

extern int Ov020_GetEquippedSlot(int player, int slot);
extern void Ov020_QueueIncrementOrResetSlotCounter(int player, int slot, int value);
extern int func_ov020_021bb9f0(int player, int slot);
extern void Ov020_QueueRemoveSlotLinkBySource(int player, int slot, int source, int all);
extern void func_ov020_021dbb4c(int player, u16 a, int b);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);

void func_ov020_02227350(int player, int slot, int skip) {
    int target = Ov020_GetEquippedSlot(player, slot);
    int targetPlayer;
    int targetSlot;

    if (target == 0xffff) {
        return;
    }
    targetPlayer = (u8)target;
    targetSlot = (u8)((u16)target >> 8);
    Ov020_QueueIncrementOrResetSlotCounter(player, slot, 1);
    if (func_ov020_021bb9f0(player, slot) + 1 < 3) {
        return;
    }
    Ov020_QueueRemoveSlotLinkBySource(targetPlayer, targetSlot, (u16)((u8)player | ((u8)slot << 8)), 1);
    if (skip != 0) {
        return;
    }
    if (((Ov020_GetSlot(player, slot)->flags >> 5) & 1) != 0) {
        return;
    }
    func_ov020_021dbb4c(player, Ov020_GetSlot(player, slot)->card.id, slot);
    Ov020_DestroySlotBySourceId(targetPlayer, targetSlot, targetPlayer != player,
            Ov020_GetSlot(player, slot)->card.id);
}
