#include "../game/ov020_effect.h"

extern int func_ov020_021c250c(int player, int cardId);

int Ov020_AiUsesMetalmorph(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return func_ov020_021c250c(effect->player, 0xff8) > 0;
}
