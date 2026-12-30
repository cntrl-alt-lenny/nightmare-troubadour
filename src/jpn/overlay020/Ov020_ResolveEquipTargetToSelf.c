#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_FindFreeSpellZone(int player);
extern int func_ov020_021d5250(Ov020Effect *effect, int player, int slot, int toPlayer, int toSlot);
extern void Ov020_QueueLinkSlots(int player, u16 source, u16 target, int kind);
extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveEquipTargetToSelf(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int location;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &location) != 0) {
        int player = location & 0xff;
        int slot = ((u16)location >> 8) & 0xff;
        int freeSlot = Ov020_FindFreeSpellZone(effect->player);

        if (Ov020_GetSlot(effect->player, effect->slot)->card.id != 0
                && Ov020_GetSlot(effect->player, effect->slot)->faceUp != 0
                && freeSlot >= 0) {
            func_ov020_021d5250(effect, player, slot, 1 - player, freeSlot);
            Ov020_QueueLinkSlots(effect->player,
                    (u16)((u8)effect->player | ((u8)freeSlot << 8)),
                    (u16)((u8)effect->player | ((u8)effect->slot << 8)), 13);
        } else {
            Ov020_SendSlotToGrave(effect, player, slot);
        }
    }
    return 0;
}
