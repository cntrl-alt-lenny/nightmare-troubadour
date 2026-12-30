#include "game/ov020_ai.h"
#include "game/ov020_prediction.h"

int Ov020_AiUsesShieldSword(Ov020Effect *effect) {
    int A, B, C, D;
    int max_ab;

    func_ov020_022452a8(1 - effect->player, &A, &B, 1);
    func_ov020_022452a8(effect->player, &C, &D, 1);
    max_ab = (A > B) ? A : B;
    if (C > max_ab) {
        return 0;
    }
    max_ab = (A > B) ? A : B;
    return D > max_ab;
}
