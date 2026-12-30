#include "../game/ov020_effect.h"

extern int Ov020_CountActiveCards(int id);
extern int Ov020_HasDiscardCostCards(int player, int a, int copy, int c, int d);

int Ov020_CanActivateReturnOfTheDoomed(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CountActiveCards(0x1332) > 0) {
        return 0;
    }
    return Ov020_HasDiscardCostCards(effect->player, 1, effect->copy, 1, 0) != 0;
}
