#include "game/ov020_effect.h"

extern int Ov020_CountMonstersWithFilters(int side, int faceUpOnly, int attackOnly);

int func_ov020_021f2488(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return Ov020_CountMonstersWithFilters(effect->player, 1, 0) > 0;
}
