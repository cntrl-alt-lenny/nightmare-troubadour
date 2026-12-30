#include "../game/ov020_choose_targets.h"

int Ov020_ChooseOpponent(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_AppendEffectChoice(effect, 1 - effect->player);
    return 1;
}
