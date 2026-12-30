#include "../game/ov020_slot_effects.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player.h"

extern int Card_HasSameName(int first, int second);
extern int Ov020_ResolveDestroyFittingSlots(Ov020Effect *effect, Ov020Effect *unusedPrevious);

int Ov020_ResolveBurstStreamOfDestruction(Ov020Effect *effect, Ov020Effect *previous) {
    int i;

    if (effect->effectNegated) {
        return 0;
    }
    for (i = 0; i <= 4; i++) {
        if (Card_HasSameName(Ov020_GetSlot(effect->player, i)->card.id, 0xfa7) != 0
            && Ov020_IsSlotUnaffectedByEffect(effect, effect->player, i) != 0) {
            Ov020_QueueAddSlotEffect(effect->player, i, effect->id, 1, 0);
        }
    }
    Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
    return Ov020_ResolveDestroyFittingSlots(effect, previous);
}
