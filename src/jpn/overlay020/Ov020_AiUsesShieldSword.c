#include "../game/ov020_ai.h"
#include "../game/ov020_prediction.h"

int Ov020_AiUsesShieldSword(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int A, B, C, D;
    int max_ab;

    Ov020_AiGetHighestAttackAndDefense(1 - effect->player, &A, &B, 1);
    Ov020_AiGetHighestAttackAndDefense(effect->player, &C, &D, 1);
    max_ab = (A > B) ? A : B;
    if (C > max_ab) {
        return 0;
    }
    max_ab = (A > B) ? A : B;
    return D > max_ab;
}
