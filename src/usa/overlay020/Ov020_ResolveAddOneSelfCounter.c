#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern void Ov020_QueueChangeCappedCounters(int player, int slot, int change);

int Ov020_ResolveAddOneSelfCounter(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player
                    + Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    Ov020_QueueChangeCappedCounters(effect->player, effect->slot, 1);
    return 0;
}
