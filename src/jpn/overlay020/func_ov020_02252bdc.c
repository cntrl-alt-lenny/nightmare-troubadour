#include "../game/ov020_effect.h"

int func_ov020_02252bdc(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_CountFittingSlotsOf(effect, effect->player) > 1;
}
