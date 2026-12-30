#include "../game/ov020_effect.h"

extern int func_ov020_021eb578(Ov020Effect *effect);
extern int Ov020_HasDiscardCostCards(int player, int count, int excludedCopy, int unk3, int unk4);

int Ov020_CanActivateWithDiscardCost(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int count = func_ov020_021eb578(effect);

    return Ov020_HasDiscardCostCards(effect->player, count, effect->copy, 0, 0) != 0;
}
