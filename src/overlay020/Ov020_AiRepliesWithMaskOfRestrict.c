#include "game/ov020_effect.h"
#include "game/ov020_turn_view.h"

int Ov020_AiRepliesWithMaskOfRestrict(Ov020Effect *effect) {
    return data_ov020_0228204c.turnPlayer != effect->player;
}
