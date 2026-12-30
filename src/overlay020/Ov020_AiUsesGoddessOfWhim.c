#include "game/ov020_ai.h"
#include "game/ov020_attack.h"

int Ov020_AiUsesGoddessOfWhim(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    return func_ov020_021c1980(effect->player, effect->slot, 1) != 0;
}
