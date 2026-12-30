#include "../game/ov020_effect.h"

extern int func_ov020_021eb770(Ov020Effect *effect);
extern void Ov020_RequestDiscardAsCost(int player, int count, int monstersOnly, int spellsOnly);

int Ov020_StartDiscardCost(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int count = func_ov020_021eb770(effect);
    if (count > 0) {
        Ov020_RequestDiscardAsCost(effect->player, count, 0, 0);
    }
    return 1;
}
