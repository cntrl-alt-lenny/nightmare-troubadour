#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

int Ov020_ResolveSkillDrain(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player
                    + Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    Ov020_QueueSetSlotFlag(effect->player, effect->slot, 5, effect->effectNegated);
    return 0;
}
