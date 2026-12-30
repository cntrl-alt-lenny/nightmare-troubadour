#include "../game/ov020_effect.h"

extern void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);

int func_ov020_02204000(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->effectNegated) {
        return 0;
    }
    Ov020_SendDeckTopToGrave(1 - effect->player, 5, 1);
    return 0;
}
