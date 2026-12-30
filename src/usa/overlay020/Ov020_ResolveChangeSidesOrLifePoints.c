#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"

extern int Ov020_ResolveLifePointChanges(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effect, int all);

int Ov020_ResolveChangeSidesOrLifePoints(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->event == 2) {
        return Ov020_ResolveLifePointChanges(effect, previous);
    }
    Ov020_QueueRemoveSlotEffect(effect->player, effect->slot, effect->id, 1);
    Ov020_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 5, 1 - effect->player);
    return 0;
}
