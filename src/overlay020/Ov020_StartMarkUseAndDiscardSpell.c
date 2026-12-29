#include "game/ov020_effect_steps.h"
#include "game/ov020_request.h"
#include "game/ov020_start_effect.h"

int Ov020_StartMarkUseAndDiscardSpell(Ov020Effect *effect, Ov020Effect *previous) {
    Ov020_StartMarkOncePerTurn(effect, previous);
    Ov020_RequestDiscardAsCost(effect->player, 1, 0, 1);
    return 1;
}
