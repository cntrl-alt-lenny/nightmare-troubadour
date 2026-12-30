#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_GetSlotDefense(int player, int slot);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);

int Ov020_ResolveMakiu(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int target;
    int player, slot, attack, i, slotMask, bit, other;

    Ov020_QueueSetPlayerFlag(effect->player, 0x12, 1);
    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &target)) {
        player = (u8)target;
        slot = (u8)((u16)target >> 8);
        if (Ov020_EffectStillFitsSlot(effect, player, slot)) {
            attack = Ov020_GetSlotAttack(player, slot);
            other = 1 - player;
            slotMask = 0;
            bit = other * 16;
            for (i = 0; i < 5; i++, bit++) {
                if (Ov020_GetSlot(other, i)->card.id != 0 && Ov020_GetSlot(other, i)->faceUp != 0) {
                    if (Ov020_GetSlotDefense(other, i) <= attack) {
                        slotMask |= 1 << bit;
                    }
                }
            }
            Ov020_DestroySlots(effect, slotMask);
        }
    }
    return 0;
}
