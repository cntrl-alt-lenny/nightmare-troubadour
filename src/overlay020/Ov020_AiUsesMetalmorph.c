#include "game/ov020_effect.h"

extern int func_ov020_021c45c8(int player, int cardId);

int Ov020_AiUsesMetalmorph(Ov020Effect *effect) {
    return func_ov020_021c45c8(effect->player, 0xff8) > 0;
}
