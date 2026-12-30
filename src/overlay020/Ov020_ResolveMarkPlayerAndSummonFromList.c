#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020_02280274 data_ov020_02280274;
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov020_ResolveSummonNamedListChoice(Ov020Effect *effect, Ov020Effect *previous);

int Ov020_ResolveMarkPlayerAndSummonFromList(Ov020Effect *effect, Ov020Effect *previous) {
    if (data_ov020_02280274.resolveResult != 1) {
        return Ov020_ResolveSummonNamedListChoice(effect, previous);
    }
    Ov020_QueueAddPlayerEffect(effect->player ^ effect->swapPlayer, effect->id, 1, 0);
    return 0;
}
