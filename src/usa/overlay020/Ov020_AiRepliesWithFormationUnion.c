#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern u16 func_ov020_021ba624(int player, int slot, int requireActive);
extern int Card_IsUnion(int id);
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_FindFreeSpellZone(int player);

int Ov020_AiRepliesWithFormationUnion(Ov020Effect *effect, Ov020Effect *previous) {
    int slot;
    int target;
    int attached;

    if (!previous) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    if (previous->targetCount == 1) {
        target = Ov020_GetTargetSlot(previous, 0);
        slot = (u8)((u16)target >> 8);
        if ((target & 0xff) != effect->player) {
            return 0;
        }
        attached = func_ov020_021ba624(effect->player, slot, 0);
        if (attached != 0xffff && (attached & 0xff) == effect->player) {
            slot = (u8)((u16)attached >> 8);
        }
        if (Card_IsUnion(Ov020_GetSlot(effect->player, slot)->card.id)) {
            if (slot >= 5) {
                effect->targets[2] = 2;
                if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, previous) &&
                        Ov020_EffectFitsSlot(effect, effect->player, slot)) {
                    return 1;
                }
            } else {
                effect->targets[2] = 1;
                if (Ov020_FindFreeSpellZone(effect->player) >= 0 &&
                        Ov020_EffectFitsSlot(effect, effect->player, slot)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
