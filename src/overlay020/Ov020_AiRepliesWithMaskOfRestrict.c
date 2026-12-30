#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020DuelView data_ov020_0228204c;

int Ov020_AiRepliesWithMaskOfRestrict(Ov020Effect *effect) {
    return data_ov020_0228204c.turnPlayer != effect->player;
}
