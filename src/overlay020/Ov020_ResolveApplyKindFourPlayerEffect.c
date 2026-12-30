#include "game/ov020_effect_steps.h"

int Ov020_ResolveApplyKindFourPlayerEffect(Ov020Effect *effect) {
    Ov020_QueueAddPlayerEffect(effect->player, effect->id, 4, 0);
    return 0;
}
