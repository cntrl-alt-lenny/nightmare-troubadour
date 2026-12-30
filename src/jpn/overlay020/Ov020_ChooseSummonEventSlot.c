#include "../game/ov020_effect.h"

int Ov020_ChooseSummonEventSlot(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    effect->choiceCount = effect->targetCount = 0;
    Ov020_AddTarget(effect, effect->detail.player, effect->departure.slot);
    return 1;
}
