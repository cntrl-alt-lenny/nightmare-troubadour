#include "game/ov020_effect_cards.h"
#include "../game/ov020_leave_field.h"
#include "../game/ov020_piles.h"

int Ov020_ResolveBlockEffectAndApplyFollowUp(Ov020Effect *effect, Ov020Effect *previous) {
    previous->effectNegated = 1;
    switch (effect->id) {
    case 0x12f5:
        Ov020_DestroySlots(effect, 0x1f << ((1 - effect->player) * 16));
        return 0;
    case 0x12f6:
        Ov020_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
        return 0;
    case 0x12f7: {
        int side = effect->player;
        int index = effect->slot;
        int bit = 1 << (side * 16 + index);
        int mask = 0x1f << ((1 - side) * 16);
        Ov020_DestroySlots(effect, mask | bit);
    }
        return 0;
    case 0x131c:
        Ov020_DestroySlots(effect, Ov020_GetFittingSlots(effect));
        return 0;
    case JAR_ROBBER:
        Ov020_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
        Ov020_QueueEffectDraw(effect->player, 1);
        return 0;
    }
    return 0;
}
