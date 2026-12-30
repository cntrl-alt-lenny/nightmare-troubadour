#include "../game/ov020_effect.h"

extern void Ov020_QueueGainLifePoints(int side, int amount);
extern void Ov020_QueueLoseLifePointsKindThree(int player, int amount);

int Ov020_ResolveGain3000OrLose5000OrBoth(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->effectNegated) {
        return 0;
    }
    if (effect->category != 2) {
        Ov020_QueueGainLifePoints(effect->player, 3000);
    } else {
        Ov020_QueueLoseLifePointsKindThree(effect->player, 5000);
    }
    return 0;
}
