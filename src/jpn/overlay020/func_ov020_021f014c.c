#include "../game/ov020_effect.h"

extern int Ov020_CountMonstersWithFilters(int side, int faceUpOnly, int attackOnly);

int func_ov020_021f014c(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return Ov020_CountMonstersWithFilters(1 - effect->player, 1, 0) > 0;
}
