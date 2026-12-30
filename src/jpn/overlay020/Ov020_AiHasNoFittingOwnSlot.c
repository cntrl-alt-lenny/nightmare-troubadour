#include "../game/ov020_ai.h"

int Ov020_AiHasNoFittingOwnSlot(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_CountFittingSlotsOf(effect, effect->player) == 0;
}
