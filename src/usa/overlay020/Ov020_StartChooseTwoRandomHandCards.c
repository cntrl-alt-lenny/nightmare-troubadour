#include "../game/ov020_effect.h"

extern void Ov020_RequestRandomHandIndexOrRemoval(int player, int count);

int Ov020_StartChooseTwoRandomHandCards(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_RequestRandomHandIndexOrRemoval(effect->player, 2);
    return 1;
}
