#include "../game/ov020_turn.h"
#include "../game/ov020_ai_targets.h"
#include "../game/ov020_choose_targets.h"

extern int func_ov020_0224c0f4(Ov020Effect *effect, Ov020Effect *previous, int policy);

int Ov020_ChooseFieldTarget(Ov020Effect *effect, Ov020Effect *previous) {
    if (PLAYER_TYPE[effect->player ^ effect->swapPlayer] == COMPUTER_PLAYER) {
        return func_ov020_0224c0f4(effect, previous, effect->id);
    }
    return Ov020_ChoosePlayerFieldTarget(effect, previous);
}
