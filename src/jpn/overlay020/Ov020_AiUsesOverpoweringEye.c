#include "../game/ov020_effect.h"

extern int Ov020_CanStillEnterBattlePhase(int player);

int Ov020_AiUsesOverpoweringEye(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_CanStillEnterBattlePhase(effect->player) != 0;
}
