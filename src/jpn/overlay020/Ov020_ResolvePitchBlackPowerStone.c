#include "../game/ov020_effect.h"

extern void Ov020_QueueChangeCappedCounters(int player, int slot, int change);

int Ov020_ResolvePitchBlackPowerStone(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int target;
    int player;
    int slot;

    if (effect->targets[2] == 0) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        target = Ov020_GetTargetSlot(effect, 0);
        player = target & 0xff;
        slot = ((u16)target >> 8) & 0xff;
        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov020_QueueChangeCappedCounters(effect->player, effect->slot, -1);
            Ov020_QueueChangeCappedCounters(player, slot, 1);
        }
    }
    return 0;
}
