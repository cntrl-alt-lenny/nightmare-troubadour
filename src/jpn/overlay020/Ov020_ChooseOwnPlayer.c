#include "../game/ov020_effect.h"

int Ov020_ChooseOwnPlayer(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_AppendEffectChoice(effect, effect->player);
    return 1;
}
