#include "game/ov020_effect_steps.h"

int Ov020_ChooseOwnPlayer(Ov020Effect *effect) {
    Ov020_AppendEffectChoice(effect, effect->player);
    return 1;
}
