#include "../game/ov020_effect.h"

extern int Ov020_CountListableCards(int player, int card, int filter);

int func_ov020_02252644(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_CountListableCards(effect->player, effect->id, 0) > 0;
}
