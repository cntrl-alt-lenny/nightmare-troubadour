#include "../game/ov020_slot_effects.h"
#include "../game/ov020_chain_state.h"

extern int Ov020_ResolveSummonNamedListChoice(Ov020Effect *effect, Ov020Effect *context);

int Ov020_ResolveMarkPlayerAndSummonFromList(Ov020Effect *effect, Ov020Effect *previous) {
    if (gOv020_Chain.resolveResult != 1) {
        return Ov020_ResolveSummonNamedListChoice(effect, previous);
    }
    Ov020_QueueAddPlayerEffect(effect->player ^ effect->swapPlayer, effect->id, 1, 0);
    return 0;
}
