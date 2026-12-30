#include "../game/ov020_effect.h"

extern void Ov020_QueueGainLifePoints(int side, int amount);

int Ov020_ResolveSebeksBlessing(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    u16 *values = effect->stats;

    if (effect->effectNegated) {
        return 0;
    }
    Ov020_QueueGainLifePoints(effect->player, values[0]);
    return 0;
}
