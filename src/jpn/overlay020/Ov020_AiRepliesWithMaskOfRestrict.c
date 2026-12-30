#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

int Ov020_AiRepliesWithMaskOfRestrict(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return data_ov020_0227f9cc.turnPlayer != effect->player;
}
