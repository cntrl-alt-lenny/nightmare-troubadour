#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern void Ov020_QueueEquipLink(int player, u16 equip, u16 target);

int Ov020_ResolveBlastWithChain(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.index * 2 +
            Ov020_GetSlot(effect->player, effect->slot)->card.player) {
        return 0;
    }
    if (effect->effectNegated) {
        effect->sendToGrave = 1;
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        int target = Ov020_GetTargetSlot(effect, 0);

        if (Ov020_EffectStillFitsSlot(effect, target & 0xff, ((u16)target >> 8) & 0xff) != 0) {
            Ov020_QueueEquipLink(effect->player,
                    (u16)((u8)effect->player | ((u8)effect->slot << 8)), (u16)target);
            return 0;
        }
    }
    effect->sendToGrave = 1;
    return 0;
}
