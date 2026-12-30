#include "game/ov020_effect_steps.h"
#include "game/ov020_ai_targets.h"
#include "game/ov020_choose_targets.h"

int Ov020_ChooseFieldTarget(Ov020Effect *effect, Ov020Effect *previous) {
    if (PLAYER_TYPE[effect->player ^ effect->swapPlayer] == COMPUTER_PLAYER) {
        return func_ov020_0224e4dc(effect, previous, effect->id);
    }
    return Ov020_ChoosePlayerFieldTarget(effect, previous);
}
