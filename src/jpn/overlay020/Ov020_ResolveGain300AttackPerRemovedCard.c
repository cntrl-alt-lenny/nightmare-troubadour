#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player.h"

int Ov020_ResolveGain300AttackPerRemovedCard(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
                            Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    if (Ov020_GetSlot(effect->player, effect->slot)->faceUp != 0) {
        Ov020_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 0x12, effect->targets[0]);
    }
    return 0;
}
