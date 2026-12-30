#include "game/ov020_effect.h"

extern int Ov020_CountRemovedMonstersExceptValue80(int player);

int Ov020_AiRepliesWithGraverobbersRetribution(Ov020Effect *effect) {
    return Ov020_CountRemovedMonstersExceptValue80(1 - effect->player);
}
